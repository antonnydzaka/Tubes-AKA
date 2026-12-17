#ifndef MODELS_H
#define MODELS_H

#include <string>

struct StockData {
    std::string date;
    double high;
    double low;
    double close;
};

struct FibResult {
    double swingHigh;
    double swingLow;
    double level_0;     // 0.0%
    double level_236;   // 23.6%
    double level_382;   // 38.2%
    double level_500;   // 50.0%
    double level_618;   // 61.8%
    double level_786;   // 78.6%
    double level_100;   // 100.0%
};

#endif