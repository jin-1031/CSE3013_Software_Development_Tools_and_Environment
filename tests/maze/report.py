"""Aggregate paired timings. Input rows are checked before they are emitted."""
import csv
import math
import sys
from collections import defaultdict
from statistics import mean, median

path = sys.argv[1]
rows = defaultdict(list)
by_case = defaultdict(dict)
with open(path) as f:
    for row in csv.DictReader(f):
        algo = row.pop("algo")
        kind = row.pop("kind")
        r = {k: float(v) for k, v in row.items()}
        case = kind, r["seed"], r["rep"]
        by_case[case][algo] = r
        rows[algo].append((case, r))

for case, group in by_case.items():
    for family in "DB":
        fixed = [k for k in group if k.startswith(family) and len(k) == 5]
        assert len(fixed) == 24
        for label, fn in [("best", min), ("worst", max)]:
            k = fn(fixed, key=lambda key: group[key]["total"])
            rows[family + label].append((case, group[k]))
        rows[family + "avg"].append((case, {col: mean(group[k][col] for k in fixed)
                                                for col in group[family]}))

def summary(items, ref):
    times = sorted(r["total"] for c, r in items)
    data = {key: mean(r[key] for c, r in items) for key in items[0][1]}
    ratios = [r["ratio"] for c, r in items if r["ref"] > 0]
    data["ratio"] = mean(ratios) if ratios else 0
    data["median"] = median(times)
    data["p95"] = times[math.ceil(.95*len(times))-1]
    data["max"] = times[-1]
    data["reach"] = mean(r["length"] >= 0 for c, r in items)
    data["wins"] = mean(r["total"] < by_case[c][ref]["total"] for c, r in items)
    data["gain"] = 1 - mean(times)/mean(by_case[c][ref]["total"] for c, r in items)
    data["saving"] = 1 - data["bytes"]/mean(by_case[c][ref]["bytes"] for c, r in items)
    data["stretch"] = mean(r["ratio"] for c,r in items if r["cycles"] and r["ref"] > 0) if any(
        r["cycles"] and r["ref"] > 0 for c,r in items) else 0
    return data

columns = "total median p95 max rooms expanded checks back peak bytes alloc ratio stretch extra look work prep search prepBytes reach wins gain saving".split()
with open(path + ".summary.csv","w") as f:
    out = csv.writer(f)
    out.writerow(["algo","kind","base"] + columns)
    print("algo mean p95 bytes stretch back probes")
    for name, samples in sorted(rows.items()):
        base = "B" if (name.startswith(("B","b")) or name.endswith(("astar","dijkstra"))) else "D"
        groups = defaultdict(list)
        for case,r in samples:
            groups[case[0]].append((case,r))
        groups["all"] = samples
        for kind, items in groups.items():
            s = summary(items,base)
            out.writerow([name,kind,base]+[round(s[k],6) for k in columns])
            if kind == "all" and not (name[0] in "DB" and name[1:].isdigit()):
                print(name, *(round(s[k],2) for k in "total p95 bytes stretch back extra".split()))
for family in "DB":
    print("single", min((mean(r["total"] for c,r in v), k) for k,v in rows.items()
                        if k[0] == family and k[1:].isdigit()))
