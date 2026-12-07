"""Check complete coverage of both high-side cohorts using the replay's witnesses."""
import csv
import re
import sys
census, provenance = sys.argv[1:3]
origins = {}
sizes = {}
for line in open(provenance):
    fields = tuple(map(int, re.findall(r"\d+", line)))
    if line.startswith("target_block "):
        current = fields[0]
    elif line.startswith("  older_range "):
        assert current not in origins
        origins[current] = fields
for row in csv.DictReader(open(census)):
    if row["arrival"] != "H":
        continue
    t, x, s, nh = (int(row[k]) for k in ("state", "probe", "block", "H"))
    lo, hi, u, pairs, oh, branch = origins[s]
    assert lo <= x <= hi
    j = u + 1 + 2*(x-lo) if branch==1 else u + 2*(hi+1-x)
    assert u < j <= u+2*pairs < s <= t
    assert row["gate"]=="2" and x//j==4 and nh-oh==2
    assert nh-3-(oh-x//j)==3
    sizes[s] = sizes.get(s,0)+1
assert all(k==5160 for k in sizes.values()) and len(sizes)==2
for s,k in sizes.items():
    print(s, k, "older", "upper" if origins[s][-1]==1 else "lower", "branch; segment gap 3")
