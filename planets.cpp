/**
* @file planets.cpp
* @author imatsko
* @brief Orbit Limit: how close can two planets orbit before their gravity makes the system unstable?
* @version 0.2
* @date 2026-12-24
* @copyright Copyright (c) 2026
*
*A star has two planets going around it. The program starts the planets close together,
*runs the gravity, and writes down how many orbits they lasted. Then it moves them a
*little farther apart and does it again.
*
*UNITS: G = 1, star mass = 1, and planet 1 starts at distance 1.
*One orbit of planet 1 takes 2 x pi units of time.
*
*ARRAYS: every array has 3 spots, one for each object:
*[0] = star, [1] = planet 1, [2] = planet 2
*/

#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

const double PI = 3.14159265358979323846;
const double G = 1.0; // gravity constant
const double STAR_MASS = 1.0;
const double PLANET_MASS = 0.001; // about Jupiter compared to the Sun

const int NUMBER_OF_OBJECTS = 3; // star + 2 planets
const int STAR = 0;
const int PLANET1 = 1;
const int PLANET2 = 2;

const int STEPS_PER_ORBIT = 200;
const int NUMBER_OF_ANGLES = 50; // starting angles tested for each k in choices 7 and 8
const double TIME_STEP = 2 * PI / STEPS_PER_ORBIT; // how much time passes each step

// functions that set up the planets
double calculateQ(double planetMass); // small number used in both formulas below
double calculatePlanet2Distance(double k, double planetMass);
double calculateHillRadius(double planet2Distance, double planetMass);
void placePlanet(int planet, double distance, double angle, double x[], double y[], double vx[], double vy[]);

// functions for the physics
double getDistance(int object1, int object2, const double x[], const double y[]);
void calculateGravity(const double mass[], const double x[], const double y[], double ax[], double ay[]);
void updatePositions(double x[], double y[], const double vx[], const double vy[], double time);
void updateSpeeds(double vx[], double vy[], const double ax[], const double ay[], double time);
void eulerStep(const double mass[], double x[], double y[], double vx[], double vy[], double ax[], double ay[]);
void leapfrogStep(const double mass[], double x[], double y[], double vx[], double vy[], double ax[], double ay[]);

// functions that run the simulation
double runOnePlanet(bool useLeapfrog); // returns the distance from the star after 100 orbits
double runTwoPlanets(double k, double planetMass, double angle, int maxOrbits, bool& survived); // returns how many orbits it lasted
void runExperiment(double firstK, double lastK, double stepK, double planetMass, double angle, int maxOrbits, std::string fileName);
double percentSurvived(double k); // returns the percent of starting angles that survived
void runAngleExperiment(double firstK, double lastK, double stepK, std::string fileName);

// functions for the output
void showMenu();
void showMethodTest();

int main() {
    using namespace std;

    // declaring variables
    int choice;

    // 1 decimal place for the table
    cout.setf(ios::fixed);
    cout.setf(ios::showpoint);
    cout.precision(1);

    // user input
    showMenu();
    cin >> choice;
    while (cin && (choice < 1 || choice > 8)) { // keeps asking until the choice is between 1 and 8
        cout << "Invalid choice. Enter a number from 1 to 8: ";
        cin >> choice;
    }

    // each choice runs a different experiment
    // order: first k, last k, step, planet mass, angle, max orbits, file name
    if (choice == 1) {
        showMethodTest();
    } else if (choice == 2) {
        runExperiment(2.0, 5.0, 0.1, PLANET_MASS, 180, 1000, "results/spacing.csv");
    } else if (choice == 3) {
        runExperiment(2.5, 3.6, 0.01, PLANET_MASS, 180, 1000, "results/zoom.csv"); // smaller steps
    } else if (choice == 4) {
        runExperiment(2.0, 5.0, 0.1, PLANET_MASS / 10, 180, 1000, "results/lighter.csv"); // smaller mass
    } else if (choice == 5) {
        runExperiment(2.0, 5.0, 0.1, PLANET_MASS, 90, 1000, "results/angle.csv"); // different angle
    } else if (choice == 6) {
        runExperiment(3.0, 3.7, 0.1, PLANET_MASS, 180, 10000, "results/longer.csv"); // more orbits
    } else if (choice == 7) {
        runAngleExperiment(2.0, 5.0, 0.1, "results/fiftyangles.csv"); // 50 angles for each k
    } else if (choice == 8) {
        runAngleExperiment(2.9, 3.2, 0.01, "results/fiftyangleszoom.csv"); // same test, smaller steps
    }

    return 0;
}

