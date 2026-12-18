#!/usr/bin/env python3
"""Verify snippets against Library Checker problems.

Each verify/<category>/<problem>.test.cpp solves one problem with the snippets
and names it on a line of its own:

    #define PROBLEM "https://judge.yosupo.jp/problem/<problem>"

For every file this generates the test cases with library-checker-problems
(cached, so only the first run of a problem pays for it), compiles the file,
runs it on every case and judges the output with the problem's checker.

    scripts/verify.py                                    every verify file
    scripts/verify.py verify/data_structure/unionfind.test.cpp
    scripts/verify.py -v ...                             list every case
"""

import argparse
import os
import platform
import re
import resource
import shutil
import subprocess
import sys
import tempfile
import time
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PROBLEMS = ROOT / "third_party" / "library-checker-problems"
BUILD = ROOT / "build" / "verify_bin"
CXX = os.environ.get("CXX", "g++-16")

PROBLEM_LINE = re.compile(r'^#define\s+PROBLEM\s+"https://judge\.yosupo\.jp/problem/(\w+)"', re.M)

# Same as library-checker-problems gives its own solutions.
STACK_SIZE = 2**28


class Failure(Exception):
    pass


def problem_name(source: Path) -> str:
    match = PROBLEM_LINE.search(source.read_text())
    if not match:
        raise Failure('no #define PROBLEM "https://judge.yosupo.jp/problem/..." line')
    return match.group(1)


def problem_dir(name: str) -> Path:
    # test/ holds the fixtures of generate.py itself, not problems.
    found = [p.parent for p in PROBLEMS.glob(f"*/{name}/info.toml") if p.parts[-3] != "test"]
    if len(found) != 1:
        raise Failure(f"problem {name!r} found {len(found)} times in {PROBLEMS}")
    return found[0]


def generate(name: str) -> None:
    result = subprocess.run(
        [sys.executable, "generate.py", "-p", name],
        cwd=PROBLEMS, env={**os.environ, "CXX": CXX},
        stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
    )
    if result.returncode != 0:
        raise Failure(f"generate.py -p {name} failed:\n{result.stdout}")


def compile_source(source: Path) -> Path:
    verify_dir = ROOT / "verify"
    relative = source.relative_to(verify_dir) if source.is_relative_to(verify_dir) else Path(source.name)
    binary = BUILD / relative.with_suffix("")
    binary.parent.mkdir(parents=True, exist_ok=True)
    # The flags of scripts/compile-check.sh, with assert() left live.
    args = [CXX, "-std=c++23", "-O2", "-Wall", f"-I{ROOT}", f"-I{ROOT / 'ac-library'}"]
    if platform.system() == "Darwin":
        args.append(f"-Wl,-stack_size,{STACK_SIZE:#x}")
    args += ["-o", str(binary), str(source)]
    result = subprocess.run(args, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    if result.returncode != 0:
        raise Failure(f"compile failed:\n{result.stdout}")
    return binary


def raise_stack_limit() -> None:
    # Linux takes the main stack from the limit; macOS from the linker flag.
    _, hard = resource.getrlimit(resource.RLIMIT_STACK)
    try:
        resource.setrlimit(resource.RLIMIT_STACK, (hard, hard))
    except (ValueError, OSError):
        pass


def judge(binary: Path, checker: Path, case: Path, expected: Path, limit: float, workdir: Path):
    output = workdir / "out"
    with case.open("rb") as stdin, output.open("wb") as stdout:
        start = time.perf_counter()
        try:
            run = subprocess.run(
                [str(binary)], stdin=stdin, stdout=stdout, stderr=subprocess.PIPE,
                timeout=2 * limit + 1, preexec_fn=raise_stack_limit,
            )
        except subprocess.TimeoutExpired:
            return "TLE", time.perf_counter() - start, "killed"
        elapsed = time.perf_counter() - start
    if run.returncode != 0:
        how = f"signal {-run.returncode}" if run.returncode < 0 else f"exit {run.returncode}"
        stderr = run.stderr.decode(errors="replace").strip()[-300:]
        return "RE", elapsed, f"{how} {stderr}".strip()
    check = subprocess.run(
        [str(checker), str(case), str(output), str(expected)],
        stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
    )
    message = check.stdout.decode(errors="replace").strip()
    if check.returncode != 0:
        return "WA", elapsed, message
    if elapsed > limit:
        return "TLE", elapsed, ""
    return "AC", elapsed, ""


def verify(source: Path, verbose: bool) -> bool:
    label = os.path.relpath(source, ROOT)
    try:
        name = problem_name(source)
        directory = problem_dir(name)
        generate(name)
        config = tomllib.loads((directory / "info.toml").read_text())
        limit = float(config["timelimit"])
        checker = directory / Path(config.get("checker", "checker.cpp")).stem
        binary = compile_source(source)
    except Failure as error:
        print(f"ERR  {label}: {error}")
        return False

    cases = sorted((directory / "in").glob("*.in"))
    results = []
    with tempfile.TemporaryDirectory() as workdir:
        for case in cases:
            expected = directory / "out" / case.with_suffix(".out").name
            results.append((case.stem, *judge(binary, checker, case, expected, limit, Path(workdir))))

    failed = [r for r in results if r[1] != "AC"]
    slowest = max((r[2] for r in results), default=0.0)
    status = "AC " if cases and not failed else "NG "
    print(f"{status} {label}  ({name}: {len(cases) - len(failed)}/{len(cases)} AC, "
          f"max {slowest:.2f}s / TL {limit:g}s)")
    for case, verdict, elapsed, message in results:
        if verbose or verdict != "AC":
            detail = f"  {message.splitlines()[0]}" if message else ""
            print(f"       {verdict:3} {elapsed:6.2f}s  {case}{detail}")
    return bool(cases) and not failed


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("files", nargs="*", type=Path, help="verify files (default: all)")
    parser.add_argument("-v", "--verbose", action="store_true", help="list every case")
    args = parser.parse_args()

    if not (PROBLEMS / "generate.py").exists():
        print("library-checker-problems is missing. Run: git submodule update --init", file=sys.stderr)
        return 1
    if shutil.which(CXX) is None:
        print(f"no C++ compiler {CXX}; set CXX", file=sys.stderr)
        return 1

    files = [f.resolve() for f in args.files] or sorted((ROOT / "verify").rglob("*.test.cpp"))
    if not files:
        print("no verify files", file=sys.stderr)
        return 1
    passed = sum(verify(f, args.verbose) for f in files)
    print(f"{passed}/{len(files)} verified")
    return 0 if passed == len(files) else 1


if __name__ == "__main__":
    sys.exit(main())
