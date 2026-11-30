#!/usr/bin/env bash
# usage: run_small.sh OUTDIR
# The small cases asked whole (spheres.py): refutations with DRAT proofs checked by drat-trim, and witnesses.
#   sphere only:      2,5 and 3,10 refuted (a(2) <= 4, a(3) <= 9);  2,4 and 3,9 satisfiable
#   sphere or plane:  3,9 refuted (C(3) <= 8);                       3,8 satisfiable
# DRAT_TRIM names the checker (default: drat-trim on PATH).
cd "$(dirname "$(readlink -f "$0")")"
OUT=${1:-small}; mkdir -p "$OUT"; D=${DRAT_TRIM:-drat-trim}
for q in "2 5" "3 10" "2 4" "3 9" "3 9 --strict" "3 8 --strict"; do
  set -- $q; n=$1; k=$2; s=${3:+_strict}; b=$OUT/q_${n}_${k}${s}
  python3 spheres.py $n ${3:-} $k $b.cnf > $b.build.txt
  cadical -q $b.cnf $b.drat > $b.solver.txt 2>&1
  r=$(grep '^s ' $b.solver.txt); v="-"
  if [ "$r" = "s UNSATISFIABLE" ]; then "$D" $b.cnf $b.drat > $b.check.txt 2>&1; v=$(grep -o 's VERIFIED\|s NOT VERIFIED' $b.check.txt | tail -1); fi
  echo "n=$n K=$k ${3:-sphere-only}: $r | proof: $v | cnf sha256 $(sha256sum $b.cnf | cut -c1-16)"
done | tee $OUT/summary.txt
