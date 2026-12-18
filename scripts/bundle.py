#!/usr/bin/env python3
"""Bundle a source file and the headers it includes into one file to submit.

    scripts/bundle.py verify/data_structure/unionfind.test.cpp > submit.cpp

Headers of this repository (#include "...") and of ac-library (<atcoder/...>)
are inlined once each. Standard headers are gathered at the top without
duplicates, except those inside #if, which stay where they are. Comments and
the #define PROBLEM line are removed, except the comments of main.cpp that say
where the code is quoted from; trailing spaces are trimmed, and runs of blank
lines squeezed into one.
"""

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SEARCH_PATHS = [ROOT, ROOT / "ac-library"]

INCLUDE = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]')
PRAGMA_ONCE = re.compile(r"^\s*#\s*pragma\s+once\b")
PROBLEM = re.compile(r"^\s*#\s*define\s+PROBLEM\b")  # only verify.py reads it
QUOTED = re.compile(r"^// .*\bquoted from https://")  # AHC wants it in what is submitted
IF = re.compile(r"^\s*#\s*if")  # #if, #ifdef, #ifndef
ENDIF = re.compile(r"^\s*#\s*endif\b")
RAW_PREFIXES = {"R", "u8R", "uR", "UR", "LR"}


class BundleError(Exception):
    pass


def token_before(src: str, i: int) -> str:
    """The identifier or number that ends right before src[i]."""
    j = i
    while j > 0 and (src[j - 1].isalnum() or src[j - 1] in "_.'"):
        j -= 1
    return src[j:i]


def strip_comments(src: str) -> str:
    out = []
    i, n = 0, len(src)
    while i < n:
        if src.startswith("//", i):
            j = src.find("\n", i)
            i = n if j < 0 else j
        elif src.startswith("/*", i):
            j = src.find("*/", i + 2)
            if j < 0:
                raise BundleError("unterminated /* comment")
            # Keep the line breaks, so that nothing joins a preprocessor line.
            out.append("\n" * src.count("\n", i, j) or " ")
            i = j + 2
        elif src[i] == '"' and token_before(src, i) in RAW_PREFIXES:
            open_paren = src.index("(", i)
            end = ")" + src[i + 1:open_paren] + '"'
            j = src.index(end, open_paren) + len(end)
            out.append(src[i:j])
            i = j
        elif src[i] == '"' or (src[i] == "'" and not token_before(src, i)[:1].isdigit()):
            # A string or character literal; a ' inside a number is a digit separator.
            quote, j = src[i], i + 1
            while j < n and src[j] != quote and src[j] != "\n":
                j += 2 if src[j] == "\\" else 1
            out.append(src[i:j + 1])
            i = j + 1
        else:
            out.append(src[i])
            i += 1
    return "".join(out)


def resolve(kind: str, name: str, directory: Path) -> Path | None:
    if kind == '"':
        candidates = [directory / name] + [path / name for path in SEARCH_PATHS]
    elif name.startswith("atcoder/"):
        candidates = [ROOT / "ac-library" / name]
    else:
        return None  # a standard header
    for candidate in candidates:
        if candidate.is_file():
            return candidate.resolve()
    raise BundleError(f"cannot find {kind}{name}{'>' if kind == '<' else kind} from {directory}")


class Bundler:
    def __init__(self) -> None:
        self.seen: set[Path] = set()
        self.standard: list[str] = []
        self.body: list[str] = []

    def add(self, path: Path) -> None:
        path = path.resolve()
        if path in self.seen:
            return
        self.seen.add(path)
        depth = 0
        source = path.read_text()
        # strip_comments keeps every line break, so the lines still pair up.
        for before, line in zip(source.splitlines(), strip_comments(source).splitlines(), strict=True):
            if QUOTED.match(before):
                self.body.append(before)
                continue
            if PRAGMA_ONCE.match(line) or PROBLEM.match(line) or (before.strip() and not line.strip()):
                continue  # a line that only held a comment goes, not just its text
            include = INCLUDE.match(line)
            if include:
                target = resolve(include.group(1), include.group(2), path.parent)
                if target is not None:
                    self.add(target)
                    continue
                header = f"#include <{include.group(2).strip()}>"
                if header in self.standard:
                    continue  # already at the top
                if depth == 0:
                    self.standard.append(header)
                    continue
            if IF.match(line):
                depth += 1
            elif ENDIF.match(line):
                depth -= 1
            self.body.append(line)

    def text(self) -> str:
        lines = self.standard + [""] + self.body
        out: list[str] = []
        for line in (line.rstrip() for line in lines):
            if line or (out and out[-1]):
                out.append(line)
        while out and not out[-1]:
            out.pop()
        return "\n".join(out) + "\n"


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("file", type=Path, help="source file to bundle")
    parser.add_argument("-o", "--output", type=Path, help="write here instead of stdout")
    args = parser.parse_args()

    bundler = Bundler()
    try:
        bundler.add(args.file)
    except (BundleError, OSError, ValueError) as error:
        print(f"{args.file}: {error}", file=sys.stderr)
        return 1
    if args.output:
        args.output.write_text(bundler.text())
    else:
        sys.stdout.write(bundler.text())
    return 0


if __name__ == "__main__":
    sys.exit(main())
