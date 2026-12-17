#include "iteratif.h"

long long fibIteratif(int k) {
    if (k <= 1) return k;
    long long a = 0, b = 1, c = 0;
    for (int i = 2; i <= k; ++i) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

FibResult hitungFibRetracementIteratif(const std::vector<StockData>& data, int n) {
    double maxHigh = data[0].high;
    double minLow = data[0].low;

    // Pencarian Swing High dan Swing Low secara iteratif: O(n)
    for (int i = 1; i < n; ++i) {
        if (data[i].high > maxHigh) maxHigh = data[i].high;
        if (data[i].low < minLow) minLow = data[i].low;
    }

    // Menghitung rasio dari deret Fibonacci secara iteratif
    double f18 = static_cast<double>(fibIteratif(18));
    double f19 = static_cast<double>(fibIteratif(19));
    double f20 = static_cast<double>(fibIteratif(20));
    double goldenRatio = f19 / f20; // ~0.618
    double minorRatio = f18 / f20;  // ~0.382

    double selisih = maxHigh - minLow;
    FibResult res;
    res.swingHigh = maxHigh;
    res.swingLow  = minLow;
    res.level_0   = maxHigh;
    res.level_236 = maxHigh - (0.236 * selisih);
    res.level_382 = maxHigh - (minorRatio * selisih);
    res.level_500 = maxHigh - (0.500 * selisih);
    res.level_618 = maxHigh - (goldenRatio * selisih);
    res.level_786 = maxHigh - (0.786 * selisih);
    res.level_100 = minLow;
    return res;
}