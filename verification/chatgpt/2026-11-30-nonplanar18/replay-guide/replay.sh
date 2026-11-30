#!/usr/bin/env bash
# The guide's replay of the second agent's programs (30 Nov 2026), run from a directory holding its sources,
# parts.tsv and n5-triple-parts.txt; the binaries are built with g++ -std=c++17 -O3 -march=native.
set -u
echo "# replay started $(date -u +%FT%TZ) on the lab server, $(g++ --version | head -1)" > replay-controls.log
{
for a in "3 8 0" "3 8 1" "3 9 0" "3 9 1" "4 11 0" "4 11 1" "4 12 0" "4 12 1"; do echo "\$ ./search $a count"; nice -n 5 ./search $a count 2>&1 | grep "TOTAL\|SETUP"; done
echo "\$ printf '0\n1\n4\n13\n' | ./search_prefix 3 8 1"; printf '0\n1\n4\n13\n' | nice -n 5 ./search_prefix 3 8 1 2>&1 | grep TOTAL
echo "\$ printf '0\n1\n5\n21\n' | ./search_prefix 4 11 1"; printf '0\n1\n5\n21\n' | nice -n 5 ./search_prefix 4 11 1 2>&1 | grep TOTAL
echo "\$ printf '0\n1\n5\n21\n' | ./search_prefix 4 12 1"; printf '0\n1\n5\n21\n' | nice -n 5 ./search_prefix 4 12 1 2>&1 | grep TOTAL
echo "\$ seq 0 63 | ./search_prefix 4 11 0"; seq 0 63 | nice -n 5 ./search_prefix 4 11 0 2>&1 | grep TOTAL
echo "\$ ./search 5 15 1 first"; nice -n 5 ./search 5 15 1 first 2>&1 | grep "FOUND"
} >> replay-controls.log 2>&1
( nice -n 5 ./search_prefix 5 18 1 < tri-A.txt > replay-tri-A.log 2>&1; echo "# finished $(date -u +%FT%TZ)" >> replay-tri-A.log ) &
( nice -n 5 ./search_prefix 5 18 1 < tri-B.txt > replay-tri-B.log 2>&1; echo "# finished $(date -u +%FT%TZ)" >> replay-tri-B.log ) &
{
echo "\$ ./search 5 18 1 count 2 62"; nice -n 5 ./search 5 18 1 count 2 62 2>&1
while read a lo hi; do echo "\$ ./search_parts 5 18 $a $lo $hi"; nice -n 5 ./search_parts 5 18 $a $lo $hi 2>&1; done < pair-ranges.txt
echo "# finished $(date -u +%FT%TZ)"
} > replay-singles-pairs.log 2>&1
wait
echo done > REPLAY.DONE
