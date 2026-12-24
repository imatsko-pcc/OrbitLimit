"""Compile planets.cpp, run the experiment, and draw the graph.

    python run.py            Parts 1 to 4: checks, 31 systems, results/spacing.csv and .png
    python run.py zoom       Part 5: steps of 0.01 near the switch
    python run.py lighter    Part 5: planets 10 times lighter
    python run.py angle      Part 5: planet 2 starts 90 degrees ahead instead of opposite
    python run.py longer     Part 5: survivors closest to the edge, for 10,000 orbits
"""
import csv
import importlib.util
import math
import os
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
RESULTS = HERE / "results"
PROGRAM = HERE / ("planets.exe" if os.name == "nt" else "planets")

MASS = 0.001             # planet mass (star = 1)
OPPOSITE = 180           # starting angle of planet 2, in degrees
ORBITS = 1000            # stop here and call it a survivor
STEPS_PER_ORBIT = 200
THEORY = 2 * math.sqrt(3)  # = 3.46


# ---------- C++ side ----------

def compile_cpp():
    """Rebuild planets.cpp if it changed since the last build."""
    source = HERE / "planets.cpp"
    if PROGRAM.exists() and PROGRAM.stat().st_mtime > source.stat().st_mtime:
        return
    if shutil.which("g++"):
        compiler = ["g++"] + (["-static"] if os.name == "nt" else [])
    elif shutil.which("clang++"):
        compiler = ["clang++"]
    elif importlib.util.find_spec("ziglang"):
        compiler = [sys.executable, "-m", "ziglang", "c++"]
    else:
        sys.exit("No C++ compiler found. Easiest fix, in the VS Code terminal:\n"
                 f'    "{sys.executable}" -m pip install ziglang\nthen run this again.')
    print("Compiling planets.cpp ...")
    subprocess.run(compiler + ["-O2", "-std=c++17", "-ffp-contract=off", str(source), "-o", str(PROGRAM)], check=True)


def simulate(*args):
    """Run the C++ program and return its table as a list of rows (dicts of numbers)."""
    out = subprocess.run([str(PROGRAM), *map(str, args)], check=True, capture_output=True, text=True).stdout
    return [{name: float(value) for name, value in row.items()} for row in csv.DictReader(out.splitlines())]


def sweep(k_start, k_end, k_step, mass=MASS, angle=OPPOSITE, orbits=ORBITS):
    return simulate("two", mass, angle, orbits, STEPS_PER_ORBIT, k_start, k_end, k_step)


# ---------- Output ----------

