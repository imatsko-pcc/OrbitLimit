# file:    run.py
# author:  imatsko
# brief:   Orbit Limit: compiles planets.cpp, runs it, and then graphs the results
# date:    2026-12-24
#
# planets.cpp does all of the physics. This file only does 3 things:
#   1. compile planets.cpp
#   2. run it (this is where the menu shows up)
#   3. graph the file that it saved

import csv
import math
import os
import shutil
import subprocess
import sys

import matplotlib.pyplot as plt

PLANET_MASS = 0.001  # same as planets.cpp (star = 1)

# title of the graph for each file
TITLES = {
    "spacing": "How long two planets lasted at each spacing",
    "zoom": "Zoomed in near the switch (steps of 0.01)",
    "lighter": "Planets 10 times lighter",
    "angle": "Planet 2 starting at 90 degrees",
    "longer": "Survivors near the edge for 10,000 orbits",
    "fiftyangles": "50 starting angles at each spacing",
    "fiftyangleszoom": "50 starting angles near the limit (steps of 0.01)",
}

# everything runs from the folder that this file is in
os.chdir(os.path.dirname(os.path.abspath(__file__)))
os.makedirs("results", exist_ok=True)


# compiles planets.cpp with whichever compiler the computer has
def compileProgram():
    if shutil.which("g++"):
        compiler = ["g++"]
    elif shutil.which("clang++"):
        compiler = ["clang++"]
    else:
        compiler = [sys.executable, "-m", "ziglang", "c++"]  # comes from requirements.txt

    # -ffp-contract=off makes every compiler round the same way
    print("Compiling planets.cpp...")
    subprocess.run(compiler + ["-O2", "-ffp-contract=off", "planets.cpp", "-o", "planets.exe"], check=True)


# returns the csv files in the results folder and when each one was last saved
def getSaveTimes():
    saveTimes = {}
    for name in os.listdir("results"):
        if name.endswith(".csv"):
            saveTimes[name] = os.stat("results/" + name).st_mtime_ns
    return saveTimes


# the theory limit for two planets: 2 x sqrt(3) / (1 + 2 x sqrt(3) x X)
# this is equation 5 in Obertas et al. (2017), reference 3 in the README
def theoryLimit(planetMass):
    X = (2 * planetMass / 3) ** (1 / 3) / 2
    return 2 * math.sqrt(3) / (1 + 2 * math.sqrt(3) * X)


# draws the dashed line for the theory limit
def drawTheoryLine(planetMass):
    limit = theoryLimit(planetMass)
    plt.axvline(limit, color="gray", linestyle="--", label=f"Theory limit (k = {limit:.2f})")


# reads the file and splits it into systems that broke and systems that survived
def readResults(fileName):
    brokeK, brokeOrbits = [], []
    survivedK, survivedOrbits = [], []

    with open(fileName) as file:
        for row in csv.DictReader(file):
            if row["survived"] == "1":
                survivedK.append(float(row["k"]))
                survivedOrbits.append(float(row["orbits"]))
            else:
                brokeK.append(float(row["k"]))
                brokeOrbits.append(float(row["orbits"]))

    return brokeK, brokeOrbits, survivedK, survivedOrbits


# graphs k across the bottom and orbits up the side
def drawGraph(name):
    brokeK, brokeOrbits, survivedK, survivedOrbits = readResults("results/" + name + ".csv")

    plt.figure(figsize=(9, 5.5))

    # the dots, survivors are a different color
    plt.plot(brokeK, brokeOrbits, "s", color="#f47230", label="Broke")
    plt.plot(survivedK, survivedOrbits, "o", color="#257de0", label="Survived")

    # vertical line for the theory
    if name == "lighter":
        drawTheoryLine(PLANET_MASS / 10)
    else:
        drawTheoryLine(PLANET_MASS)

    # labels
    plt.yscale("log")
    plt.ylim(bottom=1)
    plt.gca().yaxis.set_major_formatter("{x:,.0f}")  # shows 1,000 instead of 10^3
    plt.xlabel("Spacing k (mutual Hill radii)")
    plt.ylabel("Orbits survived (log scale)")
    plt.title(TITLES[name], pad=32)
    plt.legend(loc="lower center", bbox_to_anchor=(0.5, 1.0), ncol=3, frameon=False)
    plt.grid(axis="y", alpha=0.3)
    plt.tight_layout()

    # saves the picture and then shows it
    plt.savefig("results/" + name + ".png", dpi=150)
    print("Graph saved to results/" + name + ".png (close the graph window to finish)")
    plt.show()


# graphs k across the bottom and the percent that survived up the side
def drawAngleGraph(name):
    spacings, percents = [], []
    with open("results/" + name + ".csv") as file:
        for row in csv.DictReader(file):
            spacings.append(float(row["k"]))
            percents.append(float(row["percent"]))

    plt.figure(figsize=(9, 5.5))
    plt.plot(spacings, percents, "o-", color="#257de0", label="Survived 1,000 orbits")
    drawTheoryLine(PLANET_MASS)

    # labels
    plt.ylim(-4, 104)
    plt.yticks([0, 25, 50, 75, 100], ["0%", "25%", "50%", "75%", "100%"])
    plt.xlabel("Spacing k (mutual Hill radii)")
    plt.ylabel("Systems that survived")
    plt.title(TITLES[name], pad=32)
    plt.legend(loc="lower center", bbox_to_anchor=(0.5, 1.0), ncol=2, frameon=False)
    plt.grid(axis="y", alpha=0.3)
    plt.tight_layout()

    # saves the picture and then shows it
    plt.savefig("results/" + name + ".png", dpi=150)
    print("Graph saved to results/" + name + ".png (close the graph window to finish)")
    plt.show()


# main part of the program
compileProgram()

before = getSaveTimes()
subprocess.run([os.path.abspath("planets.exe")], check=True)
after = getSaveTimes()

# graphs the file that just got saved (choice 1 doesn't save a file, so there is no graph)
for fileName in after:
    if after[fileName] != before.get(fileName):
        name = fileName.replace(".csv", "")
        if name.startswith("fiftyangles"):
            drawAngleGraph(name)
        else:
            drawGraph(name)
