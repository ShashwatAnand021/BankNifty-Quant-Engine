#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <vector>
#include "data_loader.h"
#include "analysis.h"
#include "strategy.h" 
#include "backtester.h"

using namespace std;

int main() {
    cout << "======================================\n";
    cout << "   BankNifty High-Freq Quant Engine   \n";
    cout << "======================================\n\n";

    string dataPath = "./data/banknifty.csv";
    DataLoader loader(dataPath);

    if (!loader.loadAndAlignData()) return 1;
    loader.mitigateOutliers(30);

    const vector<Candle>& data = loader.getData();
    vector<double> closePrices = loader.getClosePrices();
    int n = data.size();

    vector<double> spread(n, 0.0); 
    int smaWindow = 375; 
    double runningSum = 0.0;
    
    for (int i = 0; i < n; ++i) {
        runningSum += closePrices[i];
        if (i >= smaWindow) {
            runningSum -= closePrices[i - smaWindow];
            spread[i] = closePrices[i] - (runningSum / smaWindow);
        }
    }

    vector<double> validSpread(spread.begin() + smaWindow, spread.end());
    double hurst = Analysis::calculateHurstExponent(validSpread);
    double halfLife = Analysis::calculateHalfLife(validSpread);

    cout << "Hurst Exponent: " << fixed << setprecision(4) << hurst << "\n";
    cout << "Half-Life:      " << (int)halfLife << " mins\n\n";

    int zWindow = max(5, (int)round(halfLife)); 
    vector<double> zScores;
    
    vector<int> positions = Strategy::generateSignals(data, spread, zWindow, 2.0, zScores);

    Backtester bt;
    bt.evaluatePerformance(data, positions, zScores);

    return 0;
}