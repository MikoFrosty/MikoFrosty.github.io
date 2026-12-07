"""Check the old single-range certificates for the post-fill q4 arrivals."""
import csv
import re
import sys

census, provenance = sys.argv[1:3]
origins = {}
for line in open(provenance):
    fields = list(map(int, re.findall(r"\d+", line)))
    if line.startswith("target_block "):
        current = fields[0]
        origins[current] = []
    if line.startswith("  older_range "):
        origins[current].append(fields)

count, gaps = 0, []
for row in csv.DictReader(open(census)):
    if row["arrival"] != "L":
        continue
    n, x, s, new_h = (int(row[k]) for k in ("state", "probe", "block", "H"))
    possible = [item for item in origins[s] if item[0] <= x <= item[1]]
    if len(origins[s]) != 1 or len(possible) != 1:
        raise ValueError(f"No single-source certificate for block {s}")
    lo, hi, u, pairs, old_h, branch = possible[0]
    j = u + 1 + 2 * (x - lo)
    assert branch == 1 and j < s <= n and j < u + 2 * pairs
    assert row["gate"] == "1" and x // j == 2 and old_h - x // j == new_h - 3
    count += 1
    gaps.append(n - j)
print(f"{count:,} same-segment witnesses; lag {min(gaps):,} to {max(gaps):,}")
