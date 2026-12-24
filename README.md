# Planet Spacing

How close can two planets orbit before their gravity wrecks the system?

This project simulates a star and two planets, starting with the planets close together and moving them farther apart each run. A system "breaks" when the planets get within one mutual Hill radius of each other, roughly where their pull on each other starts to compete with the star's. If that doesn't happen within 1,000 orbits, the system survived.

## Results

![Planet spacing vs. orbits survived](results/spacing.png)

Systems switched from breaking to surviving at a spacing of about 3 mutual Hill radii. Theory says two planets on circular orbits are safe from close encounters above 3.46.

## How it works

- `planets.cpp` calculates the gravity between all three objects, moves them with the leapfrog method, and saves the results.
- `run.py` compiles `planets.cpp`, runs it, and makes the graph.

## Run it in VS Code

1. Open this folder with **File > Open Folder**.
2. Install the Python extension if VS Code asks.
3. The first time only, run **Terminal > Run Task > Install requirements**. This also installs a C++ compiler in case you don't have one.
4. Press **F5** and choose 2 for the main experiment.

The graph opens when the run finishes and is saved in `results`.

My guesses and what happened are in `notes.md`.

## Change the settings

- **Planet mass and steps per orbit:** constants at the top of `planets.cpp`
- **Spacing, angle, and number of orbits:** in `main()`, one line per menu choice

Systems near the edge are chaotic, so even a tiny change in the calculation can change whether they survive. Changing the steps per orbit can flip their result.

## Mission report

**Does the program work?**<br>
Yes, all six menu choices work.

**What breaks?**<br>
Only the planets.

**What problems remain?**<br>
Systems right at the edge can go either way, so the exact switch point isn't certain.

**What did I learn?**<br>
A lot about Python. This is my first project with it.

**What could improve it?**<br>
Using it for something real, like testing planet systems that astronomers have actually found.

## License

This project uses the [MIT License](LICENSE).
