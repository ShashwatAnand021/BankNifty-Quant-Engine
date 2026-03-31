#ifndef BACKTESTER_H
#define BACKTESTER_H

#include "data_loader.h"
#include <vector>

class Backtester {
public:
    void evaluatePerformance(const std::vector<Candle>& data, 
                             const std::vector<int>& positions, 
                             const std::vector<double>& zScores);
};

#endif