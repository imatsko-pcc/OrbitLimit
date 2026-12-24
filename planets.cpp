// planets.cpp - a star and up to two planets, pulling on each other.
//
// Units: G = 1, star mass = 1, planet 1 starts at distance 1.
// One orbit of planet 1 therefore takes 2*pi time units.
//
// Two ways to run it:
//   planets one <euler|leapfrog> <orbits>
//   planets two <planet mass> <angle in degrees> <max orbits> <steps per orbit> <k start> <k end> <k step>
// Both print a CSV table. run.py calls this program for you.

#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>

const double G = 1.0;
const double STAR_MASS = 1.0;
const double PI = std::acos(-1.0);

struct Body { double mass, x, y, vx, vy, ax, ay; };
using System = std::array<Body, 3>;              // [0] star, [1] planet 1, [2] planet 2

double separation(const Body& a, const Body& b) { return std::hypot(b.x - a.x, b.y - a.y); }

// Same formula as calculateGravityAt() in the game's js/physics.js:
//     f = G * mass / dist^2,   ax += (dx / dist) * f,   ay += (dy / dist) * f
// Two differences: here EVERY body feels the pull (in the game only the probe does),
// and there is no softening, because we stop before the planets ever touch.
void updateAccelerations(System& s) {
    for (Body& me : s) {
        me.ax = me.ay = 0;
        for (const Body& other : s) {
            if (&me == &other || other.mass == 0) continue;
            double dx = other.x - me.x, dy = other.y - me.y;
            double dist = std::sqrt(dx * dx + dy * dy);
            double f = G * other.mass / (dist * dist);
            me.ax += (dx / dist) * f;
            me.ay += (dy / dist) * f;
        }
    }
}

void move(System& s, double dt)        { for (Body& b : s) { b.x  += b.vx * dt; b.y  += b.vy * dt; } }
void changeSpeed(System& s, double dt) { for (Body& b : s) { b.vx += b.ax * dt; b.vy += b.ay * dt; } }

// Euler: move with the old speed, then change speed with the old position's acceleration.
void eulerStep(System& s, double dt) {
    updateAccelerations(s);
    move(s, dt);
    changeSpeed(s, dt);
}

// Leapfrog: half a speed update, a full move, new acceleration, the other half speed update.
// Accelerations must already be up to date when this is called.
void leapfrogStep(System& s, double dt) {
    changeSpeed(s, dt / 2);
    move(s, dt);
    updateAccelerations(s);
    changeSpeed(s, dt / 2);
}

// A planet at distance a and some angle, moving sideways at the circular-orbit speed sqrt(1/a).
Body makePlanet(double mass, double a, double angle) {
    double v = std::sqrt(G * STAR_MASS / a);
    return { mass, a * std::cos(angle), a * std::sin(angle), -v * std::sin(angle), v * std::cos(angle), 0, 0 };
}

// Part 1: one massless planet. Prints its distance from the star once per orbit.
void onePlanet(bool leapfrog, int orbits) {
    const int stepsPerOrbit = 200;
    const double dt = 2 * PI / stepsPerOrbit;
    System s = {{ { STAR_MASS, 0, 0, 0, 0, 0, 0 }, makePlanet(0, 1, 0), makePlanet(0, 1000, 0) }};
    updateAccelerations(s);
    std::printf("orbit,distance\n0,1\n");
    for (int orbit = 1; orbit <= orbits; orbit++) {
        for (int i = 0; i < stepsPerOrbit; i++) leapfrog ? leapfrogStep(s, dt) : eulerStep(s, dt);
        std::printf("%d,%.6f\n", orbit, separation(s[0], s[1]));
    }
}

// Parts 2 and 3: two planets with spacing k. Prints one row of the table.
void twoPlanets(double k, double m, double angleDeg, double maxOrbits, int stepsPerOrbit) {
    double q  = std::cbrt(2 * m / 3);
    double a2 = (1 + k * q / 2) / (1 - k * q / 2);
    double RH = q * (1 + a2) / 2;                       // mutual Hill radius

    System s = {{ { STAR_MASS, 0, 0, 0, 0, 0, 0 }, makePlanet(m, 1, 0), makePlanet(m, a2, angleDeg * PI / 180) }};
    updateAccelerations(s);

    const double dt = 2 * PI / stepsPerOrbit;
    const long long maxSteps = std::llround(maxOrbits * stepsPerOrbit);
    double closest = separation(s[1], s[2]);            // closest the planets ever got
    double farthest = a2;                               // farthest either planet got from the star
    long long step = 0;
    bool broke = false;
    while (step < maxSteps && !broke) {
        leapfrogStep(s, dt);
        step++;
        double d = separation(s[1], s[2]);
        closest = std::fmin(closest, d);
        farthest = std::fmax(farthest, std::fmax(separation(s[0], s[1]), separation(s[0], s[2])));
        broke = d < RH;
    }
    std::printf("%.4f,%.6f,%.6f,%.3f,%d,%.4f,%.4f\n",
                k, a2, RH, double(step) / stepsPerOrbit, broke ? 0 : 1, closest / RH, farthest);
}

int main(int argc, char** argv) {
    std::string mode = argc > 1 ? argv[1] : "";
    if (mode == "one" && argc == 4) {
        onePlanet(std::string(argv[2]) == "leapfrog", std::atoi(argv[3]));
        return 0;
    }
    if (mode == "two" && argc == 9) {
        double m = std::atof(argv[2]), angle = std::atof(argv[3]), maxOrbits = std::atof(argv[4]);
        int stepsPerOrbit = std::atoi(argv[5]);
        double k0 = std::atof(argv[6]), k1 = std::atof(argv[7]), dk = std::atof(argv[8]);
        int count = int(std::lround((k1 - k0) / dk)) + 1;
        std::printf("k,a2,RH,orbits,survived,closest_in_RH,farthest_from_star\n");
        for (int i = 0; i < count; i++) twoPlanets(k0 + i * dk, m, angle, maxOrbits, stepsPerOrbit);
        return 0;
    }
    std::fprintf(stderr, "Usage: see the comment at the top of planets.cpp\n");
    return 1;
}
