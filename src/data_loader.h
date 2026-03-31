#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <string>
#include <vector>

using namespace std;

struct Candle {
    string instrument;
    string dateStr;
    string timeStr;
    
    int year, month, day;
    int hour, minute, second;
    int minutesFromMidnight; 
    
    double open;
    double high;
    double low;
    double close;
};

class DataLoader {
public:
    DataLoader(const string& filepath);
    
    bool loadAndAlignData();
    void mitigateOutliers(int windowSize = 30);
    
    const vector<Candle>& getData() const;
    vector<double> getClosePrices() const;

private:
    string filepath;
    vector<Candle> data;

    void parseDate(const string& dateStr, int& y, int& m, int& d);
    void parseTime(const string& timeStr, int& h, int& min, int& s, int& totalMins);
};

#endif