#!/usr/bin/env python3
"""Compare a replay of a search in parts with the ledger it replays (30 Nov 2026; the guide's own).

usage: compare_replay.py PARTS.tsv LOG [LOG ...]
The ledger has a header with columns "part" and "nodes". The logs hold lines "PART <part> EXHAUSTED nodes=<count>"
and "COUNTS part=<part> solutions=<s> ...". Reports: parts of the ledger missing from the logs, parts in the logs
that are not in the ledger, parts whose node counts differ, and the total of solutions.
"""
import sys, re
rows = [l.rstrip("\n").split("\t") for l in open(sys.argv[1])]
head, rows = rows[0], rows[1:]
ledger = {r[head.index("part")]: int(r[head.index("nodes")]) for r in rows}
seen, sols, found = {}, 0, 0
for path in sys.argv[2:]:
    for line in open(path):
        m = re.match(r"PART (\S+) EXHAUSTED nodes=(\d+)", line)
        if m:
            assert m.group(1) not in seen, ("part replayed twice", m.group(1))
            seen[m.group(1)] = int(m.group(2))
        m = re.match(r"COUNTS part=(\S+) solutions=(\d+)", line)
        if m: sols += int(m.group(2))
        if "FOUND" in line or line.startswith("WITNESS"): found += 1
missing = sorted(set(ledger) - set(seen)); extra = sorted(set(seen) - set(ledger))
differ = sorted(p for p in ledger if p in seen and ledger[p] != seen[p])
print(f"ledger parts {len(ledger)}, replayed {len(seen)}; missing {len(missing)}, not in the ledger {len(extra)}, "
      f"node counts different {len(differ)}")
print(f"nodes: ledger {sum(ledger.values())}, replay {sum(v for p, v in seen.items() if p in ledger)}; "
      f"solutions in the replay {sols}; FOUND or WITNESS lines {found}")
for p in (missing + extra + differ)[:20]: print("  ", p, ledger.get(p), seen.get(p))
print("REPLAY", "EQUAL" if not missing and not extra and not differ and sols == 0 and found == 0 else "DIFFERENT")
