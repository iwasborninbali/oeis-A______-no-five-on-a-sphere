#!/usr/bin/env bash
# The guide's replay of the agent's programs (30 Nov 2026), run from agent/build; output in replay.log
set -u
exec > replay.log 2>&1
echo "# replay started $(date -u +%FT%TZ) on the lab server, $(g++ --version | head -1)"
g++ -O3 -std=c++17 search.cpp -o search && g++ -O3 -std=c++17 planar5.cpp -o planar5 && g++ -O3 -march=native -std=c++17 planar_more.cpp -o planar_more || { echo BUILD-FAILED-1; exit 1; }
cd r2 && cp ../search.cpp ../search.cpp.keep && python3 make_variants.py && g++ -O3 -march=native -std=c++17 cubic2.cpp -o cubic2 && g++ -O3 -march=native -std=c++17 cubic2plus.cpp -o cubic2plus && g++ -O3 -march=native -std=c++17 cubic2resume.cpp -o cubic2resume || { echo BUILD-FAILED-2; exit 1; }
sha256sum circle2.cpp cubic2plus.cpp cubic2resume.cpp
cd ..
run() { echo; echo "\$ $*"; local t0=$(date +%s); nice -n 5 "$@" 2>&1 | grep -v "^best \|^SECOND " | tail -25; echo "[seconds $(( $(date +%s) - t0 ))]"; }
for n in 1 2 3 4; do run ./search 3 $n; done
for pair in '2 4' '3 9' '4 12'; do run ./search 3 $pair; done
run ./planar5
run ./planar_more 4
run ./planar_more 6
for a in "3 0 9" "3 0 8" "4 0 12" "4 0 11" "3 1 9" "3 1 8" "4 1 12" "4 1 11"; do run r2/cubic2 $a; done
run r2/cubic2plus 5 0 18 1 10
run r2/cubic2plus 5 0 18 0 1 1 12
run r2/cubic2resume 5 0 18 0 1 12 20
run r2/cubic2resume 5 0 18 0 1 20 125
echo; echo "# replay finished $(date -u +%FT%TZ)"