def save_csv(rows, name):
    RESULTS.mkdir(exist_ok=True)
    with open(RESULTS / f"{name}.csv", "w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=rows[0].keys())
        writer.writeheader()
        writer.writerows(rows)


def describe(rows):
    broke = [r["k"] for r in rows if not r["survived"]]
    lived = [r["k"] for r in rows if r["survived"]]
    print(f"{len(rows)} systems: {len(broke)} broke, {len(lived)} survived")
    if broke and lived:
        print(f"Largest k that broke:      {max(broke):.2f}")
        print(f"Smallest k that survived:  {min(lived):.2f}")
        print(f"Survivors below k = 3.46:  {sum(k < THEORY for k in lived)}")


def draw(rows, name, title, orbits=ORBITS):
    import matplotlib.pyplot as plt
    ink, muted, grid = "#191919", "#666666", "#e6e6e6"
    fig, ax = plt.subplots(figsize=(9, 5.2), dpi=150)
    for survived, label, color, marker in ((0, "Broke (planets came within 1 Hill radius)", "#f47230", "s"),
                                           (1, f"Survived all {orbits:,} orbits", "#257de0", "o")):
        pts = [r for r in rows if r["survived"] == survived]
        ax.plot([r["k"] for r in pts], [r["orbits"] for r in pts], marker, color=color, label=label,
                markersize=8 if len(rows) < 60 else 6, markeredgecolor="white", markeredgewidth=0.8, zorder=3)
    ax.axvline(THEORY, color=muted, linewidth=1.5, linestyle=(0, (6, 4)), zorder=2)
    ax.set_yscale("log")
    ax.set_ylim(1, orbits * 2.2)
    ax.text(THEORY, 1.25, "  k = 3.46: theory says\n  safe to the right", color=muted, fontsize=9, va="bottom")
    ax.yaxis.set_major_formatter(lambda y, _: f"{y:,.0f}")
    ax.set_xlabel("Spacing k (mutual Hill radii)", color=ink)
    ax.set_ylabel("Orbits survived (log scale)", color=ink)
    ax.set_title(title, loc="left", color=ink, fontsize=13, pad=34)
    ax.legend(loc="lower left", bbox_to_anchor=(-0.01, 1.0), ncols=2, frameon=False, fontsize=9,
              labelcolor=ink, handletextpad=0.3)
    ax.grid(axis="y", color=grid, linewidth=0.8)
    ax.set_axisbelow(True)
    ax.tick_params(colors=muted, which="both", length=0)
    for side, spine in ax.spines.items():
        spine.set_visible(side == "bottom")
        spine.set_color("#bbbbbb")
    fig.tight_layout()
    RESULTS.mkdir(exist_ok=True)
    fig.savefig(RESULTS / f"{name}.png")
    print(f"Saved results/{name}.csv and results/{name}.png")
    if plt.get_backend().lower() != "agg":   # agg = no screen available
        print("Close the graph window to finish.")
        plt.show()


# ---------- The experiments ----------

def main_experiment():
    print("Part 1: one planet, 100 orbits. Distance from the star should stay at 1.000")
    for method in ("euler", "leapfrog"):
        print(f"  {method:9s}{simulate('one', method, 100)[-1]['distance']:.3f}")

    rows = sweep(2.0, 5.0, 0.1)
    print("\nParts 2 and 3: two planets")
    for r in (rows[0], rows[-1]):
        ending = "survived" if r["survived"] else "broke"
        print(f"  k = {r['k']:.0f}: a2 = {r['a2']:.3f}, RH = {r['RH']:.3f}, {ending} after {r['orbits']:.1f} orbits")

    print("\nPart 4: the experiment")
    for r in rows:
        print(f"  k = {r['k']:.1f}   {r['orbits']:8.1f} orbits   {'survived' if r['survived'] else 'broke'}")
    describe(rows)
    save_csv(rows, "spacing")
    draw(rows, "spacing", "How long two planets last at each spacing")


def compare_with_main(rows):
    """Print which spacings ended differently from the main experiment."""
    changed = [f"{a['k']:.1f}" for a, b in zip(rows, sweep(2.0, 5.0, 0.1)) if a["survived"] != b["survived"]]
    print("Spacings that ended differently from Part 4:", ", ".join(changed) or "none")


def zoom():
    rows = sweep(2.5, 3.6, 0.01)
    describe(rows)
    save_csv(rows, "zoom")
    draw(rows, "zoom", "Zooming in on the switch, in steps of 0.01")


def lighter():
    rows = sweep(2.0, 5.0, 0.1, mass=MASS / 10)
    describe(rows)
    compare_with_main(rows)
    save_csv(rows, "lighter")
    draw(rows, "lighter", "Planets 10 times lighter")


def angle():
    rows = sweep(2.0, 5.0, 0.1, angle=90)
    describe(rows)
    compare_with_main(rows)
    save_csv(rows, "angle")
    draw(rows, "angle", "Planet 2 starting 90° ahead of planet 1")


def longer():
    edge = [r["k"] for r in sweep(2.0, 5.0, 0.1) if r["survived"]][:8]
    rows = [sweep(k, k, 1, orbits=10_000)[0] for k in edge]
    for r in rows:
        print(f"  k = {r['k']:.1f}   {r['orbits']:9.1f} orbits   {'survived' if r['survived'] else 'broke'}")
    save_csv(rows, "longer")
    print("Saved results/longer.csv")


if __name__ == "__main__":
    experiments = {"main": main_experiment, "zoom": zoom, "lighter": lighter, "angle": angle, "longer": longer}
    choice = sys.argv[1] if len(sys.argv) > 1 else "main"
    if choice not in experiments:
        sys.exit(__doc__)
    if importlib.util.find_spec("matplotlib") is None:
        sys.exit(f'matplotlib is missing. In the VS Code terminal:\n    "{sys.executable}" -m pip install matplotlib')
    compile_cpp()
    experiments[choice]()
