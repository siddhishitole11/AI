#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>
#include <cmath>
#include <iomanip>
#include <string>
#include <cctype>
using namespace std;

const int MAX_THRESHOLDS = 5;
const int PARTICLES = 30;
const int ITERATIONS = 100;

const double w = 0.5;
const double c1 = 2.0;
const double c2 = 2.0;
const double r1 = 0.5;
const double r2 = 0.5;

struct Image
{
    int width, height;
    vector<int> pixels;
};

struct Particle
{
    vector<double> position;
    vector<double> velocity;
    vector<double> bestPosition;
    double bestFitness;
};

// Reads PGM header values, including comments.
bool readToken(ifstream &file, string &token)
{
    token.clear();
    char ch;

    while (file.get(ch))
    {
        if (isspace((unsigned char)ch))
            continue;

        if (ch == '#')
        {
            string line;
            getline(file, line);
            continue;
        }

        token += ch;
        break;
    }

    if (token.empty())
        return false;

    while (file.get(ch))
    {
        if (isspace((unsigned char)ch))
        {
            if (ch == '\r' && file.peek() == '\n')
                file.get();

            break;
        }

        token += ch;
    }

    return true;
}

// Reads a grayscale PGM image (P2 or P5).
bool readImage(string filename, Image &img)
{
    ifstream file(filename, ios::binary);

    if (!file)
        return false;

    string token;

    if (!readToken(file, token))
        return false;

    string format = token;

    if (format != "P2" && format != "P5")
    {
        cout << "Only P2 and P5 PGM images are supported.\n";
        return false;
    }

    if (!readToken(file, token))
        return false;
    img.width = stoi(token);

    if (!readToken(file, token))
        return false;
    img.height = stoi(token);

    if (!readToken(file, token))
        return false;
    int maxValue = stoi(token);

    if (img.width <= 0 || img.height <= 0 ||
        maxValue <= 0 || maxValue > 255)
    {
        cout << "Invalid image dimensions or intensity range.\n";
        return false;
    }

    int totalPixels = img.width * img.height;
    img.pixels.resize(totalPixels);

    if (format == "P2")
    {
        for (int i = 0; i < totalPixels; i++)
        {
            if (!readToken(file, token))
                return false;

            int value = stoi(token);

            if (value < 0 || value > maxValue)
                return false;

            img.pixels[i] = (value * 255 + maxValue / 2) / maxValue;
        }
    }
    else
    {
        for (int i = 0; i < totalPixels; i++)
        {
            unsigned char value;

            if (!file.read(reinterpret_cast<char *>(&value), 1))
                return false;

            if (value > maxValue)
                return false;

            img.pixels[i] =
                (value * 255 + maxValue / 2) / maxValue;
        }
    }

    return true;
}

// Writes a grayscale image in PGM format.
bool saveImage(string filename, int width, int height,
               const vector<int> &pixels)
{
    ofstream file(filename, ios::binary);

    if (!file)
        return false;

    file << "P5\n";
    file << width << " " << height << "\n";
    file << "255\n";

    for (int value : pixels)
    {
        unsigned char pixel = (unsigned char)value;
        file.write(reinterpret_cast<char *>(&pixel), 1);
    }

    return true;
}

// Finds all valid threshold positions from the image histogram.
// Each position separates two non-empty intensity classes.
vector<int> findValidThresholds(const vector<int> &histogram)
{
    vector<int> values;
    int total = 0;

    for (int i = 0; i < 256; i++)
        total += histogram[i];

    int cumulative = 0;

    for (int i = 0; i < 255; i++)
    {
        cumulative += histogram[i];

        if (histogram[i] > 0 && cumulative < total)
            values.push_back(i);
    }

    return values;
}

// Keeps particle thresholds sorted, unique and within valid limits.
void repairPosition(vector<double> &position, int available)
{
    sort(position.begin(), position.end());

    int k = position.size();

    for (int i = 0; i < k; i++)
    {
        int minimum = (i == 0) ? 0 :
                      (int)position[i - 1] + 1;

        int maximum = available - (k - i);

        int value = (int)round(position[i]);

        value = max(value, minimum);
        value = min(value, maximum);

        position[i] = value;
    }
}

// Converts particle positions into actual intensity thresholds.
vector<int> getThresholds(const vector<double> &position,
                          const vector<int> &validValues)
{
    vector<int> thresholds;

    for (double value : position)
    {
        int index = (int)round(value);
        index = max(0, min(index, (int)validValues.size() - 1));

        thresholds.push_back(validValues[index]);
    }

    return thresholds;
}

