from collections import Counter
from pathlib import Path
import subprocess
import tempfile
import sys

root = Path(__file__).resolve().parents[1]
logic = Path(sys.argv[1]).resolve()

def run(program, data=""):
    return subprocess.run([root / program], input=data, text=True, check=True,
                          capture_output=True, timeout=5).stdout

def command(args, data="", cwd=None, code=0):
    result = subprocess.run(args, input=data, text=True, cwd=cwd,
                            capture_output=True, timeout=10)
    assert result.returncode == code, (args, result.stderr, result.returncode)
    return result.stdout

phone = root / "Week01_AWK/phone"
single = command([phone, "홍길동"])
assert single == command([phone, "--and", "서울 마포구", "홍길동"])
assert single == command([phone, "--or", "홍길동"])
assert command([phone, "서울", "Andrew"]).count("name :") == 3
assert not command([phone, "--and", "서울", "Andrew"], code=1)
for args in [[], ["--and"], ["--or", ""], ["--and", "["]]:
    command([phone, *args], code=2)

script = root / "Week01_AWK/utol.sh"
with tempfile.TemporaryDirectory() as folder:
    base = Path(folder)
    command([script], "\n", base)
    command([script, base/"missing"], code=1)
    names = ["A b", "-Dash", "한글Test", "x$*?[", ".Hidden", "No\nLine", "123"]
    for i, name in enumerate(names):
        (base/name).write_text(str(i))
    (base/"Dir").mkdir()
    (base/"Link").symlink_to("123")
    insensitive = (base/"a B").exists()
    command([script], "\n", base, int(insensitive))
    for i, name in enumerate(names):
        target = name if insensitive else name.swapcase()
        assert target in [p.name for p in base.iterdir()]
        assert (base/target).read_text() == str(i)
    assert (base/"Dir").is_dir() and (base/"Link").is_symlink()
    if not insensitive:
        (base/"clash").write_text("1")
        (base/"CLASH").write_text("2")
    before = {p.name: p.read_bytes() for p in base.iterdir() if p.is_file()}
    command([script, base], code=1)
    assert before == {p.name: p.read_bytes() for p in base.iterdir() if p.is_file()}
    print("utol case-insensitive filesystem:", insensitive)

game = root / "Project2_Tetris/tetris"
example = "0 1 2\n" + "..........\n"*22
comparison = command([game, "--compare"], example)
assert comparison.splitlines() == [
    "basic x=0 y=20 rotation=0 value=200",
    "modified x=0 y=20 rotation=0 value=2720",
]
assert comparison == command([game, "--compare"], example)
command([game, "--compare"], "7 0 0\n", code=1)
blocked = "0 1 2\n" + "##########\n"*22
assert command([game, "--compare"], blocked).count("no move") == 2
print(comparison.strip())

assert "hello world" in run("Week02_Makefile_GDB/Practice/Build/exefile2")
for i, value in [(1, "1.000000"), (2, "1.500000")]:
    assert value in run(f"Week02_Makefile_GDB/Practice/Debug/gdb{i}").splitlines()[1]

with tempfile.TemporaryDirectory() as folder:
    f = Path(folder) / "input"
    f.write_text("one  \ntwo\n\n" + "x" * 400 + "\nend")
    out = subprocess.check_output([root / "Week02_Makefile_GDB/Practice/Format/main", f], text=True)
    assert out == "one two\n\n" + "x" * 400 + "\nend\n"

cases = list(range(501)) + [999, 1000, 10000, 2147483647]
output = run("Week02_Makefile_GDB/Assignment/main",
             str(len(cases)) + "\n" + "\n".join(map(str, cases))).splitlines()
assert len(output) == len(cases)
for n, line in zip(cases[:-1], output):
    expected = Counter("".join(map(str, range(1, n+1))))
    assert list(map(int, line.split())) == [expected[str(i)] for i in range(10)]
assert sum(map(int, output[-1].split())) == sum(2147483647 - 10**i + 1 for i in range(10))

for w, h in [(1, 1), (1, 9), (10, 1), (2, 2), (7, 12), (30, 20), (100, 100)]:
    for _ in range(10):
        subprocess.run([root / "Project3_Maze/Generator/maze"], input=f"{w} {h}",
                       text=True, check=True, timeout=5)
        rows = Path("maze.maz").read_text().splitlines()
        assert len(rows) == 2*h+1 and all(len(row) == 2*w+1 for row in rows)
        assert sum(row.count(" ") for row in rows) == 2*w*h-1
        seen = {(1, 1)}
        todo = list(seen)
        while todo:
            x, y = todo.pop()
            for dx, dy in [(1, 0), (0, 1), (-1, 0), (0, -1)]:
                q = x+2*dx, y+2*dy
                if rows[y+dy][x+dx] == " " and q not in seen:
                    seen.add(q)
                    todo.append(q)
        assert len(seen) == w*h
        subprocess.run([logic, "maze.maz"], check=True, timeout=5)
print("Page counts and 70 generated mazes passed.")
