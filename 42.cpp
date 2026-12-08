
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

const int PARTICLES = 4;
const int ITERATIONS = 3;

const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

const double PI = 3.14159265358979323846;

double irradiance;
double panelArea;
double efficiency;
double sunlightHours;
double solarElevation;

double minAngle, maxAngle;
double initialAngle;

struct Particle
{
    double position;
    double velocity;

    double pBest;
    double pBestEnergy;
};

double randomValue(double low, double high)
{
    return low + (double)rand() / RAND_MAX * (high - low);
}

// Calculates estimated solar energy generation
double calculateEnergy(double angle)
{
    // Difference between panel normal and sunlight direction
    double angleDifference = angle - (90.0 - solarElevation);

    double radians = angleDifference * PI / 180.0;

    double factor = cos(radians);

    if (factor < 0)
        factor = 0;

    // Energy = Irradiance * Area * Efficiency * Time
    double energy = irradiance * panelArea *
                    efficiency * sunlightHours * factor;

    return energy / 1000.0; // Convert Wh to kWh
}

// Initializes the particles
void initializeParticles(Particle particles[])
{
    for (int i = 0; i < PARTICLES; i++)
    {
        if (i == 0)
            particles[i].position = initialAngle;
        else
            particles[i].position = randomValue(minAngle, maxAngle);

        particles[i].velocity = randomValue(-5, 5);

        particles[i].pBest = particles[i].position;

        particles[i].pBestEnergy =
            calculateEnergy(particles[i].position);
    }
}

// PSO optimization
void applyPSO()
{
    Particle particles[PARTICLES];

    double gBest = initialAngle;
    double gBestEnergy = calculateEnergy(initialAngle);

    initializeParticles(particles);

    // Find the best initial particle
    for (int i = 0; i < PARTICLES; i++)
    {
        if (particles[i].pBestEnergy > gBestEnergy)
        {
            gBestEnergy = particles[i].pBestEnergy;
            gBest = particles[i].pBest;
        }
    }

    double initialBestEnergy = gBestEnergy;
    double initialBestAngle = gBest;

    cout << "\nInitial Best Energy: "
         << initialBestEnergy << " kWh\n";

    cout << "\nPSO Optimization:\n";

    for (int iter = 1; iter <= ITERATIONS; iter++)
    {
        for (int i = 0; i < PARTICLES; i++)
        {
            double velocity =
                w * particles[i].velocity
                + c1 * r1 *
                (particles[i].pBest - particles[i].position)
                + c2 * r2 *
                (gBest - particles[i].position);

            // Limit velocity
            if (velocity > 10)
                velocity = 10;

            if (velocity < -10)
                velocity = -10;

            particles[i].velocity = velocity;

            // Update particle position
            particles[i].position += velocity;

            // Apply minimum and maximum angle constraints
            if (particles[i].position < minAngle)
            {
                particles[i].position = minAngle;
                particles[i].velocity = 0;
            }

            if (particles[i].position > maxAngle)
            {
                particles[i].position = maxAngle;
                particles[i].velocity = 0;
            }

            double energy =
                calculateEnergy(particles[i].position);

            // Update personal best
            if (energy > particles[i].pBestEnergy)
            {
                particles[i].pBestEnergy = energy;
                particles[i].pBest = particles[i].position;
            }

            // Update global best
            if (particles[i].pBestEnergy > gBestEnergy)
            {
                gBestEnergy = particles[i].pBestEnergy;
                gBest = particles[i].pBest;
            }
        }

        cout << "Iteration " << iter
             << " | Best Energy: "
             << gBestEnergy << " kWh\n";
    }

    // Display comparison
    cout << "\n============================================\n";
    cout << "       SOLAR PANEL TILT OPTIMIZATION\n";
    cout << "============================================\n";

    cout << fixed << setprecision(2);

    cout << "\nInitial Reference Tilt Angle: "
         << initialAngle << " degrees";

    cout << "\nInitial Reference Energy: "
         << calculateEnergy(initialAngle) << " kWh";

    cout << "\n\nBest Initial Swarm Angle: "
         << initialBestAngle << " degrees";

    cout << "\nBest Initial Swarm Energy: "
         << initialBestEnergy << " kWh";

    cout << "\n\nOptimized Tilt Angle: "
         << gBest << " degrees";

    cout << "\nMaximum Estimated Energy: "
         << gBestEnergy << " kWh";

    cout << "\n\nEnergy Improvement over Initial Reference: "
         << gBestEnergy - calculateEnergy(initialAngle)
         << " kWh";

    cout << "\n============================================\n";
}

int main()
{
    srand(42);

    cout << "===== SOLAR PANEL TILT OPTIMIZATION USING PSO =====\n";

    cout << "\nEnter solar irradiance (W/m2): ";
    cin >> irradiance;

    cout << "Enter solar panel area (m2): ";
    cin >> panelArea;

    cout << "Enter panel efficiency (0 to 1): ";
    cin >> efficiency;

    cout << "Enter sunlight duration (hours): ";
    cin >> sunlightHours;

    cout << "Enter solar elevation angle (degrees): ";
    cin >> solarElevation;

    cout << "Enter minimum tilt angle (degrees): ";
    cin >> minAngle;

    cout << "Enter maximum tilt angle (degrees): ";
    cin >> maxAngle;

    cout << "Enter initial panel tilt angle (degrees): ";
    cin >> initialAngle;

    // Input validation
    if (irradiance <= 0 || panelArea <= 0 ||
        efficiency <= 0 || efficiency > 1 ||
        sunlightHours <= 0)
    {
        cout << "\nInvalid sunlight or panel information!\n";
        return 0;
    }

    if (solarElevation < 0 || solarElevation > 90)
    {
        cout << "\nInvalid solar elevation angle!\n";
        return 0;
    }

    if (minAngle < 0 || maxAngle > 90 ||
        minAngle >= maxAngle)
    {
        cout << "\nInvalid tilt angle limits!\n";
        return 0;
    }

    if (initialAngle < minAngle || initialAngle > maxAngle)
    {
        cout << "\nInitial angle must be within the given limits!\n";
        return 0;
    }

    cout << fixed << setprecision(2);

    cout << "\nPSO Parameters:\n";
    cout << "Particles: " << PARTICLES << "\n";
    cout << "Iterations: " << ITERATIONS << "\n";
    cout << "w = " << w << ", c1 = " << c1
         << ", c2 = " << c2 << "\n";
    cout << "r1 = " << r1 << ", r2 = " << r2 << "\n";

    applyPSO();

    return 0;
}