// Calculates multi-level Otsu between-class variance.
double calculateFitness(const vector<int> &thresholds,
                        const vector<int> &histogram,
                        int totalPixels)
{
    long long totalSum = 0;

    for (int i = 0; i < 256; i++)
        totalSum += (long long)i * histogram[i];

    double globalMean = (double)totalSum / totalPixels;

    double variance = 0.0;
    int start = 0;

    for (int i = 0; i <= (int)thresholds.size(); i++)
    {
        int end;

        if (i == (int)thresholds.size())
            end = 255;
        else
            end = thresholds[i];

        int count = 0;
        long long sum = 0;

        for (int j = start; j <= end; j++)
        {
            count += histogram[j];
            sum += (long long)j * histogram[j];
        }

        if (count > 0)
        {
            double probability = (double)count / totalPixels;
            double mean = (double)sum / count;

            variance += probability *
                        (mean - globalMean) *
                        (mean - globalMean);
        }

        start = end + 1;
    }

    return variance;
}

// Calculates the mean intensity of every segmented region.
vector<int> calculateClassMeans(const vector<int> &thresholds,
                               const vector<int> &histogram)
{
    vector<int> means;
    int start = 0;

    for (int i = 0; i <= (int)thresholds.size(); i++)
    {
        int end;

        if (i == (int)thresholds.size())
            end = 255;
        else
            end = thresholds[i];

        int count = 0;
        long long sum = 0;

        for (int j = start; j <= end; j++)
        {
            count += histogram[j];
            sum += (long long)j * histogram[j];
        }

        int mean = (count > 0) ?
                   (int)round((double)sum / count) : 0;

        means.push_back(mean);
        start = end + 1;
    }

    return means;
}

// Creates the segmented image using the class mean intensities.
vector<int> segmentImage(const Image &img,
                         const vector<int> &thresholds,
                         const vector<int> &classMeans)
{
    vector<int> segmented(img.pixels.size());

    for (int i = 0; i < (int)img.pixels.size(); i++)
    {
        int pixel = img.pixels[i];
        int region = 0;

        while (region < (int)thresholds.size() &&
               pixel > thresholds[region])
        {
            region++;
        }

        segmented[i] = classMeans[region];
    }

    return segmented;
}

// Initializes the particles.
void initializeParticles(vector<Particle> &particles,
                         int k, int available,
                         mt19937 &rng,
                         const vector<int> &histogram,
                         int totalPixels,
                         vector<double> &globalBest,
                         double &globalBestFitness)
{
    uniform_real_distribution<double> velocityDist(-5.0, 5.0);

    for (int i = 0; i < PARTICLES; i++)
    {
        Particle p;

        vector<int> indices(available);

        for (int j = 0; j < available; j++)
            indices[j] = j;

        shuffle(indices.begin(), indices.end(), rng);
        sort(indices.begin(), indices.begin() + k);

        for (int j = 0; j < k; j++)
        {
            p.position.push_back(indices[j]);
            p.velocity.push_back(velocityDist(rng));
        }

        p.bestPosition = p.position;

        vector<int> thresholds =
            getThresholds(p.position, findValidThresholds(histogram));

        p.bestFitness =
            calculateFitness(thresholds, histogram, totalPixels);

        particles.push_back(p);

        if (p.bestFitness > globalBestFitness)
        {
            globalBestFitness = p.bestFitness;
            globalBest = p.position;
        }
    }
}

// Performs PSO velocity and position updates.
void updateParticles(vector<Particle> &particles,
                     vector<double> &globalBest,
                     double &globalBestFitness,
                     const vector<int> &validValues,
                     const vector<int> &histogram,
                     int totalPixels,
                     mt19937 &rng)
{
    int available = validValues.size();

    double maxVelocity = max(1.0, available / 2.0);

    for (Particle &p : particles)
    {
        for (int j = 0; j < (int)p.position.size(); j++)
        {
            double personal = c1 * r1 *
                (p.bestPosition[j] - p.position[j]);

            double global = c2 * r2 *
                (globalBest[j] - p.position[j]);

            p.velocity[j] = w * p.velocity[j] +
                             personal + global;

            p.velocity[j] = max(-maxVelocity,
                                min(maxVelocity, p.velocity[j]));

            p.position[j] += p.velocity[j];
        }

        repairPosition(p.position, available);

        vector<int> thresholds =
            getThresholds(p.position, validValues);

        double fitness =
            calculateFitness(thresholds, histogram, totalPixels);

        if (fitness > p.bestFitness)
        {
            p.bestFitness = fitness;
            p.bestPosition = p.position;
        }

        if (fitness > globalBestFitness)
        {
            globalBestFitness = fitness;
            globalBest = p.position;
        }
    }
}

