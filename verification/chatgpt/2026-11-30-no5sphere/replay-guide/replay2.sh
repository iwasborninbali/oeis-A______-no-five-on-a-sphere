#!/usr/bin/env bash
# Second part of the guide's replay (30 Nov 2026): the agent's separate brute force for side 3 and its planar controls
set -u
exec > replay2.log 2>&1
echo "# replay, part 2, started $(date -u +%FT%TZ), $(g++ --version | head -1)"
g++ -O3 -std=c++17 independent3.cpp -o independent3 && g++ -O3 -std=c++17 r2/circle2.cpp -o r2/circle2 || { echo BUILD-FAILED; exit 1; }
run() { echo; echo "\$ $*"; local t0=$(date +%s); nice -n 5 "$@" 2>&1 | grep -v "^best \|^SECOND " | tail -32; echo "[seconds $(( $(date +%s) - t0 ))]"; }
run ./independent3
for n in 1 2 3 4 5 6 7; do for s in 0 1; do run r2/circle2 2 $n 0 $s; done; done
echo; echo "# replay, part 2, finished $(date -u +%FT%TZ)"
