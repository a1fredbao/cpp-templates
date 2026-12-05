"""Measure library coverage using only AOJ / Library Checker verification."""

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/coverage"


def run(command, **kwargs):
    print("+ " + " ".join(map(str, command)), flush=True)
    return subprocess.run(list(map(str, command)), cwd=ROOT, **kwargs)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "paths", nargs="*", default=["verify/aizu", "verify/library_checker"],
        help="AOJ / Library Checker files or directories (default: both suites)",
    )
    parser.add_argument("--cxx", default="g++", help="GNU C++ compiler")
    parser.add_argument("--gcov", default="gcov", help="matching GNU gcov")
    parser.add_argument("--gcovr", default="gcovr")
    parser.add_argument("--no-download", action="store_true")
    parser.add_argument("--tle", type=float, default=60, help="per-case limit for instrumented builds")
    args = parser.parse_args()
    for name in (args.cxx, args.gcov, args.gcovr, "competitive-verifier"):
        if not shutil.which(name):
            parser.error(f"missing executable: {name}")
    cxx_version = subprocess.check_output([args.cxx, "--version"], text=True)
    gcov_version = subprocess.check_output([args.gcov, "--version"], text=True)
    if "clang" in cxx_version.lower() or "Free Software Foundation" not in cxx_version:
        parser.error("use GNU g++ (on macOS, e.g. --cxx g++-16 --gcov gcov-16)")
    versions = [re.search(r"\b(\d+)\.\d+", v) for v in (cxx_version, gcov_version)]
    if not all(versions) or versions[0][1] != versions[1][1]:
        parser.error("g++ and gcov must have the same major version")
    allowed = [(ROOT / p).resolve() for p in ("verify/aizu", "verify/library_checker")]
    for path in args.paths:
        selected = (ROOT / path).resolve()
        if not selected.exists() or not any(selected.is_relative_to(p) for p in allowed):
            parser.error(f"select an existing AOJ / Library Checker path: {path}")
    OUT.mkdir(parents=True, exist_ok=True)
    native = OUT / "native"
    native.mkdir(exist_ok=True)
    # Never merge profiles from previous runs or from the normal verifier.
    for suffix in ("*.gcda", "*.gcno"):
        for path in native.rglob(suffix):
            path.unlink()
    reports = OUT / "report"
    if reports.exists():
        shutil.rmtree(reports)
    reports.mkdir()
    # A failed resolver must not leave a previous successful run to inspect.
    result_path = OUT / "verify/result.json"
    result_path.unlink(missing_ok=True)
    config = OUT / "config.toml"
    flags = [
        "-std=c++20", "-O1", "-g", "--coverage", "-fprofile-abs-path",
        "-fno-inline", "-DLOCAL", "-DALFRED_DEBUG",
    ]
    config.write_text(
        "[[languages.cpp.environments]]\n"
        f"CXX = {json.dumps(str(Path(shutil.which(args.cxx)).resolve()))}\n"
        f"CXXFLAGS = {json.dumps(flags)}\n"
    )
    env = {**os.environ, "COMPETITIVE_VERIFY_CONFIG_PATH": str(native)}
    command = [
        sys.executable, ROOT / "tools/verify.py", "--force",
        "--config", config, "--output-dir", OUT / "verify",
        "--tle", str(args.tle), *args.paths,
    ]
    if args.no_download:
        command.append("--no-download")
    # Produce diagnostic reports even on WA/TLE, but keep the failing status.
    verified = run(command, env=env)
    result = json.loads(result_path.read_text()) if result_path.exists() else {}
    entries = [v for f in result.get("files", {}).values() for v in f.get("verifications", [])]
    files_path = OUT / "verify/files.json"
    resolved = json.loads(files_path.read_text()) if files_path.exists() else {}
    expected = sum(len(f.get("verification", [])) for f in resolved.get("files", {}).values())
    cases = sum(len(v.get("testcases", [])) for v in entries)
    complete = expected > 0 and len(entries) == expected and all(
        v["status"] == "success" for v in entries
    )
    exit_code = verified.returncode or (0 if complete else 1)
    status = "PASS" if exit_code == 0 else "FAIL (partial coverage; verification incomplete)"
    if not any(native.rglob("*.gcno")):
        print("No coverage data was compiled; inspect verification errors.", file=sys.stderr)
        return exit_code or 1
    generated = run([
        args.gcovr, "--root", ROOT, "--filter", r"src/alfred/.*\.hpp$",
        # gcovr's source search matches basenames; --filter restricts full paths.
        "--include", r".*\.hpp$", "--exclude", r".*/all\.hpp$",
        "--gcov-executable", args.gcov, "--merge-mode-functions", "merge-use-line-min",
        "--html-details", reports / "index.html",
        "--html-title", f"Alfred coverage: {status}",
        "--json", reports / "coverage.json",
        "--json-summary", reports / "summary.json",
        "--cobertura", reports / "coverage.xml",
        "--markdown-summary", reports / "summary.md",
        "--txt-summary", native, ROOT / "src/alfred",
    ])
    if generated.returncode:
        return exit_code or generated.returncode
    notice = (
        f"Verification: **{status}**\n\n"
        f"Entries: {len(entries)}/{expected}; official test-case executions: {cases}.\n\n"
        "Coverage measures compiled template instantiations, including helpers. "
        "Uninstantiated templates have no function records; an absent function is not verified. "
        "See verify/coverage.md for public API coverage and remaining gaps.\n\n"
        f"Selection: {', '.join(args.paths)}\n\n"
    )
    summary = reports / "summary.md"
    summary.write_text(notice + summary.read_text())
    (reports / "run.json").write_text(json.dumps({
        "verification_exit_code": exit_code,
        "verifications": len(entries), "expected_verifications": expected, "testcases": cases,
        "selection": args.paths, "compiler": cxx_version.strip(),
        "gcov": gcov_version.strip(),
    }, indent=2) + "\n")
    print(f"Report: {reports / 'index.html'}")
    return exit_code


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except subprocess.CalledProcessError as error:
        raise SystemExit(error.returncode)
    except KeyboardInterrupt:
        raise SystemExit(130)
