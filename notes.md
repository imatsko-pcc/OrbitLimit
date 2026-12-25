# Notes

**1. Where did systems change from failing to surviving?**

At about k = 3. Every system from 2.0 to 2.9 failed, and every system from 3.0 to 5.0 survived 1,000 orbits. In steps of 0.01, the last system to fail was k = 2.92.

**2. Did any systems survive below 3.46?**

Yes, all five from 3.0 to 3.4. The value 3.46 is for very light planets. For planets as heavy as these, the theory limit is about 3.01, so most of those five were already on the safe side. In the 50 angles test, some systems also survived below 3.01. The theory says when planets are safe. It does not say that closer planets must fail.

**3. Did a wider spacing always last longer?**

No. The system at k = 2.6 lasted about 163 orbits, but k = 2.7 lasted about 10. In smaller steps, k = 2.84 survived and k = 2.85 failed. Wider is safer overall, but results near the limit are irregular.

**4. What was unexpected?**

Euler's method moved a single planet from a distance of 1 to 5.4, which was an error in the method and not real physics. Leapfrog kept it at 1.000. The system at k = 2.9 also changed from failing to surviving when the step size changed. Tests at six step sizes showed that single systems near the limit can change, but the last one to fail was always k = 2.91 or 2.92.

**5. What does the simulation leave out?**

Real systems can have more planets, tilted orbits, and orbits that are not circles. This one is flat with two planets. It stops at 1,000 orbits, while real systems last for billions of years. It also stops when the planets come close, so it does not show whether they collide or one is ejected.

**6. What would I ask an astronomer?**

If a system survives 1,000 orbits, how do you know it will not fail after a million?

## The 50 angles test

I had only tested two starting angles, so chance could have affected my results. This test used 50 starting angles for each k and measured the percent that survived.

**My prediction before seeing the results:** at k = 3.0, about 10% will survive.

**Result:** 62% survived at k = 3.0. My prediction was too low. At k = 2.9 only 12% survived, and from k = 3.1 up every system survived. The change from mostly failing to always surviving happens over a small range, between about 2.9 and 3.1.

In steps of 0.01, survival climbed from 12% at k = 2.90 to 100% at k = 3.06. The last failure was at k = 3.05.

## The Graph

**The bottom axis is spacing (k)** because it is the one thing I controlled. I used mutual Hill radii instead of plain distance because heavier planets need more room. For example, k = 3 places planet 2 at a distance of 1.30 for my main planets but 1.13 for the lighter ones. Using k makes the two tests comparable.

**The range is 2.0 to 5.0** because it covers both sides of the theory limit. Steps of 0.1 give 31 systems.

**The side axis is orbits survived** because it is what I measured. Orbits are easier to compare than seconds or years, since the length of a year depends on the system.

**The side axis uses a log scale**, where each line is 10 times the one below it. Results ranged from 2 orbits to 1,000. On a normal scale, most of the failed systems would be squeezed together at the bottom.

**The 50 angles graph uses percent survived on its side axis.** Each spacing has 50 results instead of one, and a percent shows them all in a single point.

**Blue circles** survived the full test. They sit at 1,000 because the test ends there. **Orange squares** failed. **The dashed line** marks the theory limit, which is 3.01 for the main planets and 3.24 for the lighter ones.

## How the 50 angles test works

The function `percentSurvived` in `planets.cpp` produces each point on the 50 angles graphs. It takes one spacing, tests 50 starting angles, counts the systems that survive, and turns the count into a percent.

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
