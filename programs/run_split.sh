#!/usr/bin/env bash
# usage: run_split.sh N K [x,y,z]
# Builds the two-case questions (split4.py), solves each with CaDiCaL, checks every refutation with drat-trim,
# and writes OUT/summary.txt. With a point as third argument the non-planar question is asked with that point
# forced in (A_sym.cnf; see split4.py for when this is allowed) instead of the plain A.cnf.
# PLANAR_ONLY=1 asks only the planar questions. # DRAT_TRIM names the checker (default: drat-trim on PATH).
cd "$(dirname "$(readlink -f "$0")")"
N=$1; K=$2; FIX=$3; OUT=split_${N}_${K}${PLANAR_ONLY:+_planar}
D=${DRAT_TRIM:-drat-trim}
python3 split4.py $N $K $OUT ${FIX:+--fix $FIX} ${PLANAR_ONLY:+--planar-only} > $OUT.build.txt 2>&1 || { echo "build failed"; exit 3; }
A=$OUT/A.cnf; [ -n "$FIX" ] && A=$OUT/A_sym.cnf
: > $OUT/summary.txt
for f in $A $OUT/B_*.cnf; do
  [ -e "$f" ] || continue
  b=${f%.cnf}
  cadical -q "$f" "$b.drat" > "$b.solver.txt" 2>&1
  r=$(grep '^s ' "$b.solver.txt")
  v="-"
  if [ "$r" = "s UNSATISFIABLE" ]; then "$D" "$f" "$b.drat" > "$b.check.txt" 2>&1; v=$(grep -o 's VERIFIED\|s NOT VERIFIED' "$b.check.txt" | tail -1); fi
  echo "$(basename $b): $r | proof: $v | cnf sha256 $(sha256sum "$f" | cut -c1-16)" >> $OUT/summary.txt
done
cat $OUT.build.txt
echo "satisfiable: $(grep -c 's SATISFIABLE' $OUT/summary.txt); refuted: $(grep -c 's UNSATISFIABLE' $OUT/summary.txt); refutations verified: $(grep -c 's VERIFIED' $OUT/summary.txt)"
