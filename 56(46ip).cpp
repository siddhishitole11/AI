#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <random>
#include <iomanip>
#include <cctype>
#include <limits>
using namespace std;

const int LEVELS = 256;

struct Image {
    int width, height;
    vector<unsigned char> pixels;
};

struct Result {
    double fitness;
    vector<int> counts;
    vector<double> means;
};

// Read a token from a PGM file, ignoring comments.
bool readToken(ifstream &file, string &token) {
    token.clear();
    char ch;

    while (file.get(ch)) {
        if (isspace((unsigned char)ch))
            continue;

        if (ch == '#') {
            string line;
            getline(file, line);
            continue;
        }

        token += ch;
        break;
    }

    while (file.get(ch)) {
        if (isspace((unsigned char)ch)) {
            if (ch == '\r' && file.peek() == '\n')
                file.get();
            break;
        }

        if (ch == '#') {
            string line;
            getline(file, line);
            break;
        }

        token += ch;
    }

    return !token.empty();
}

// Read P2 or P5 grayscale image.
bool readPGM(const string &filename, Image &img) {
    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "Cannot open image file.\n";
        return false;
    }

    string token;

    if (!readToken(file, token) ||
        (token != "P2" && token != "P5")) {
        cout << "Only P2 and P5 PGM images are supported.\n";
        return false;
    }

    bool binary = (token == "P5");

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
        maxValue <= 0 || maxValue > 255 ||
        (long long)img.width * img.height > 100000000) {
        cout << "Invalid PGM image details.\n";
        return false;
    }

    int total = img.width * img.height;
    img.pixels.resize(total);

    if (binary) {
        for (int i = 0; i < total; i++) {
            char value;

            if (!file.get(value)) {
                cout << "Image data is incomplete.\n";
                return false;
            }

            int pixel = (unsigned char)value;
            img.pixels[i] =
                (unsigned char)((pixel * 255 + maxValue / 2) / maxValue);
        }
    }
    else {
        for (int i = 0; i < total; i++) {
            if (!readToken(file, token)) {
                cout << "Image data is incomplete.\n";
                return false;
            }

            int pixel = stoi(token);

            if (pixel < 0 || pixel > maxValue) {
                cout << "Invalid pixel value.\n";
                return false;
            }

            img.pixels[i] =
                (unsigned char)((pixel * 255 + maxValue / 2) / maxValue);
        }
    }

    return true;
}

// Save an image in binary PGM format.
bool savePGM(const string &filename, int width, int height,
             const vector<unsigned char> &pixels) {

    ofstream file(filename, ios::binary);

    if (!file)
        return false;

    file << "P5\n" << width << " " << height << "\n255\n";

    file.write(reinterpret_cast<const char *>(pixels.data()),
               pixels.size());

    return file.good();
}

// Calculate histogram and cumulative histogram.
void calculateHistogram(const Image &img,
                        vector<int> &hist,
                        vector<int> &prefix) {

    hist.assign(LEVELS, 0);
    prefix.assign(LEVELS, 0);

    for (unsigned char pixel : img.pixels)
        hist[pixel]++;

    prefix[0] = hist[0];

    for (int i = 1; i < LEVELS; i++)
        prefix[i] = prefix[i - 1] + hist[i];
}

// Evaluate a threshold combination using multi-level Otsu.
Result evaluate(const vector<int> &thresholds,
                const vector<int> &hist,
                const vector<int> &prefix,
                int totalPixels,
                double totalVariance) {

    Result result;
    result.fitness = 0;

    int start = 0;
    double globalMean = 0;

    for (int i = 0; i < LEVELS; i++)
        globalMean += i * hist[i];

    globalMean /= totalPixels;

    int numberOfClasses = thresholds.size() + 1;

    for (int c = 0; c < numberOfClasses; c++) {

        int end;

        if (c < (int)thresholds.size())
            end = thresholds[c];
        else
            end = 255;

        int count = prefix[end];

        if (start > 0)
            count -= prefix[start - 1];

        // Every region must contain at least one pixel.
        if (count == 0)
            return result;

        double sum = 0;

        for (int i = start; i <= end; i++)
            sum += i * hist[i];

        double mean = sum / count;

        result.counts.push_back(count);
        result.means.push_back(mean);

        double difference = mean - globalMean;

        result.fitness +=
            (count / (double)totalPixels) *
            difference * difference;

        start = end + 1;
    }

    // Normalize Otsu fitness between 0 and 1.
    result.fitness /= totalVariance;

    return result;
}

