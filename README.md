# Orbit Limit

How close can two planets orbit before their gravity makes the system unstable?

## Summary

I simulated two planets orbiting a star at 31 different spacings and measured how long each system lasted. Systems became stable at a spacing of about 3 mutual Hill radii. Theory guarantees safety above 3.46, so some systems survived without that guarantee. I then tested 50 starting angles at each spacing. The share of systems that survived rose from 12% at 2.9 to 62% at 3.0 and 100% at 3.1, so the limit is a narrow range and not a single point.

## 1. Why I built it

In my team's game, the planets pull on the probe but not on each other. I wanted to know what happens when the planets pull on each other too, and how close they can get before their orbits become unstable.

## 2. Where the science comes from

The setup and formulas came from a written project plan. The research behind them is listed in the references.

* **Gravity:** every object pulls on every other object with acceleration = M / r², where M is the mass of the object pulling and r is the distance. My game uses the same formula.
* **Spacing:** distance is measured in mutual Hill radii, a unit based on the masses of the planets and their distance from the star. It is roughly the distance where the planets' pull on each other starts to compete with the star's pull [2].
* **The 3.46 line:** Gladman showed that two planets on circular orbits will never have a close encounter if they start far enough apart [1]. In mutual Hill radii, that spacing is 2√3, or about 3.46 [2].

## 3. How I approached it

**Start with a known answer.** One planet on a circular orbit should stay at the same distance forever. I tested that first, so that any change had to be an error in my code. It failed, which led to the first fix in section 6.

**Use simple numbers.** The gravity constant, the mass of the star, and the distance of planet 1 are all set to 1. This keeps the math simple, and the result applies to a system of any size with the same mass ratios.

**Choose the planets.** Each planet has 0.001 times the mass of the star, which is close to Jupiter and the Sun. They start on opposite sides of the star.

**Define unstable.** A system fails when the planets come within 1 mutual Hill radius of each other. At that distance their pull on each other is strong enough to change both orbits.

**Change one thing at a time.** Only the spacing changes in the main experiment. The extra tests each change one other thing: mass, starting angle, or number of orbits.

**Question the result.** After finding the limit, I tested whether it came from physics or from my settings.

## 4. How I designed the graphs

**The bottom axis is spacing (k)** because it is the one thing I controlled. I used mutual Hill radii instead of plain distance because heavier planets need more room. For example, k = 3 places planet 2 at a distance of 1.30 for my main planets but 1.13 for the lighter ones. Using k makes the two tests comparable and lets the 3.46 line apply to both.

**The range is 2.0 to 5.0** because it covers both sides of the 3.46 line. Steps of 0.1 give 31 systems.

**The side axis is orbits survived** because it is what I measured. Orbits are easier to compare than seconds or years, since the length of a year depends on the system.

**The side axis uses a log scale**, where each line is 10 times the one below it. Results ranged from 2 orbits to 1,000. On a normal scale, most of the failed systems would be squeezed together at the bottom.

**The 50 angles graph uses percent survived on its side axis.** Each spacing has 50 results instead of one, and a percent shows them all in a single point.

**Blue circles** survived the full test. They sit at 1,000 because the test ends there. **Orange squares** failed. **The dashed line** marks 3.46, so the simulation can be compared with theory.

## 5. Results

### Main experiment

![Planet spacing and orbits survived](results/spacing.png)

Every system from 2.0 to 2.9 failed. Every system from 3.0 to 5.0 survived.

### Closer look at the limit

![Results in steps of 0.01](results/zoom.png)

I repeated the test in steps of 0.01. The limit is not a clean line: k = 2.84 survived, but k = 2.85 failed. The last system to fail was k = 2.92.

### Lighter planets

![Results with lighter planets](results/lighter.png)

With planets 10 times lighter, systems failed up to k = 3.1. One system at k = 2.5 survived even though wider systems failed.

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

A second run in steps of 0.01 placed the last failure at k = 3.05. Repeating the main test with 100, 400, and 800 steps per orbit gave 60% to 66% at k = 3.0, and 100% at every spacing from 3.1 up.

