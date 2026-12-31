#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
mode=${1:-quick}
prefix=${2:?supply an output prefix outside the repository}
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
g++ -std=c++17 -O2 -Wall -Wextra -Wno-mismatched-new-delete tests/maze/bench.cpp -o "$tmp/bench"
"$tmp/bench" test >&2
"$tmp/bench" "$mode" > "$prefix.csv"
python3 -B tests/maze/report.py "$prefix.csv" "$mode"