// An ant constructs a combination of thresholds.
bool constructSolution(const vector<int> &hist,
                       const vector<int> &prefix,
                       const vector<int> &suffixLevels,
                       const vector<double> &pheromone,
                       int k,
                       mt19937 &rng,
                       vector<int> &thresholds) {

    thresholds.clear();

    int lastThreshold = -1;

    for (int stage = 0; stage < k; stage++) {

        vector<int> candidates;
        vector<double> weights;

        double totalWeight = 0;

        for (int t = lastThreshold + 1; t < 255; t++) {

            // A threshold must end at an occupied intensity level.
            if (hist[t] == 0)
                continue;

            int previousCount = 0;

            if (lastThreshold >= 0)
                previousCount = prefix[lastThreshold];

            int currentClassCount = prefix[t] - previousCount;

            if (currentClassCount == 0)
                continue;

            // Leave enough intensity levels for the remaining regions.
            int remainingClasses = k - stage;

            if (suffixLevels[t + 1] < remainingClasses)
                continue;

            double p = prefix[t] / (double)prefix[255];

            // Heuristic favours reasonably balanced intensity splits.
            double heuristic = 1.0 + 4.0 * p * (1.0 - p);

            double weight =
                pheromone[t] * pheromone[t] *
                heuristic * heuristic;

            candidates.push_back(t);
            weights.push_back(weight);

            totalWeight += weight;
        }

        if (candidates.empty() || totalWeight <= 0)
            return false;

        uniform_real_distribution<double> randomValue(0.0, totalWeight);

        double pick = randomValue(rng);

        int selected = (int)candidates.size() - 1;

        for (int i = 0; i < (int)candidates.size(); i++) {

            pick -= weights[i];

            if (pick <= 0) {
                selected = i;
                break;
            }
        }

        int threshold = candidates[selected];

        thresholds.push_back(threshold);
        lastThreshold = threshold;
    }

    return true;
}

