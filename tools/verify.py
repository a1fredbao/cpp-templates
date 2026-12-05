"""Run the repository's competitive-verifier pipeline locally (no custom judge)."""

import argparse
import hashlib
import json
import os
import shlex
import shutil
import subprocess
import tempfile
from contextlib import contextmanager
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/verify"


def run(cmd, **kwargs):
    print("+ " + shlex.join(map(str, cmd)), flush=True)
    return subprocess.run(cmd, cwd=ROOT, **kwargs)  # noqa: PLW1510


@contextmanager
def resolve_env(env, out=OUT):
    # oj-resolve enumerates git ls-files, including when resolving dependencies.
    # An info-only index includes new files without staging or writing objects.
    raw = subprocess.check_output(
        ["git", "ls-files", "-z", "--cached", "--others", "--exclude-standard"],
        cwd=ROOT,
    )
    paths = sorted(
        {p for p in raw.split(b"\0") if p and (ROOT / os.fsdecode(p)).is_file()}
    )
    with tempfile.TemporaryDirectory(prefix="resolve-", dir=out) as tmp:
        env = {
            **env,
            "GIT_INDEX_FILE": str(Path(tmp) / "index"),
            "GIT_OPTIONAL_LOCKS": "0",
        }
        git = ["git", "-c", "core.splitIndex=false", "-c", "core.fsmonitor=false"]
        run([*git, "read-tree", "--empty"], env=env, check=True)
        run(
            [*git, "update-index", "--add", "--info-only", "-z", "--stdin"],
            input=b"\0".join(paths) + b"\0",
            env=env,
            check=True,
        )
        yield env


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "paths",
        nargs="*",
        help="test files/directories or Git pathspecs, relative to repository root",
    )
    parser.add_argument(
        "--config", type=Path, default=Path(".competitive-verifier/config.toml")
    )
    parser.add_argument(
        "--output-dir", type=Path, default=OUT, help="directory for resolver/results"
    )
    parser.add_argument(
        "--tle", type=float, help="per-case time limit (seconds), e.g. for coverage builds"
    )
    parser.add_argument(
        "--force", action="store_true", help="ignore previous verification results"
    )
    parser.add_argument(
        "--no-download",
        action="store_true",
        help="use native cached test data without network access",
    )
    parser.add_argument(
        "--resolve-only", action="store_true", help="only write build/verify/files.json"
    )
    args = parser.parse_args()
    cv = shutil.which("competitive-verifier")
    if not cv:
        parser.error(
            "competitive-verifier is missing; install with: uv tool install competitive-verifier"
        )
    cfg = ROOT / args.config
    if not cfg.is_file():
        parser.error(f"config does not exist: {cfg}")
    out_dir = (ROOT / args.output_dir).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)
    env = os.environ.copy()
    env.setdefault(
        "COMPETITIVE_VERIFY_CONFIG_PATH", str(ROOT / ".competitive-verifier")
    )
    files = out_dir / "files.json"
    cmd = [cv, "oj-resolve", "--config", str(cfg), "--no-bundle"]
    if args.paths:
        # Keep every library header in the dependency graph: otherwise native
        # hash-based reuse can miss changes to headers outside the selection.
        cmd += ["--include", "src/alfred/", *args.paths]
    cmd += ["--exclude", "main.py", "tools/"]
    with resolve_env(env, out_dir) as selected, files.open("w") as out:
        run(cmd, env=selected, stdout=out, check=True)
    data = json.loads(files.read_text())
    if not any(f.get("verification") for f in data.get("files", {}).values()):
        parser.error(
            "selection contains no verification entry; select tests under verify/"
        )
    if args.resolve_only:
        print(f"Resolved: {files}")
        return 0

    # Native dependency hashes omit compiler configuration. Invalidate reuse
    # when that configuration, the verifier, or relevant environment changes.
    version = subprocess.check_output([cv, "--version"], text=True).strip()
    meta = {
        k: env.get(k, "")
        for k in (
            "PATH",
            "CXX",
            "CXXFLAGS",
            "CPATH",
            "CPLUS_INCLUDE_PATH",
            "LIBRARY_PATH",
            "SDKROOT",
            "COMPETITIVE_VERIFY_CONFIG_PATH",
        )
    }
    meta["tle"] = args.tle
    key = hashlib.sha256(
        cfg.read_bytes() + version.encode() + json.dumps(meta, sort_keys=True).encode()
    ).hexdigest()
    state = out_dir / "state.json"
    result, pending, prev = (
        out_dir / x for x in ("result.json", "result.tmp.json", "previous.json")
    )
    try:
        old_key = json.loads(state.read_text()).get("key")
    except (OSError, ValueError):
        old_key = None
    cmd = [
        cv,
        "verify",
        "--verify-json",
        str(files),
        "--check-error",
        "--change-detection",
        "hash",
        "--output",
        str(pending),
    ]
    if result.exists() and old_key == key and not args.force:
        shutil.copyfile(result, prev)
        cmd += ["--prev-result", str(prev)]
    if args.no_download:
        cmd += ["--no-download"]
    if args.tle is not None:
        cmd += ["--tle", str(args.tle)]
    pending.unlink(missing_ok=True)
    verified = run(cmd, env=env, stdout=subprocess.DEVNULL)
    if not pending.exists():
        return verified.returncode or 1
    pending.replace(result)
    state.write_text(json.dumps({"key": key, "version": version}, indent=2) + "\n")
    checked = run([cv, "check", str(result)], env=env)
    print(f"Report: {result}")
    return verified.returncode or checked.returncode


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except subprocess.CalledProcessError as error:
        raise SystemExit(error.returncode)
    except KeyboardInterrupt:
        raise SystemExit(130)
