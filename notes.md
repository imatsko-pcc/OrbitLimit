# Notes

**1. Where did systems change from failing to surviving?**

At about k = 3. Every system from 2.0 to 2.9 failed, and every system from 3.0 to 5.0 survived 1,000 orbits. In steps of 0.01, the last system to fail was k = 2.92.

**2. Did any systems survive below 3.46?**

Yes, all five from 3.0 to 3.4. The theory guarantees safety above 3.46. It does not say that systems below it must fail, only that they can.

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
