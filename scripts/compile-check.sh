#!/bin/sh
set -eu

cd "$(git rev-parse --show-toplevel)"

"${CXX:-g++-16}" -std=c++23 -O2 -Wall -I. -Iac-library -c main.cpp -o /dev/null
