"""Paired bootstrap on maze instances, never treating three runs as independent mazes."""
import csv
import random
import statistics
import sys
from collections import defaultdict

from measurements import FIXED, baseline, measurements

def read(file):
    cases = defaultdict(lambda: defaultdict(list))
    for row in measurements(file):
        cases[row["kind"], int(row["seed"])][row["algo"]].append(float(row["total"]))
    return {case: {k: statistics.mean(t) for k,t in algs.items()} for case,algs in cases.items()}

train, test = map(read, sys.argv[1:3])
if train.keys() & test.keys():
    raise ValueError("Training and evaluation inputs overlap")
names = list(next(iter(test.values())))
out = csv.writer(sys.stdout)
out.writerow(["policy", "reference", "case_win_rate", "reduction", "low", "high"])
rng = random.Random(31)
inputs = list(test.values())
resamples = [rng.choices(range(len(inputs)), k=len(inputs)) for _ in range(1000)]

def compare(policy, reference):
    x = [item[policy] for item in inputs]
    y = [item[reference] for item in inputs]
    wins = sum(a < b for a,b in zip(x,y))/len(x)
    boot = sorted(1 - sum(x[j] for j in ids)/sum(y[j] for j in ids) for ids in resamples)
    out.writerow([policy, reference, wins, 1-sum(x)/sum(y), boot[24], boot[974]])

for base in ("D","B"):
    fixed = [k for k in names if k in FIXED and k[0] == base]
    single = min(fixed, key=lambda k: sum(v[k] for v in train.values()))
    compare(base, single)
    for v in inputs:
        v[base+"avg"] = statistics.mean(v[k] for k in fixed)
    compare(base, base+"avg")
for name in sorted(names):
    if name in ("B","D") or name in FIXED:
        continue
    compare(name, baseline(name))

# 추가 비교의 식별자는 (policy, reference) 쌍이다.
for a,b in [("Lm2","d_fast"),("Adaptive","Lm2"),("bi","Adaptive"),("Castar","astar"),
            ("Pastar","astar"),("Zastar","astar"),("greedy","d_fast")]:
    compare(a,b)
