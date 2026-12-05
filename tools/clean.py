"""Remove generated files, retaining verification caches and installed tools by default."""

import argparse
import os
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUTPUTS = (
    "build", "temp", ".competitive-verifier/bundled",
    ".artifacts", "_jekyll", "_site", "verify_files.json",
    "output.tex", "output-compact.tex",
)
CACHES = (
    "build/verify", "build/coverage/native/cache", "build/uv-cache",
    ".competitive-verifier/cache", "merged-result.json",
)
KEEP = ("build/uv-tools",)
JUNK_DIRS = {"__pycache__", ".pytest_cache", ".ruff_cache"}
SKIP_DIRS = {".git", ".venv", "venv", "node_modules", ".vendor", ".bundle"}


def cleanup_targets(clear_cache=False):
    # Protect tracked files even if a future change puts sources in build/.
    git = ["git", "-C", str(ROOT)]
    top = subprocess.check_output([*git, "rev-parse", "--show-toplevel"], text=True)
    if Path(top.strip()).resolve() != ROOT:
        raise ValueError("tools/clean.py must be inside the repository's tools/ directory")
    tracked = subprocess.check_output([*git, "ls-files", "--cached", "-z"])
    protected = {Path(os.fsdecode(p)) for p in tracked.split(b"\0") if p}
    protected.update(map(Path, KEEP))
    if not clear_cache:
        protected.update(map(Path, CACHES))
    ancestors = {parent for p in protected for parent in p.parents}
    outputs = {Path(p) for p in OUTPUTS}
    if clear_cache:
        outputs.update(map(Path, CACHES))
    targets = []

    def collect(relative):
        if relative in protected:
            return
        # Never traverse a symlink, including a symlink above a fixed target.
        if any((ROOT / p).is_symlink() for p in relative.parents if p != Path(".")):
            return
        path = ROOT / relative
        if path.is_symlink():
            if relative not in ancestors:
                targets.append(relative)
        elif path.is_dir():
            if relative in ancestors:
                for child in sorted(path.iterdir()):
                    collect(child.relative_to(ROOT))
            else:
                targets.append(relative)
        elif path.exists():
            targets.append(relative)

    # Add only outermost roots, so --cache does not schedule children twice.
    for relative in sorted(outputs):
        if not any(parent in outputs for parent in relative.parents):
            collect(relative)

    for directory, dirs, files in os.walk(ROOT, followlinks=False):
        base = Path(directory).relative_to(ROOT)
        for name in dirs[:]:
            relative = base / name
            path = ROOT / relative
            if (relative in outputs or relative in protected or name in SKIP_DIRS
                    or path.is_symlink() or (path / "pyvenv.cfg").is_file()):
                dirs.remove(name)
            elif name in JUNK_DIRS:
                collect(relative)
                dirs.remove(name)
        for name in files:
            if name == ".DS_Store" or name.endswith(".pyc"):
                collect(base / name)
    return sorted(set(targets))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dry-run", action="store_true", help="list paths without deleting")
    parser.add_argument(
        "--cache", action="store_true",
        help="also remove verifier results, downloaded problem data and build/uv-cache",
    )
    args = parser.parse_args()
    try:
        targets = cleanup_targets(args.cache)
        for relative in targets:
            path = ROOT / relative
            print(f"{'Would remove' if args.dry_run else 'Remove'}: {relative}", flush=True)
            if not args.dry_run:
                if path.is_symlink() or not path.is_dir():
                    path.unlink(missing_ok=True)
                else:
                    shutil.rmtree(path)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"clean error: {error}\n")
    print(f"{'Would remove' if args.dry_run else 'Removed'} {len(targets)} paths.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
