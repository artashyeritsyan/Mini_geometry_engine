"""Run from the gcov build directory through the coverage target."""
import json
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[1]


def excluded(path):
    return path.parts[1] in {"Actions", "Network", "Parser"} or path.stem == "Controller"


notes = []
for source in sys.argv[2:]:
    path = Path(source).relative_to(root)
    target = "run_tests" if path.parts[0] == "tests" else "hvh_core"
    note = Path("CMakeFiles") / (target + ".dir") / (str(path) + ".gcno")
    note.with_suffix(".gcda").unlink(missing_ok=True)
    if not excluded(path):
        notes.append(note)

subprocess.run([sys.argv[1], "--output-on-failure"], check=True)

# Inline functions can appear in multiple translation units. Count each line once.
lines = {}
for note in notes:
    data = json.loads(subprocess.check_output(["gcov", "-jt", note]))
    for entry in data["files"]:
        path = Path(entry["file"])
        if root / "Source" not in path.parents and root / "Headers" not in path.parents:
            continue
        relative = path.relative_to(root)
        if excluded(relative):
            continue
        hits = lines.setdefault(relative, {})
        for line in entry["lines"]:
            number = line["line_number"]
            hits[number] = hits.get(number, 0) + line["count"]

if not lines:
    sys.exit("No project coverage data found")


def row(name, covered, total):
    percent = f"{covered / total:.2%}" if total else "-"
    return f"{str(name):48} {covered:6}/{total:<6} {percent:>8}"


report = [f"{'Project file':48} {'Lines hit/all':>13} {'Coverage':>8}"]
covered = total = 0
for path, hits in sorted(lines.items()):
    count = sum(value > 0 for value in hits.values())
    report.append(row(path, count, len(hits)))
    covered += count
    total += len(hits)
report.append(row("Total", covered, total))
summary = "\n".join(report) + "\n"
Path("coverage.txt").write_text(summary)
print(summary)