#### How the test works

The function `percentSurvived` in `planets.cpp` produces each point on this graph. It takes one spacing, tests 50 starting angles, counts the systems that survive, and turns the count into a percent.

```cpp
for (int i = 0; i < NUMBER_OF_ANGLES; i++) {
    angle = i * 360.0 / NUMBER_OF_ANGLES;
    runTwoPlanets(k, PLANET_MASS, angle, 1000, survived);
    if (survived) {
        survivedCount++;
    }
}

return static_cast<double>(survivedCount) / NUMBER_OF_ANGLES * 100;
```

1. **Choose the angle.** A full circle is 360 degrees, so 50 angles are 7.2 degrees apart.
2. **Run the system.** `runTwoPlanets` simulates up to 1,000 orbits and sets `survived` to true or false.
3. **Count it.** The count goes up by one only when the system survives.
4. **Turn it into a percent.** At k = 3.0, 31 of 50 systems survived, which is 62%. The count is changed to a decimal first, because dividing two whole numbers in C++ drops the fraction and would give 0.

## 6. What broke and how I fixed it

### The planet drifted away from the star

**Problem:** In the first test, the planet should have stayed at a distance of 1.000. After 100 orbits it was at 5.376.

**Cause:** The simulation used Euler's method, which moves the planet along its current direction and then updates its speed. An orbit always curves, so each step lands slightly too far out, and the errors add up. Smaller steps only slowed the drift: 10 times more steps still ended at 2.357.

**Fix:** I switched to the leapfrog method, which is widely used for gravity simulations [3]. It updates half of the speed, moves the planet, recalculates gravity, and then updates the other half. The errors no longer build up, and the planet stayed at 1.000.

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

## 7. What it means

The results agree with theory. No system above 3.46 failed. The systems that survived below it do not break the rule, because the rule only says when planets are safe. It does not say that closer planets must fail.

The same pattern appears in research on Kepler-36, a real star with two planets on very close orbits [4]. That team also counted a close encounter as two planets coming within one Hill radius. In their simulations, no system that met the stability rule had a close encounter, while 616 of 858 systems that did not meet it had one.

They also used stability to learn about the planets. If the planets were too heavy, the system could not last, so their masses had to be below a certain limit. My project is a much simpler version of the same idea, in code that students can run and change.

## 8. Limits and next steps

* The 50 angles test uses one planet mass. The next step is to repeat it with lighter planets, and then with a real system such as Kepler-36.
* Both planets have the same mass and move on a flat plane.
* The simulation stops when the planets come close, so it does not show whether they collide or one is ejected.
* Most runs last 1,000 orbits, while real systems last for billions of years.

## 9. Run it yourself

1. Open this folder in VS Code and install the Python extension if asked.
2. The first time only, select **Terminal > Run Task > Install requirements**. This includes a C++ compiler.
3. Press **F5** and choose 2 for the main experiment or 7 for the 50 angles test.

`planets.cpp` runs the physics. `run.py` builds it and draws the graphs, and was my first Python project. `notes.md` contains my observations and predictions. Graphs and data are saved in `results`.

## References

1. Gladman, B. (1993). Dynamics of Systems of Two Close Planets. *Icarus*, 106, 247. [Link](https://ui.adsabs.harvard.edu/abs/1993Icar..106..247G/abstract)
2. Petit, A. C., Pichierri, G., Davies, M. B., and Johansen, A. (2020). The path to instability in compact multi-planetary systems. [arXiv:2006.14903](https://arxiv.org/abs/2006.14903)
3. Dehnen, W., and Read, J. I. (2011). N-body simulations of gravitational dynamics. [arXiv:1105.1082](https://arxiv.org/abs/1105.1082)
4. Carter, J. A., et al. (2012). Kepler-36: A Pair of Planets with Neighboring Orbits and Dissimilar Densities. *Science*, 337, 556. [arXiv:1206.4718](https://arxiv.org/abs/1206.4718)

## License

[MIT License](LICENSE)
