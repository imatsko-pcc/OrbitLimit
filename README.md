# How close can two planets orbit?

`planets.cpp` does the physics. `run.py` compiles it, runs every spacing, and draws the graph.

## Run it in VS Code

1. **File > Open Folder** and choose this `planet-spacing` folder (the folder, not a single file).
2. Install the Python extension if VS Code suggests it.
3. First time only: **Terminal > Run Task > Install requirements**.
4. Press **F5**.

The table prints in the terminal, and the graph opens and is saved to `results/spacing.png`.
You don't need to install a C++ compiler: if there is no `g++` or `clang++`, it uses the one
from step 3.

For Part 5, pick an experiment from the dropdown in the Run and Debug panel, then press F5.
Write your guess down first.

## Without VS Code

    pip install -r requirements.txt
    python run.py            (or: zoom, lighter, angle, longer)

## Changing things

Mass, starting angle, number of orbits and step size are at the top of `run.py`.
Results right at the edge can come out differently on another computer or with another
step size, because those systems are chaotic: a tiny rounding difference grows until it
changes the outcome.
