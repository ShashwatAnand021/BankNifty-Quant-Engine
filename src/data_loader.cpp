#include "data_loader.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <deque>
#include <algorithm>

using namespace std;

DataLoader::DataLoader(const string& path) : filepath(path) {}

void DataLoader::parseDate(const string& dateStr, int& y, int& m, int& d) {
    stringstream ss(dateStr);
    string part;
    getline(ss, part, '-'); d = stoi(part);
    getline(ss, part, '-'); m = stoi(part);
    getline(ss, part, '-'); y = stoi(part);
}

void DataLoader::parseTime(const string& timeStr, int& h, int& min, int& s, int& totalMins) {
    stringstream ss(timeStr);
    string part;
    getline(ss, part, ':'); h = stoi(part);
    getline(ss, part, ':'); min = stoi(part);
    getline(ss, part, ':'); s = stoi(part);
    totalMins = (h * 60) + min;
}

bool DataLoader::loadAndAlignData() {
    ifstream file(filepath);
    if (!file.is_open()) {
        cerr << "[ERROR] Could not open " << filepath << "\n";
        return false;
    }

    string line;
    getline(file, line); // Skip header

    int sessionStart = 9 * 60 + 15; 
    int sessionEnd = 15 * 60 + 29;  
    Candle lastCandle;
    bool hasLastCandle = false;

    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token;
        Candle c;

        try {
            getline(ss, c.instrument, ',');
            getline(ss, c.dateStr, ',');
            getline(ss, c.timeStr, ',');
            
            parseDate(c.dateStr, c.year, c.month, c.day);
            parseTime(c.timeStr, c.hour, c.minute, c.second, c.minutesFromMidnight);

            if (c.minutesFromMidnight < sessionStart || c.minutesFromMidnight > sessionEnd) continue;

            getline(ss, token, ','); c.open = stod(token);
            getline(ss, token, ','); c.high = stod(token);
            getline(ss, token, ','); c.low = stod(token);
            getline(ss, token, ','); c.close = stod(token);

            // Forward-fill gaps within the same trading day
            if (hasLastCandle && c.dateStr == lastCandle.dateStr) {
                int expectedMins = lastCandle.minutesFromMidnight + 1;
                while (expectedMins < c.minutesFromMidnight) {
                    Candle filled = lastCandle; 
                    filled.minutesFromMidnight = expectedMins;
                    filled.open = filled.high = filled.low = lastCandle.close;
                    data.push_back(filled);
                    expectedMins++;
                }
            }
            data.push_back(c);
            lastCandle = c;
            hasLastCandle = true;
        } catch (...) { continue; }
    }
    file.close();
    cout << "[INFO] Data Alignment Complete. Rows: " << data.size() << "\n";
    return true;
}

void DataLoader::mitigateOutliers(int windowSize) {
    int n = data.size();
    if (n < windowSize) return;

    deque<double> window;
    double sum = 0.0, sumSq = 0.0;
    int outliersFixed = 0;

    for (int i = 0; i < n; ++i) {
        double price = data[i].close;

        // --- NEW: REGIME RESET LOGIC ---
        // If there's a jump between candles (e.g., overnight), reset the window
        if (i > 0) {
            bool dateChanged = (data[i].dateStr != data[i-1].dateStr);
            bool largeTimeGap = (data[i].minutesFromMidnight - data[i-1].minutesFromMidnight > 15);
            
            if (dateChanged || largeTimeGap) {
                window.clear();
                sum = 0.0;
                sumSq = 0.0;
            }
        }

        if ((int)window.size() == windowSize) {
            double mean = sum / windowSize;
            double variance = (sumSq / windowSize) - (mean * mean);
            double stddev = sqrt(max(variance, 100.0)); // Volatility floor of 10 points

            double zScore = abs(price - mean) / stddev;
            double pctChange = abs(price - data[i-1].close) / data[i-1].close;

            // Only clamp if it's a massive Z-score AND a sudden > 3% jump
            if (zScore > 15.0 && pctChange > 0.03) {
                data[i].open = data[i].high = data[i].low = data[i].close = data[i-1].close;
                price = data[i-1].close;
                outliersFixed++;
            }

            double oldest = window.front();
            window.pop_front();
            sum -= oldest;
            sumSq -= (oldest * oldest);
        }

        window.push_back(price);
        sum += price;
        sumSq += (price * price);
    }
    cout << "[CLEAN] Outliers Fixed: " << outliersFixed << " (Safe Regime-Shift Processing)\n";
}

const vector<Candle>& DataLoader::getData() const { return data; }
vector<double> DataLoader::getClosePrices() const {
    vector<double> closes;
    for (const auto& c : data) closes.push_back(c.close);
    return closes;
}