int main()
{
    cout << "===== IMAGE SEGMENTATION USING PSO =====\n\n";

    string filename;

    cout << "Enter grayscale PGM image filename: ";
    cin >> filename;

    Image img;

    if (!readImage(filename, img))
    {
        cout << "\nUnable to read image. Check the filename and format.\n";
        return 0;
    }

    cout << "\nImage loaded successfully.\n";
    cout << "Image width  : " << img.width << "\n";
    cout << "Image height : " << img.height << "\n";

    int k;

    cout << "\nEnter number of thresholds (1-5): ";
    cin >> k;

    if (k < 1 || k > MAX_THRESHOLDS)
    {
        cout << "Invalid number of thresholds.\n";
        return 0;
    }

    vector<int> histogram(256, 0);

    for (int pixel : img.pixels)
        histogram[pixel]++;

    vector<int> validValues = findValidThresholds(histogram);

    if (k > (int)validValues.size())
    {
        cout << "\nNot enough different intensity levels in the image.\n";
        cout << "Maximum possible thresholds: "
             << validValues.size() << "\n";
        return 0;
    }

    int totalPixels = img.pixels.size();

    mt19937 rng(42);

    vector<Particle> particles;
    vector<double> globalBest;
    double globalBestFitness = -1.0;

    initializeParticles(particles, k, validValues.size(),
                        rng, histogram, totalPixels,
                        globalBest, globalBestFitness);

    cout << "\nPSO Parameters:\n";
    cout << "Particles      : " << PARTICLES << "\n";
    cout << "Iterations     : " << ITERATIONS << "\n";
    cout << "Inertia (w)    : " << w << "\n";
    cout << "Cognitive (c1) : " << c1 << "\n";
    cout << "Social (c2)    : " << c2 << "\n";
    cout << "r1             : " << r1 << "\n";
    cout << "r2             : " << r2 << "\n";

    for (int iteration = 0; iteration < ITERATIONS; iteration++)
    {
        updateParticles(particles, globalBest,
                        globalBestFitness, validValues,
                        histogram, totalPixels, rng);

        if ((iteration + 1) % 10 == 0)
        {
            cout << "Iteration " << iteration + 1
                 << " | Best Otsu variance: "
                 << fixed << setprecision(2)
                 << globalBestFitness << "\n";
        }
    }

    vector<int> optimalThresholds =
        getThresholds(globalBest, validValues);

    vector<int> classMeans =
        calculateClassMeans(optimalThresholds, histogram);

    vector<int> segmented =
        segmentImage(img, optimalThresholds, classMeans);

    cout << "\n========== OPTIMAL SEGMENTATION ==========\n";

    cout << "Optimal thresholds: ";

    for (int i = 0; i < (int)optimalThresholds.size(); i++)
    {
        cout << optimalThresholds[i];

        if (i != (int)optimalThresholds.size() - 1)
            cout << ", ";
    }

    cout << "\nNumber of regions: " << k + 1 << "\n";

    cout << "Otsu between-class variance: "
         << fixed << setprecision(2)
         << globalBestFitness << "\n";

    cout << "\nRegion mean intensities:\n";

    for (int i = 0; i < (int)classMeans.size(); i++)
    {
        cout << "Region " << i + 1
             << ": " << classMeans[i] << "\n";
    }

    if (!saveImage("segmented.pgm",
                   img.width, img.height, segmented))
    {
        cout << "\nError saving segmented image.\n";
        return 0;
    }

    // Creates a side-by-side comparison of original and segmented images.
    vector<int> comparison;
    comparison.reserve(img.pixels.size() * 2);

    for (int y = 0; y < img.height; y++)
    {
        for (int x = 0; x < img.width; x++)
            comparison.push_back(img.pixels[y * img.width + x]);

        for (int x = 0; x < img.width; x++)
            comparison.push_back(segmented[y * img.width + x]);
    }

    if (!saveImage("comparison.pgm",
                   img.width * 2, img.height, comparison))
    {
        cout << "\nError saving comparison image.\n";
        return 0;
    }

    cout << "\nSegmentation completed successfully.\n";
    cout << "Segmented image saved as: segmented.pgm\n";
    cout << "Comparison image saved as: comparison.pgm\n";

    cout << "\nIn comparison.pgm:\n";
    cout << "Left side  : Original image\n";
    cout << "Right side : Segmented image\n";

    return 0;
}