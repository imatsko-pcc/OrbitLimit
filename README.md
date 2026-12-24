# Planet Spacing

**How close can two planets orbit before their gravity wrecks the system?**

This program puts two planets around a star, runs the gravity for 1,000 orbits, and checks if they
get too close to each other. Then it moves them a little farther apart and tries again.

![Graph of planet spacing against how many orbits each system lasted](results/spacing.png)

## Results

| Spacing (k) | What happened |
|---|---|
| 2.0 to 2.9 | Every system broke, after 2 to 163 orbits |
| 3.0 to 3.4 | Every system survived 1,000 orbits, even though theory doesn't promise it |
| 3.5 to 5.0 | Every system survived 1,000 orbits, like the theory says |

k is the spacing measured in mutual Hill radii, which is roughly the distance where the planets'
pull on each other starts to matter compared to the star's pull. The dashed line at k = 3.46 is
where theory says two planets on circular orbits are safe from close encounters.

Using smaller steps shows that the edge isn't clean. k = 2.84 survives, but k = 2.85 breaks:

![Graph of the same experiment in steps of 0.01](results/zoom.png)

## How to run it

You need [Python 3](https://www.python.org/downloads/).

### In VS Code

1. **File > Open Folder** and pick this folder.
2. Install the Python extension if VS Code asks.
3. First time only: **Terminal > Run Task > Install requirements**.
4. Press **F5** and type a number from the menu. Choice 2 is the main experiment.

### In a terminal

```
git clone https://github.com/imatsko-pcc/planet-spacing.git
cd planet-spacing
python -m pip install -r requirements.txt
python run.py
```

The graph opens at the end and is saved in the `results` folder. If you don't have `g++` or
`clang++`, it uses the compiler that `requirements.txt` installs.

## Menu

| Choice | Experiment |
|---|---|
| 1 | One planet, comparing Euler's method to leapfrog |
| 2 | Main experiment: k = 2.0 to 5.0 in steps of 0.1 |
| 3 | Zoom in near the switch, in steps of 0.01 |
| 4 | Planets 10 times lighter |
| 5 | Planet 2 starts at a different angle |
| 6 | Survivors near the edge for 10,000 orbits |

## How it works

- Every object pulls on every other one with acceleration = M / r², pointed toward that object.
- The planets move using leapfrog: half a speed update, a full move, new gravity, then the other
  half of the speed update. There are 200 steps in each orbit.
- A system "breaks" when the planets get closer than 1 mutual Hill radius.
- Each planet is 0.001 times the mass of the star, about like Jupiter and the Sun.

Systems right at the edge are chaotic, so changing the step size can change which ones survive.

## Files

| File | What it does |
|---|---|
| `planets.cpp` | All of the physics, and saves the results |
| `run.py` | Compiles `planets.cpp`, runs it, and draws the graph |
| `results/` | The data (`.csv`) and graphs (`.png`) |
| `notes.md` | My notes and questions |

To change the planet mass or steps per orbit, edit the constants at the top of `planets.cpp`.
The spacing, angle, and number of orbits are in `main()`, one line for each menu choice.
