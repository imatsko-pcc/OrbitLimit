# Notes

**1. Where did your systems switch from breaking to surviving?**

Around k = 3. Everything from 2.0 to 2.9 broke, and everything from 3.0 to 5.0 made it
to 1,000 orbits. With smaller steps (0.01) the last one to break was k = 2.92.

**2. Did any survive below 3.46? The rule promises safety above the line. What does it say about systems below it?**

Yes, all five from 3.0 to 3.4 survived. The rule only promises that systems above 3.46
are safe. It doesn't say that systems below it have to break, just that they could.

**3. Did moving the planets farther apart always make the system last longer?**

No. k = 2.6 lasted about 163 orbits, but k = 2.7 only lasted about 10. When I zoomed in,
k = 2.84 survived and k = 2.85 broke. The general trend is that farther is safer, but
it's messy near the edge.

**4. What surprised you or went wrong, and how did you figure it out?**

Two things. With Euler's method, one planet by itself drifted from distance 1 to 5.4,
which is an error from the method and not real physics. Leapfrog kept it at 1.000.
Also, k = 2.9 broke with 200 steps per orbit but survived with 400. Running the same
system with six different step sizes (100 to 3,200 per orbit) showed that single systems
near the edge can flip, but the last one to break was always k = 2.91 or 2.92.

**5. What does your simulation leave out that a real system has?**

Real systems can have more planets, tilted orbits, and orbits that aren't circles. Mine
is flat with only two planets. It also stops at 1,000 orbits, but real systems last for
billions of years. And it stops when the planets get close, instead of showing if they
crash or one gets thrown out.

**6. What would you want to ask an astronomer about this?**

If a system survives 1,000 orbits, how do you know it won't break after a million?

## What I'm testing next

I only tried two starting angles, so luck could be a big part of my results. Next I'm running
50 starting angles for each k and counting what percent survive.

**My guess before seeing the results:** at k = 3.0, about 10% will survive.
