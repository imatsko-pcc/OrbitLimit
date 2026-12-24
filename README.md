# Planet Spacing

How close can two planets orbit before their gravity wrecks the system?

- `planets.cpp` does the physics and saves the results to a file.
- `run.py` compiles `planets.cpp`, runs it, and graphs the file.

## How to run it in VS Code

1. **File > Open Folder** and pick this folder.
2. Install the Python extension if VS Code asks.
3. First time only: **Terminal > Run Task > Install requirements**.
4. Press **F5** and type a number from the menu. Choice 2 is the main experiment.

The graph opens at the end and is saved in the `results` folder.

If you don't have `g++` or `clang++`, it uses the compiler that step 3 installs.

## Part 5

Choices 3 to 6 are the Part 5 experiments. Write your guess in `notes.md` before you run one.

## Changing things

The planet mass and steps per orbit are constants at the top of `planets.cpp`.
The spacing, angle, and number of orbits are in `main()`, one line for each menu choice.

Systems right at the edge can end differently if you change the steps per orbit. They are
chaotic, so a tiny rounding difference grows until it changes the result.
