#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <vector>

using namespace std;

class Analysis {
public:
    static double calculateHurstExponent(const vector<double>& prices, int maxLag = 20);
    static double calculateHalfLife(const vector<double>& prices);

private:
    static void linearRegression(const vector<double>& x, const vector<double>& y, double& slope, double& intercept);
};

#endif