// placeholder
#include "analysis.h"
#include <cmath>
#include <iostream>

using namespace std;

void Analysis::linearRegression(const vector<double>& x, const vector<double>& y, double& slope, double& intercept) {
    int n = x.size();
    if (n != (int)y.size() || n == 0) {
        slope = 0.0;
        intercept = 0.0;
        return;
    }

    double sumX = 0, sumY = 0, sumXY = 0, sumX2 = 0;

    for (int i = 0; i < n; ++i) {
        sumX += x[i];
        sumY += y[i];
        sumXY += x[i] * y[i];
        sumX2 += x[i] * x[i];
    }

    double meanX = sumX / n;
    double meanY = sumY / n;

    double denominator = sumX2 - n * meanX * meanX;
    if (denominator == 0.0) {
        slope = 0.0;
    } else {
        slope = (sumXY - n * meanX * meanY) / denominator;
    }
    
    intercept = meanY - slope * meanX;
}

double Analysis::calculateHurstExponent(const vector<double>& prices, int maxLag) {
    int n = prices.size();
    if (n < maxLag) return 0.5; 

    vector<double> logLags;
    vector<double> logVars;

    for (int lag = 2; lag <= maxLag; ++lag) {
        vector<double> diffs;
        diffs.reserve(n - lag);
        
        double sum = 0.0;
        for (int i = lag; i < n; ++i) {
            double diff = prices[i] - prices[i - lag];
            diffs.push_back(diff);
            sum += diff;
        }

        int m = diffs.size();
        double mean = sum / m;
        double variance = 0.0;
        
        for (int i = 0; i < m; ++i) {
            variance += (diffs[i] - mean) * (diffs[i] - mean);
        }
        variance /= m;

        if (variance > 0) {
            logLags.push_back(log(lag));
            logVars.push_back(log(variance));
        }
    }

    double slope, intercept;
    linearRegression(logLags, logVars, slope, intercept);

    return slope / 2.0;
}

double Analysis::calculateHalfLife(const vector<double>& prices) {
    int n = prices.size();
    if (n < 2) return 0.0;

    vector<double> yPrev;
    vector<double> dy;

    yPrev.reserve(n - 1);
    dy.reserve(n - 1);

    for (int i = 1; i < n; ++i) {
        yPrev.push_back(prices[i - 1]);
        dy.push_back(prices[i] - prices[i - 1]);
    }

    double lambda, intercept;
    linearRegression(yPrev, dy, lambda, intercept);

    if (lambda >= 0.0) {
        return -1.0; 
    }

    return -log(2.0) / lambda;
}