#!/bin/sh
# Run one benchmark binary, optionally only the cases matching a filter.
#
#   scripts/bench.sh reset_array                  every case in the binary
#   scripts/bench.sh reset_array 'ResetArray/.*'  only the matching cases
#   scripts/bench.sh hash_map HashMapMaxProbe1 HashMapMaxProbe8
#                                                 compare.py, two filters
set -eu

cd "$(git rev-parse --show-toplevel)"

if [ $# -lt 1 ]; then
  echo "usage: $0 <name> [filter | baseline contender]" >&2
  echo "available:" >&2
  for path in $(find benchmarks -name '*_benchmark.cpp' | sort); do
    name=$(basename "$path" _benchmark.cpp)
    echo "  $name" >&2
  done
  exit 1
fi

name=$1
target=${name}_benchmark
shift

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER="${CXX:-g++-16}" >/dev/null
cmake --build build -j --target "$target" >/dev/null

if [ $# -eq 2 ]; then
  compare=third_party/benchmark/tools/compare.py
  python3 -c 'import numpy, scipy' 2>/dev/null || {
    echo "compare.py needs numpy and scipy:" >&2
    echo "  pip install -r third_party/benchmark/tools/requirements.txt" >&2
    exit 1
  }
  exec python3 "$compare" filters "build/benchmarks/$target" "$1" "$2"
fi

exec "build/benchmarks/$target" --benchmark_filter="${1:-.*}"
