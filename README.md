# Orbit Limit

How close can two planets orbit before their gravity makes the system unstable?

## Summary

I simulated two planets orbiting a star at different spacings and measured how long each system lasted. At each spacing I tested 50 starting angles. Survival climbed from 12% at a spacing of 2.90 to 100% at 3.06, so the limit is a narrow range and not a single point. Theory puts the limit for planets this heavy at about 3.01, inside that range.

![Percent of systems that survived near the limit](results/fiftyangleszoom.png)

Spacing is measured in mutual Hill radii, a unit explained in section 2.

## 1. Why I built it

In my team's game, the planets pull on the probe but not on each other. I wanted to know what happens when the planets pull on each other too, and how close they can get before their orbits become unstable.

## 2. Where the science comes from

The setup and formulas came from a written project plan. The research behind them is listed in the references.

* **Gravity:** every object pulls on every other object with acceleration = M / r², where M is the mass of the object pulling and r is the distance. My game uses the same formula.
* **Spacing:** distance is measured in mutual Hill radii, a unit based on the masses of the planets and their distance from the star. It is roughly the distance where the planets' pull on each other starts to compete with the star's pull [2].
* **The theory limit:** Gladman showed that two planets on circular orbits will never have a close encounter if they start far enough apart [1]. For very light planets that spacing is 2√3, or about 3.46 mutual Hill radii [2]. For heavier planets it is smaller [3]. With the masses I used, the formula gives about 3.01, or 3.24 for the planets that are 10 times lighter.

## 3. How I approached it

**Start with a known answer.** One planet on a circular orbit should stay at the same distance forever. I tested that first, so that any change had to be an error in my code. It failed, which led to the first fix in section 5.

**Use simple numbers.** The gravity constant, the mass of the star, and the distance of planet 1 are all set to 1. This keeps the math simple, and the result applies to a system of any size with the same mass ratios.

**Choose the planets.** Each planet has 0.001 times the mass of the star, which is close to Jupiter and the Sun. They start on opposite sides of the star.

**Define unstable.** A system fails when the planets come within 1 mutual Hill radius of each other. At that distance their pull on each other is strong enough to change both orbits.

**Change one thing at a time.** Only the spacing changes in the main experiment. The extra tests each change one other thing: mass, starting angle, or number of orbits.

**Question the result.** After finding the limit, I tested whether it came from physics or from my settings.

## 4. Results

### Main experiment

![Planet spacing and orbits survived](results/spacing.png)

Every system from 2.0 to 2.9 failed. Every system from 3.0 to 5.0 survived. The side axis is a log scale, so each main line is 10 times the one below it. The dashed line is the theory limit.

### Closer look at the limit

![Results in steps of 0.01](results/zoom.png)

I repeated the test in steps of 0.01. The limit is not a clean line: k = 2.84 survived, but k = 2.85 failed. The last system to fail was k = 2.92.

### Lighter planets

![Results with lighter planets](results/lighter.png)

With planets 10 times lighter, systems failed up to k = 3.1 and survived from 3.2. Theory puts this limit at 3.24, higher than for the heavier planets. One system at k = 2.5 survived even though wider systems failed.

### Different starting angle

![Results with a 90 degree starting angle](results/angle.png)

With planet 2 starting at 90 degrees instead of 180, the system at k = 3.0 failed. Starting position affects the limit.

### Longer runs

![Results for 10,000 orbits](results/longer.png)

All eight systems from k = 3.0 to 3.7 also survived 10,000 orbits.

### 50 starting angles

![Percent of systems that survived at each spacing](results/fiftyangles.png)

The angle test showed that one starting position is not enough to locate the limit. I ran 50 angles, spread evenly around the full circle, at each of the 31 spacings. That is 1,550 systems.

| Spacing (k) | Survived |
|---|---|
| 2.0 to 2.8 | 0% to 8% |
| 2.9 | 12% |
| 3.0 | 62% |
| 3.1 to 5.0 | 100% |

I predicted that 10% would survive at k = 3.0. The result was 62%. The starting angle changes when the planets first pass each other, and near the limit that is enough to decide the outcome. Below the limit most angles fail, and above it none do.

A second run in steps of 0.01, shown under the Summary, placed the last failure at k = 3.05. Repeating the first run with 100, 400, and 800 steps per orbit gave 60% to 66% at k = 3.0, and 100% at every spacing from 3.1 up.

## 5. Debugging

### The planet drifted away from the star

**Problem:** In the first test, the planet should have stayed at a distance of 1.000. After 100 orbits it was at 5.376.