int main() {

    cout << "===== IMAGE SEGMENTATION USING ACO =====\n\n";

    string filename;

    cout << "Enter grayscale PGM image filename: ";
    getline(cin, filename);

    Image img;

    if (!readPGM(filename, img))
        return 0;

    cout << "\nImage loaded successfully.\n";
    cout << "Image width  : " << img.width << "\n";
    cout << "Image height : " << img.height << "\n";

    int k;

    cout << "\nEnter number of thresholds: ";
    cin >> k;

    if (!cin || k < 1 || k > 10) {
        cout << "Enter thresholds between 1 and 10.\n";
        return 0;
    }

    vector<int> hist, prefix;

    calculateHistogram(img, hist, prefix);

    // Count the number of distinct intensity levels.
    vector<int> suffixLevels(LEVELS + 1, 0);

    for (int i = 255; i >= 0; i--) {
        suffixLevels[i] = suffixLevels[i + 1];

        if (hist[i] > 0)
            suffixLevels[i]++;
    }

    if (suffixLevels[0] < k + 1) {
        cout << "Not enough distinct intensity levels for "
             << k + 1 << " regions.\n";
        return 0;
    }

    int totalPixels = img.pixels.size();

    double mean = 0;

    for (int i = 0; i < LEVELS; i++)
        mean += i * hist[i];

    mean /= totalPixels;

    double totalVariance = 0;

    for (int i = 0; i < LEVELS; i++) {
        double difference = i - mean;

        totalVariance +=
            hist[i] * difference * difference;
    }

    totalVariance /= totalPixels;

    if (totalVariance < 0.000001) {
        cout << "Image has almost constant intensity. "
             << "Segmentation is not possible.\n";
        return 0;
    }

    // ACO parameters.
    const int ANTS = 20;
    const int ITERATIONS = 3;

    const double ALPHA = 1.0;
    const double BETA = 2.0;
    const double RHO = 0.5;
    const double Q = 1.0;

    // Initially all intensity values have equal pheromone.
    vector<double> pheromone(LEVELS, 1.0);

    mt19937 rng(42);

    vector<int> bestThresholds;
    double bestFitness = -1;

    // Main ACO iterations.
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {

        vector<vector<int>> solutions;
        vector<double> fitnessValues;

        for (int ant = 0; ant < ANTS; ant++) {

            vector<int> thresholds;

            if (!constructSolution(hist, prefix, suffixLevels,
                                  pheromone, k, rng, thresholds))
                continue;

            Result result = evaluate(thresholds, hist, prefix,
                                     totalPixels, totalVariance);

            if (result.fitness > bestFitness) {
                bestFitness = result.fitness;
                bestThresholds = thresholds;
            }

            solutions.push_back(thresholds);
            fitnessValues.push_back(result.fitness);
        }

        // Pheromone evaporation.
        for (int i = 0; i < LEVELS; i++) {
            pheromone[i] *= (1.0 - RHO);
        }

        // Pheromone deposition based on segmentation quality.
        for (int ant = 0; ant < (int)solutions.size(); ant++) {

            double deposit =
                Q * fitnessValues[ant] / k;

            for (int threshold : solutions[ant])
                pheromone[threshold] += deposit;
        }

        // Give extra importance to the best solution.
        if (!bestThresholds.empty()) {

            double deposit = Q * bestFitness / k;

            for (int threshold : bestThresholds)
                pheromone[threshold] += deposit;
        }

        // Avoid unlimited pheromone growth.
        for (int i = 0; i < LEVELS; i++) {
            pheromone[i] =
                max(0.01, min(5.0, pheromone[i]));
        }
    }

    if (bestThresholds.empty()) {
        cout << "ACO could not find a valid threshold combination.\n";
        return 0;
    }

    // Calculate final segmentation information.
    Result finalResult = evaluate(bestThresholds, hist, prefix,
                                  totalPixels, totalVariance);

    // Assign each region its average intensity.
    vector<unsigned char> segmented(img.pixels.size());

    for (int i = 0; i < totalPixels; i++) {

        int pixel = img.pixels[i];
        int region = 0;

        while (region < k &&
               pixel > bestThresholds[region]) {
            region++;
        }

        segmented[i] =
            (unsigned char)round(finalResult.means[region]);
    }

    // Create side-by-side comparison image.
    int comparisonWidth = img.width * 2;

    vector<unsigned char> comparison(
        (long long)comparisonWidth * img.height
    );

    for (int y = 0; y < img.height; y++) {

        for (int x = 0; x < img.width; x++) {

            int originalIndex = y * img.width + x;

            comparison[y * comparisonWidth + x] =
                img.pixels[originalIndex];

            comparison[y * comparisonWidth + x + img.width] =
                segmented[originalIndex];
        }
    }

    // Save output images.
    if (!savePGM("original.pgm", img.width, img.height, img.pixels) ||
        !savePGM("segmented.pgm", img.width, img.height, segmented) ||
        !savePGM("comparison.pgm", comparisonWidth,
                 img.height, comparison)) {

        cout << "Error saving output images.\n";
        return 0;
    }

    // Display final results.
    cout << fixed << setprecision(2);

    cout << "\n===== ACO SEGMENTATION RESULT =====\n";

    cout << "Optimized thresholds: ";

    for (int t : bestThresholds)
        cout << t << " ";

    cout << "\nNumber of regions: " << k + 1;

    cout << "\nOtsu segmentation quality: "
         << bestFitness * 100 << "%";

    cout << "\n\n===== REGION DETAILS =====\n";

    for (int i = 0; i < k + 1; i++) {

        cout << "Region " << i + 1
             << " : Pixels = " << finalResult.counts[i]
             << ", Mean intensity = "
             << finalResult.means[i] << "\n";
    }

    cout << "\n===== SEGMENTATION COMPARISON =====\n";

    cout << "Original image variance: "
         << totalVariance << "\n";

    cout << "Between-class variance: "
         << bestFitness * totalVariance << "\n";

    cout << "Within-class variance: "
         << (1.0 - bestFitness) * totalVariance << "\n";

    cout << "\nOutput images saved successfully:\n";
    cout << "1. original.pgm\n";
    cout << "2. segmented.pgm\n";
    cout << "3. comparison.pgm\n";

    cout << "\nImage segmentation completed successfully.\n";

    return 0;
}