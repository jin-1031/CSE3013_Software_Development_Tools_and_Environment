"""Shared checks for CSV files produced by bench.cpp."""
import csv
import math
from itertools import permutations

FIXED = {family + "".join(order) for family in "DB" for order in permutations("0123")}
SHORTEST = {prefix + algo for prefix in ("", "P", "Z", "C") for algo in ("astar", "dijkstra")}
STANDARD = FIXED | SHORTEST | {
    "D", "B", "d_fast", "b_fast", "bi", "greedy", "Adaptive", "Lm2",
    "PAdaptive", "ZAdaptive", "CAdaptive", "Acheap", "Aturn",
}


def baseline(name):
    if name in {"bi", "B", "Bavg", "Bbest", "Bworst"} or name.startswith("b_"):
        return "B"
    if name in FIXED:
        return name[0]
    if name in SHORTEST:
        return "B"
    if name in {"D", "Davg", "Dbest", "Dworst", "greedy", "ZAdaptive", "PAdaptive", "CAdaptive"}:
        return "D"
    if name.startswith(("d_", "A", "L")):
        return "D"
    raise ValueError(f"Unknown policy: {name}")


def measurements(path, mode=None):
    """A case uses the same maze and endpoints for each policy and repetition."""
    seen = {}
    inputs = {}
    with open(path, newline="") as source:
        for line, row in enumerate(csv.DictReader(source), 2):
            if None in row or None in row.values():
                raise ValueError(f"{path}:{line}: incomplete or extra columns")
            case = row["kind"], int(row["seed"])
            rep, name = int(row["rep"]), row["algo"]
            geometry = tuple(row[k] for k in ("w", "h", "a", "b", "ref"))
            if inputs.setdefault(case, geometry) != geometry:
                raise ValueError(f"{path}:{line}: inconsistent input {case}")
            policies = seen.setdefault((case, rep), set())
            if name in policies:
                raise ValueError(f"{path}:{line}: duplicate {case} rep={rep} {name}")
            policies.add(name)
            total = float(row["total"])
            if not math.isfinite(total) or total <= 0:
                raise ValueError(f"{path}:{line}: invalid time {total}")
            yield row

    if not seen:
        raise ValueError(f"{path}: no measurements")
    expected = set.union(*seen.values()) | STANDARD
    # run.sh supplies the mode so even a missing *entire* maze is detected.
    if mode is not None:
        seeds = {"quick": range(101, 103), "standard": range(101, 121),
                 "full": range(10001, 10021)}[mode]
        kinds = {kind for kind, _ in inputs}
        if len(kinds) != 12 or set(inputs) != {(k, s) for k in kinds for s in seeds}:
            raise ValueError(f"{path}: incomplete {mode} input set")
        if len(expected) != (140 if mode == "quick" else len(STANDARD)):
            raise ValueError(f"{path}: unexpected policy count for {mode}")
    quick = mode == "quick" if mode else "b_stats" in expected
    repeats = 2 if quick else 3
    for name in expected:
        baseline(name)
    for case in inputs:
        for rep in range(repeats):
            missing = expected - seen.get((case, rep), set())
            if missing:
                raise ValueError(f"{path}: missing {case} rep={rep}: {sorted(missing)}")
    if len(seen) != repeats * len(inputs):
        raise ValueError(f"{path}: unexpected repetition number")
