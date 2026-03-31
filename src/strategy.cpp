#include "strategy.h"
#include <cmath>
#include <algorithm>
#include <vector>

using namespace std;

vector<int> Strategy::generateSignals(const vector<Candle>& data, 
                                       const vector<double>& spread, 
                                       int windowSize, 
                                       double entryThreshold,
                                       vector<double>& outZScores) {
    int n = data.size();
    vector<int> positions(n, 0);
    outZScores.assign(n, 0.0);

    if (n < windowSize) return positions;

    double sum = 0.0;
    double sqSum = 0.0;
    int currentPos = 0;

    for (int i = 0; i < n; ++i) {
        sum += spread[i];
        sqSum += spread[i] * spread[i];

        if (i >= windowSize) {
            sum -= spread[i - windowSize];
            sqSum -= spread[i - windowSize] * spread[i - windowSize];

            double mean = sum / windowSize;
            double variance = (sqSum / windowSize) - (mean * mean);
            double stdDev = sqrt(max(0.0, variance));

            double z = (stdDev > 1e-6) ? (spread[i] - mean) / stdDev : 0.0;
            outZScores[i] = z;

            if (currentPos == 0) {
                if (z > entryThreshold) currentPos = -1;      
                else if (z < -entryThreshold) currentPos = 1; 
            } else {
                if (currentPos == 1 && z >= 0.5) currentPos = 0;  
                if (currentPos == -1 && z <= -0.5) currentPos = 0;  
            }
        }
        positions[i] = currentPos;
    }
    return positions;
}