// prints the choices
void showMenu() {
    using namespace std;
    cout << "ORBIT LIMIT" << endl;
    cout << "1. Test: one planet, Euler vs leapfrog" << endl;
    cout << "2. Main experiment (k = 2.0 to 5.0)" << endl;
    cout << "3. Zoom in near the switch (steps of 0.01)" << endl;
    cout << "4. Planets 10 times lighter" << endl;
    cout << "5. Planet 2 starts at a different angle" << endl;
    cout << "6. Survivors near the edge for 10,000 orbits" << endl;
    cout << "7. 50 starting angles for each spacing (takes about 15 seconds)" << endl;
    cout << "8. 50 starting angles, zoomed in near the limit (takes about 20 seconds)" << endl;
    cout << "Enter your choice (1-8): ";
}

// ---------------------------------------------------------------
// SETTING UP THE PLANETS
// ---------------------------------------------------------------

// q = cube root of (2m / 3)
double calculateQ(double planetMass) {
    return cbrt(2 * planetMass / 3); // cbrt is cube root
}

// a2 = (1 + kq/2) / (1 - kq/2)
double calculatePlanet2Distance(double k, double planetMass) {
    double q = calculateQ(planetMass);
    return (1 + k * q / 2) / (1 - k * q / 2);
}

// RH = q x (1 + a2) / 2
double calculateHillRadius(double planet2Distance, double planetMass) {
    double q = calculateQ(planetMass);
    return q * (1 + planet2Distance) / 2;
}

/**
* @brief Puts a planet at a distance and angle from the star, moving sideways so it orbits in a circle.
* @pre planet is PLANET1 or PLANET2, and angle is in degrees.
* @post The planet's spot in x, y, vx, and vy is filled in.
*/
void placePlanet(int planet, double distance, double angle, double x[], double y[], double vx[], double vy[]) {
    // declaring variables
    double radians, speed;

    radians = angle * PI / 180; // sin and cos need radians
    speed = sqrt(G * STAR_MASS / distance); // speed for a circle orbit

    // position
    x[planet] = distance * cos(radians);
    y[planet] = distance * sin(radians);

    // speed (sideways to the star)
    vx[planet] = -speed * sin(radians);
    vy[planet] = speed * cos(radians);
}

// ---------------------------------------------------------------
// PHYSICS
// ---------------------------------------------------------------

// distance formula between two objects
double getDistance(int object1, int object2, const double x[], const double y[]) {
    double dx = x[object2] - x[object1];
    double dy = y[object2] - y[object1];
    return sqrt(dx * dx + dy * dy);
}

/**
* @brief Calculates how much gravity pulls on every object. Same formula as calculateGravityAt in my game.
* @pre mass, x, and y are filled in for all 3 objects.
* @post ax and ay have the new acceleration for each object. Nothing moves yet.
*/
void calculateGravity(const double mass[], const double x[], const double y[], double ax[], double ay[]) {
    // declaring variables
    double dx, dy, distance, pull;

    for (int i = 0; i < NUMBER_OF_OBJECTS; i++) { // i = the object being pulled
        ax[i] = 0; // starts over every step
        ay[i] = 0;

        for (int j = 0; j < NUMBER_OF_OBJECTS; j++) { // j = the object pulling on it
            if (i != j) { // an object can't pull on itself
                dx = x[j] - x[i];
                dy = y[j] - y[i];
                distance = sqrt(dx * dx + dy * dy);

                pull = G * mass[j] / (distance * distance); // acceleration = M / r^2

                // splits the pull into x and y, pointing toward object j
                ax[i] = ax[i] + (dx / distance) * pull;
                ay[i] = ay[i] + (dy / distance) * pull;
            }
        }
    }
}

// moves every object using its speed
void updatePositions(double x[], double y[], const double vx[], const double vy[], double time) {
    for (int i = 0; i < NUMBER_OF_OBJECTS; i++) {
        x[i] = x[i] + vx[i] * time;
        y[i] = y[i] + vy[i] * time;
    }
}

// changes every object's speed using its acceleration
void updateSpeeds(double vx[], double vy[], const double ax[], const double ay[], double time) {
    for (int i = 0; i < NUMBER_OF_OBJECTS; i++) {
        vx[i] = vx[i] + ax[i] * time;
        vy[i] = vy[i] + ay[i] * time;
    }
}

// Euler: the obvious way, but the planet drifts away because of the method's error
void eulerStep(const double mass[], double x[], double y[], double vx[], double vy[], double ax[], double ay[]) {
    calculateGravity(mass, x, y, ax, ay);       // gravity at the old position
    updatePositions(x, y, vx, vy, TIME_STEP);   // move with the old speed
    updateSpeeds(vx, vy, ax, ay, TIME_STEP);    // then change the speed
}