**Cause:** The simulation used Euler's method, which moves the planet along its current direction and then updates its speed. An orbit always curves, so each step lands slightly too far out, and the errors add up. Smaller steps only slowed the drift: 10 times more steps still ended at 2.357.

**Fix:** I switched to the leapfrog method, which is widely used for gravity simulations [4]. It updates half of the speed, moves the planet, recalculates gravity, and then updates the other half. The errors no longer build up, and the planet stayed at 1.000.

### Different compilers gave different results

**Problem:** The same code built with two compilers disagreed on 12 of 111 systems near the limit. Four of those changed between failing and surviving.

**Cause:** One compiler combined a multiplication and an addition into a single step, which rounds the result differently. The difference is tiny, but systems near the limit are chaotic, so it grows until it changes the outcome.

**Fix:** I added the setting `-ffp-contract=off`, which makes both compilers round the same way. All 111 results then matched.

### The step size changed the outcome

**Problem:** The system at k = 2.9 failed with 200 steps per orbit but survived with 400. That raised the question of whether the limit was real.

**Cause:** This is the same chaos. A new step size creates slightly different errors, which is enough to change a single system near the limit.

**Fix:** No step size removes chaos, so I tested whether the overall result depended on it. I repeated 111 systems at six step sizes from 100 to 3,200 per orbit. Single systems changed, but the last one to fail was always k = 2.91 or 2.92 for that starting angle.

### Others who ran into this

These are known problems. I found these discussions after my fixes were in place, and they reached the same solutions.

* **Drifting planets:** a programmer building a solar system in Java saw the orbits keep growing. The cause was Euler's method, and leapfrog was suggested. [Physics Forums](https://www.physicsforums.com/threads/simulating-the-solar-system-with-n-body-simulation-in-java.803159/post-5042482)
* **Different compiler results:** a programmer got different numbers after a compiler update. The same setting, `-ffp-contract=off`, fixed it. [LLVM issue 91824](https://github.com/llvm/llvm-project/issues/91824)

## 6. What does this mean?

The results agree with theory. The formula puts the limit at about 3.01, and survival climbed from 12% to 100% between 2.90 and 3.06. The last failure was at 3.05, slightly above the formula. This is expected, because the formula is an approximation for circular orbits, and the planets' pull on each other keeps these orbits from being perfect circles.

Some systems survived below the limit. This does not break the rule, because the rule only says when planets are safe. It does not say that closer planets must fail.

The same pattern appears in research on Kepler-36, a real star with two planets on very close orbits [5]. That team also counted a close encounter as two planets coming within one Hill radius. In their simulations, no system that met the stability rule had a close encounter, while 616 of 858 systems that did not meet it had one.

They also used stability to learn about the planets. If the planets were too heavy, the system could not last, so their masses had to be below a certain limit. My project is a much simpler version of the same idea, in code that students can run and change.

## 7. How to Run This Yourself

1. Open this folder in VS Code and install the Python extension if asked.
2. The first time only, select **Terminal > Run Task > Install requirements**. This includes a C++ compiler.
3. Press **F5** and choose 2 for the main experiment, 7 for the 50 angles test, or 8 for the closer look at the limit.

`planets.cpp` runs the physics. `run.py` builds it and draws the graphs, and was my first Python project. `notes.md` contains my observations and predictions, how the graphs were designed, and how the 50 angles test works. Graphs and data are saved in `results`.

## References

1. Gladman, B. (1993). Dynamics of Systems of Two Close Planets. *Icarus*, 106, 247. [Link](https://ui.adsabs.harvard.edu/abs/1993Icar..106..247G/abstract)
2. Petit, A. C., Pichierri, G., Davies, M. B., and Johansen, A. (2020). The path to instability in compact multi-planetary systems. Section 2.1, equations 1 and 2, cover two planets. [arXiv:2006.14903](https://arxiv.org/abs/2006.14903)
3. Obertas, A., Van Laerhoven, C., and Tamayo, D. (2017). The stability of tightly-packed, evenly-spaced systems of Earth-mass planets orbiting a Sun-like star. Section 2.1, equation 5, gives the limit for two planets. [arXiv:1703.08426](https://arxiv.org/abs/1703.08426)
4. Dehnen, W., and Read, J. I. (2011). N-body simulations of gravitational dynamics. [arXiv:1105.1082](https://arxiv.org/abs/1105.1082)
5. Carter, J. A., et al. (2012). Kepler-36: A Pair of Planets with Neighboring Orbits and Dissimilar Densities. *Science*, 337, 556. [arXiv:1206.4718](https://arxiv.org/abs/1206.4718)

## License

[MIT License](LICENSE)
