# Planet Spacing

How close can two planets orbit before their gravity wrecks the system?

This project simulates a star and two planets, starting with the planets close together and moving them farther apart each run. A system "breaks" when the planets get within one mutual Hill radius of each other, roughly where their pull on each other starts to compete with the star's. If that doesn't happen within 1,000 orbits, the system survived.

## Why I did this

In my team's game, the planets pull on the probe but not on each other. I wanted to know what happens when the planets pull on each other too, and how close they can get before their orbits become unstable.

## How this can help researchers

When astronomers find planets around another star, they can run simulations like this to check if the system could really last. If the measured masses and distances make it fall apart quickly, some of those measurements might be off. Researchers use much more detailed tools than mine, but this is a small version of the same idea that other students can run and change.

## Results

![Planet spacing vs. orbits survived](results/spacing.png)

Systems switched from breaking to surviving at a spacing of about 3 mutual Hill radii. Theory says two planets on circular orbits are safe from close encounters above 3.46.

### Extra experiments

**Planets 10 times lighter:** the switch moved up a little, with systems breaking up to k = 3.1, but k = 2.5 survived even though wider systems broke.

![Results with planets 10 times lighter](results/lighter.png)

**Different starting angle:** starting planet 2 at 90 degrees instead of on the opposite side made k = 3.0 break, so where the planets start matters too.

![Results with planet 2 starting at 90 degrees](results/angle.png)

**Longer runs:** all eight systems from k = 3.0 to 3.7 also survived 10,000 orbits.

![Results for 10,000 orbits](results/longer.png)

## How it works

- `planets.cpp` calculates the gravity between all three objects, moves them with the leapfrog method, and saves the results.
- `run.py` compiles `planets.cpp`, runs it, and makes the graph.

## Run it in VS Code

1. Open this folder with **File > Open Folder**.
2. Install the Python extension if VS Code asks.
3. The first time only, run **Terminal > Run Task > Install requirements**. This also installs a C++ compiler in case you don't have one.
4. Press **F5** and choose 2 for the main experiment.

The graph opens when the run finishes and is saved in `results`.

What I found is in `notes.md`.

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
Single systems near the edge can flip when the step size changes, but the edge itself barely moves. With six step sizes from 100 to 3,200 per orbit, the last system to break was always k = 2.91 or 2.92. The starting angle does move it, and I've only tried two angles.

**What did I learn?**<br>
A lot about Python. This is my first project with it.

**What could improve it?**<br>
Using it for something real, like testing planet systems that astronomers have actually found.

## License

This project uses the [MIT License](LICENSE).