// leapfrog: half speed update, full move, new gravity, other half speed update
// calculateGravity has to be called once before the first step
void leapfrogStep(const double mass[], double x[], double y[], double vx[], double vy[], double ax[], double ay[]) {
    updateSpeeds(vx, vy, ax, ay, TIME_STEP / 2);
    updatePositions(x, y, vx, vy, TIME_STEP);
    calculateGravity(mass, x, y, ax, ay);
    updateSpeeds(vx, vy, ax, ay, TIME_STEP / 2);
}

// ---------------------------------------------------------------
// RUNNING THE SIMULATION
// ---------------------------------------------------------------

/**
* @brief Runs one planet for 100 orbits.
* @pre useLeapfrog is true for leapfrog and false for Euler.
* @post Returns the planet's distance from the star at the end. It should still be 1.000.
*/
double runOnePlanet(bool useLeapfrog) {
    // declaring variables, the star starts at (0, 0) not moving
    double mass[NUMBER_OF_OBJECTS] = {STAR_MASS, 0, 0}; // planets have 0 mass so they don't pull on anything
    double x[NUMBER_OF_OBJECTS] = {0, 0, 0}, y[NUMBER_OF_OBJECTS] = {0, 0, 0};
    double vx[NUMBER_OF_OBJECTS] = {0, 0, 0}, vy[NUMBER_OF_OBJECTS] = {0, 0, 0};
    double ax[NUMBER_OF_OBJECTS] = {0, 0, 0}, ay[NUMBER_OF_OBJECTS] = {0, 0, 0};

    placePlanet(PLANET1, 1.0, 0, x, y, vx, vy);
    placePlanet(PLANET2, 2.0, 180, x, y, vx, vy); // not used here, but it needs a spot
    calculateGravity(mass, x, y, ax, ay);

    for (int step = 1; step <= 100 * STEPS_PER_ORBIT; step++) {
        if (useLeapfrog) {
            leapfrogStep(mass, x, y, vx, vy, ax, ay);
        } else {
            eulerStep(mass, x, y, vx, vy, ax, ay);
        }
    }

    return getDistance(STAR, PLANET1, x, y);
}

/**
* @brief Runs two planets until they get too close or reach maxOrbits.
* @pre k is the spacing, planetMass is the mass of each planet, and angle is where planet 2 starts in degrees.
* @post Returns how many orbits it lasted. survived is true if it made it to maxOrbits.
*/
double runTwoPlanets(double k, double planetMass, double angle, int maxOrbits, bool& survived) {
    // declaring variables, the star starts at (0, 0) not moving
    double mass[NUMBER_OF_OBJECTS] = {STAR_MASS, planetMass, planetMass};
    double x[NUMBER_OF_OBJECTS] = {0, 0, 0}, y[NUMBER_OF_OBJECTS] = {0, 0, 0};
    double vx[NUMBER_OF_OBJECTS] = {0, 0, 0}, vy[NUMBER_OF_OBJECTS] = {0, 0, 0};
    double ax[NUMBER_OF_OBJECTS] = {0, 0, 0}, ay[NUMBER_OF_OBJECTS] = {0, 0, 0};
    double planet2Distance, hillRadius;
    int step = 0;

    // putting both planets in their starting spots
    planet2Distance = calculatePlanet2Distance(k, planetMass);
    hillRadius = calculateHillRadius(planet2Distance, planetMass);
    placePlanet(PLANET1, 1.0, 0, x, y, vx, vy);
    placePlanet(PLANET2, planet2Distance, angle, x, y, vx, vy);
    calculateGravity(mass, x, y, ax, ay);

    // keeps going until the planets get too close or it reaches the max orbits
    survived = true;
    while (survived && step < maxOrbits * STEPS_PER_ORBIT) {
        leapfrogStep(mass, x, y, vx, vy, ax, ay);
        step++;

        if (getDistance(PLANET1, PLANET2, x, y) < hillRadius) {
            survived = false; // too close, the system broke
        }
    }

    return static_cast<double>(step) / STEPS_PER_ORBIT; // turns steps into orbits
}

