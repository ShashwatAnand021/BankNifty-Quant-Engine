#ifndef STRATEGY_H
#define STRATEGY_H

#include "data_loader.h"
#include <vector>

class Strategy {
public:
    static std::vector<int> generateSignals(const std::vector<Candle>& data, 
                                            const std::vector<double>& spread, 
                                            int windowSize, 
                                            double entryThreshold,
                                            std::vector<double>& outZScores);
};

#endif