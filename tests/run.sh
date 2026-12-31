#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
root=$PWD
python3 -B tests/maze/test_measurements.py
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

for dir in Week02*/Practice/*/ Week02*/Assignment Week03*/*/ Week04* Project3*/Generator Project2*; do
    make -s -C "$dir"
done

g++ -std=c++17 -Wall -Wextra tests/logic.cpp Project1*/src/water_line.cpp \
    Week03*/Practice/{array,rangearray}.cpp Week03*/Assignment/str.cpp -o "$tmp/logic"
gcc -std=c11 -O2 -Wall -Wextra tests/board.c -o "$tmp/board" ${LDLIBS:--lncurses}
g++ -std=c++17 -O2 -Wall -Wextra tests/adaptive_maze.cpp -o "$tmp/adaptive"
"$tmp/adaptive"
g++ -std=c++17 -O2 -Wall -Wextra tests/maze/playback.cpp -o "$tmp/playback"
"$tmp/playback"
cd "$tmp"
"$root/Week01_AWK/phone" '서울 마포구' Andrew > contacts
test "$(grep -c '^name :' contacts)" = 2
./logic
./board
python3 "$root/tests/check.py" ./logic