/**
* @brief Runs a system for every k, prints the table, and saves it to a file for the graph.
* @pre firstK is less than lastK, and the results folder exists.
* @post The file has one line for each k: spacing, distance of planet 2, Hill radius, orbits, survived (1 or 0).
*/
void runExperiment(double firstK, double lastK, double stepK, double planetMass, double angle, int maxOrbits, std::string fileName) {
    using namespace std;

    // declaring variables
    ofstream outFile;
    double k, orbits, planet2Distance, hillRadius;
    double largestBroke = 0, smallestSurvived = 0;
    bool survived;
    int brokeCount = 0, survivedCount = 0;
    int numberOfSystems = static_cast<int>((lastK - firstK) / stepK + 0.5) + 1; // + 0.5 rounds it properly

    // opening the file
    outFile.open(fileName.c_str());
    if (outFile.fail()) {
        cout << "Could not open " << fileName << ". Make sure there is a results folder." << endl;
        return;
    }
    outFile.setf(ios::fixed);
    outFile.precision(4);
    outFile << "k,a2,RH,orbits,survived" << endl;

    // runs one system at a time
    cout << "\nk\tOrbits\tResult" << endl;
    for (int i = 0; i < numberOfSystems; i++) {
        k = firstK + i * stepK;
        planet2Distance = calculatePlanet2Distance(k, planetMass);
        hillRadius = calculateHillRadius(planet2Distance, planetMass);
        orbits = runTwoPlanets(k, planetMass, angle, maxOrbits, survived);

        // output to the screen
        cout.precision(2);
        cout << k << "\t";
        cout.precision(1);
        cout << orbits << "\t";
        if (survived) {
            cout << "survived" << endl;
            if (survivedCount == 0) {
                smallestSurvived = k; // the first one that survived
            }
            survivedCount++;
        } else {
            cout << "broke" << endl;
            largestBroke = k; // k only goes up, so the last one is the largest
            brokeCount++;
        }

        // output to the file
        outFile << k << "," << planet2Distance << "," << hillRadius << "," << orbits << "," << survived << endl;
    }
    outFile.close();

    // summary
    cout.precision(2);
    cout << "\nBroke: " << brokeCount << endl;
    cout << "Survived: " << survivedCount << endl;
    if (brokeCount > 0) {
        cout << "Largest k that broke: " << largestBroke << endl;
    }
    if (survivedCount > 0) {
        cout << "Smallest k that survived: " << smallestSurvived << endl;
    }
    cout << "Saved to " << fileName << endl;
}

/**
* @brief Runs one spacing with 50 different starting angles, spread evenly around the full circle.
* @pre k is the spacing.
* @post Returns the percent of the 50 systems that survived 1,000 orbits.
*/
double percentSurvived(double k) {
    // declaring variables
    double angle;
    bool survived;
    int survivedCount = 0;

    for (int i = 0; i < NUMBER_OF_ANGLES; i++) {
        angle = i * 360.0 / NUMBER_OF_ANGLES; // 0, 7.2, 14.4, and so on
        runTwoPlanets(k, PLANET_MASS, angle, 1000, survived);
        if (survived) {
            survivedCount++;
        }
    }

    return static_cast<double>(survivedCount) / NUMBER_OF_ANGLES * 100; // turns the count into a percent
}

/**
* @brief Finds the percent that survived for every k, prints the table, and saves it to a file for the graph.
* @pre firstK is less than lastK, and the results folder exists.
* @post The file has one line for each k: spacing, percent survived.
*/
void runAngleExperiment(double firstK, double lastK, double stepK, std::string fileName) {
    using namespace std;

    // declaring variables
    ofstream outFile;
    double k, percent;
    int numberOfSpacings = static_cast<int>((lastK - firstK) / stepK + 0.5) + 1; // + 0.5 rounds it properly

    // opening the file
    outFile.open(fileName.c_str());
    if (outFile.fail()) {
        cout << "Could not open " << fileName << ". Make sure there is a results folder." << endl;
        return;
    }
    outFile.setf(ios::fixed);
    outFile.precision(4);
    outFile << "k,percent" << endl;

    // tests one spacing at a time
    cout.unsetf(ios::showpoint); // prints 62% instead of 62.%
    cout << "\nk\tSurvived" << endl;
    for (int i = 0; i < numberOfSpacings; i++) {
        k = firstK + i * stepK;
        percent = percentSurvived(k);

        cout.precision(2);
        cout << k << "\t";
        cout.precision(0);
        cout << percent << "%" << endl;
        outFile << k << "," << percent << endl;
    }
    outFile.close();
    cout << "Saved to " << fileName << endl;
}

// compares both methods with one planet, only leapfrog should stay at 1.000
void showMethodTest() {
    using namespace std;
    cout.precision(3);
    cout << "\nDistance from the star after 100 orbits (should be 1.000)" << endl;
    cout << "Euler: " << runOnePlanet(false) << endl;
    cout << "Leapfrog: " << runOnePlanet(true) << endl;
}
