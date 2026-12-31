"""Regression tests for the two maze timing reports."""
import csv
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

from measurements import STANDARD, measurements

HERE = Path(__file__).resolve().parent
FIELDS = ("kind seed w h a b n edges dead cross corridor degree cycles rep algo total "
          "prep search rooms expanded checks back peak bytes alloc length ref ratio "
          "extra look work prepBytes").split()


def sample(seed):
    rows = []
    for rep in range(3):
        for name in sorted(STANDARD):
            row = dict.fromkeys(FIELDS, 1)
            row.update(kind="open", seed=seed, rep=rep, algo=name,
                       total={"B": 10, "D": 40, "bi": 5, "Adaptive": 20}.get(name, 8))
            rows.append(row)
    return rows


def write(path, rows):
    with path.open("w", newline="") as f:
        writer = csv.DictWriter(f, FIELDS)
        writer.writeheader()
        writer.writerows(rows)


class Reports(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.train = Path(folder.name) / "train.csv"
        self.test = Path(folder.name) / "test.csv"

    def test_bfs_reference(self):
        write(self.train, sample(101))
        write(self.test, sample(10001))
        subprocess.run([sys.executable, "-B", HERE / "report.py", self.test],
                       check=True, stdout=subprocess.DEVNULL)
        with open(str(self.test) + ".summary.csv") as f:
            summary = {r["algo"]: r for r in csv.DictReader(f) if r["kind"] == "all"}
        self.assertEqual(summary["bi"]["base"], "B")
        self.assertAlmostEqual(float(summary["bi"]["gain"]), 0.5)
        result = subprocess.check_output([sys.executable, "-B", HERE / "paired.py",
                                          self.train, self.test], text=True)
        paired = {(r["policy"], r["reference"]): float(r["reduction"])
                  for r in csv.DictReader(result.splitlines())}
        self.assertEqual(paired["bi", "B"], 0.5)
        self.assertEqual(paired["bi", "Adaptive"], 0.75)
        self.assertNotIn(("bi", "D"), paired)

    def test_input_win_rate_uses_three_run_mean(self):
        write(self.train, sample(101))
        rows = sample(10001) + sample(10002)
        for row in rows:
            if row["algo"] == "bi" and row["seed"] == 10002:
                row["total"] = (1, 1, 58)[row["rep"]]
        write(self.test, rows)
        result = subprocess.check_output([sys.executable, "-B", HERE / "paired.py",
                                          self.train, self.test], text=True)
        pair = next(r for r in csv.DictReader(result.splitlines())
                    if (r["policy"], r["reference"]) == ("bi", "B"))
        # Five wins in six runs, but only one winning maze out of two.
        self.assertEqual(float(pair["case_win_rate"]), 0.5)
        self.assertEqual(float(pair["reduction"]), -0.25)

    def test_incomplete_run(self):
        write(self.test, sample(10001))
        with self.assertRaisesRegex(ValueError, "incomplete full input"):
            list(measurements(self.test, "full"))

    def test_bad_samples(self):
        rows = sample(101)
        for bad, reason in [
            (rows + [rows[0]], "duplicate"),
            ([r for r in rows if r["algo"] != "bi" or r["rep"] != 1], "missing"),
            ([r for r in rows if r["rep"] != 2], "missing"),
            ([dict(rows[0], a=2)] + rows[1:], "inconsistent"),
            ([dict(rows[0], total="nan")] + rows[1:], "invalid time"),
        ]:
            with self.subTest(reason=reason):
                write(self.test, bad)
                with self.assertRaisesRegex(ValueError, reason):
                    list(measurements(self.test))


if __name__ == "__main__":
    unittest.main()
