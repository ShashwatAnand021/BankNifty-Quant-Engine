#include "backtester.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <fstream> 

using namespace std;

void Backtester::evaluatePerformance(const vector<Candle>& data, 
                                     const vector<int>& positions, 
                                     const vector<double>& zScores) {
    int n = data.size();
    if (n == 0 || positions.size() != n || zScores.size() != n) return;

    double initialCapital = 100000.0; 
    double currentCapital = initialCapital;
    double peakCapital = initialCapital;
    double maxDrawdown = 0.0;

    int totalTrades = 0;
    int winningTrades = 0;
    double currentTradeProfit = 0.0;

    vector<double> dailyReturns;
    double startOfDayCapital = initialCapital;
    string currentDay = data[0].dateStr;

    for (int i = 1; i < n; ++i) {
        int pos = positions[i-1];       
        int currentPos = positions[i];  
        double absZ = abs(zScores[i-1]);

        double riskFactor = 0.0;
        if (absZ >= 3.0)      riskFactor = 0.50; 
        else if (absZ >= 2.5) riskFactor = 0.25; 
        else if (absZ >= 2.0) riskFactor = 0.10; 

        double positionSize = (currentCapital * riskFactor) / data[i-1].close;

        double minutelyPnL = 0.0;
        if (pos == 1) {
            minutelyPnL = (data[i].close - data[i-1].close) * positionSize;
        } else if (pos == -1) {
            minutelyPnL = (data[i-1].close - data[i].close) * positionSize;
        }

        currentCapital += minutelyPnL;
        currentTradeProfit += minutelyPnL;

        if (pos != currentPos) {
            double tradeValue = data[i].close * positionSize;
            double slippageCost = tradeValue * 0.0001;
            
            currentCapital -= slippageCost;
            currentTradeProfit -= slippageCost;

            if (pos != 0) { 
                totalTrades++;
                if (currentTradeProfit > 0) winningTrades++;
                currentTradeProfit = 0.0; 
            }
        }

        if (currentCapital > peakCapital) peakCapital = currentCapital;
        double currentDrawdown = (peakCapital - currentCapital) / peakCapital;
        if (currentDrawdown > maxDrawdown) maxDrawdown = currentDrawdown;

        if (data[i].dateStr != currentDay || i == n - 1) {
            double dailyReturn = (currentCapital - startOfDayCapital) / startOfDayCapital;
            dailyReturns.push_back(dailyReturn);
            currentDay = data[i].dateStr;
            startOfDayCapital = currentCapital;
        }
    }

    ofstream outFile("results/backtest_result.csv");
    if (outFile.is_open()) {
        outFile << "Date,Time,Close,Position,Equity,Drawdown\n";
        double expCap = initialCapital;
        double runPk = initialCapital;
        for (int i = 0; i < n; ++i) {
            if (i > 0) {
                double z = abs(zScores[i-1]);
                double rF = (z >= 3.0 ? 0.50 : (z >= 2.5 ? 0.25 : (z >= 2.0 ? 0.10 : 0.0)));
                double pSz = (expCap * rF) / data[i-1].close;
                int p = positions[i-1];
                if (p == 1) expCap += (data[i].close - data[i-1].close) * pSz;
                else if (p == -1) expCap += (data[i-1].close - data[i].close) * pSz;
                if (p != positions[i]) expCap -= (data[i].close * pSz * 0.0001);
            }
            if (expCap > runPk) runPk = expCap;
            double d = (runPk - expCap) / runPk;
            if (i % 15 == 0 || (i > 0 && positions[i] != positions[i-1])) {
                outFile << data[i].dateStr << "," << data[i].timeStr << "," 
                        << data[i].close << "," << positions[i] << "," 
                        << expCap << "," << d << "\n";
            }
        }
        outFile.close();
        cout << "[INFO] Results exported to results/backtest_result.csv\n";
    }

    double meanR = 0.0;
    for (double r : dailyReturns) meanR += r;
    meanR /= dailyReturns.size();
    double var = 0.0;
    for (double r : dailyReturns) var += (r - meanR) * (r - meanR);
    var /= dailyReturns.size();
    double vol = sqrt(var);
    double sharpe = (vol > 0) ? (meanR / vol) * sqrt(252) : 0.0;

    cout << fixed << setprecision(2);
    cout << "\n======================================\n";
    cout << " Phase 4: Optimized Performance Report \n";
    cout << "======================================\n";
    cout << "Initial Capital:  Rs " << initialCapital << "\n";
    cout << "Final Capital:    Rs " << currentCapital << "\n";
    cout << "Total Net Profit: Rs " << (currentCapital - initialCapital) << " (" 
         << ((currentCapital - initialCapital)/initialCapital)*100 << "%)\n\n";
    
    cout << "Slippage Model:   1-bps (0.01% Fixed)\n";
    cout << "Max Drawdown:     " << (maxDrawdown * 100) << "%\n";
    cout << "Annualized Sharpe:" << sharpe << "\n\n";

    cout << "Total Trades:     " << totalTrades << "\n";
    if (totalTrades > 0) {
        cout << "Win Rate:         " << ((double)winningTrades / totalTrades) * 100 << "%\n";
    }
    cout << "======================================\n\n";
}