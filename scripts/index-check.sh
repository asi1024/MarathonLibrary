#!/bin/sh
# Checks that snippets/README.md links to every snippet exactly once.
set -eu

cd "$(git rev-parse --show-toplevel)/snippets"

dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
grep -o '([a-z0-9_]*/[a-z0-9_]*\.h)' README.md | tr -d '()' | LC_ALL=C sort > "$dir/index"
find ./* -name '*.h' | sed 's|^\./||' | LC_ALL=C sort > "$dir/files"
if ! diff -u -L "links in snippets/README.md" -L "files in snippets/" "$dir/index" "$dir/files"; then
  echo "snippets/README.md: add the lines with +, remove those with -" >&2
  exit 1
fi
