#include "rekursif.h"

long long fibRekursif(int k) {
    if (k <= 1) return k;
    return fibRekursif(k - 1) + fibRekursif(k - 2);
}

static void cariMinMaxRekursif(const std::vector<StockData>& data, int idx, int n, double& maxHigh, double& minLow) {
    if (idx >= n) return;
    if (data[idx].high > maxHigh) maxHigh = data[idx].high;
    if (data[idx].low < minLow) minLow = data[idx].low;
    cariMinMaxRekursif(data, idx + 1, n, maxHigh, minLow);
}

FibResult hitungFibRetracementRekursif(const std::vector<StockData>& data, int n) {
    double maxHigh = data[0].high;
    double minLow = data[0].low;

    // Pencarian Swing High dan Swing Low secara rekursif: O(n)
    cariMinMaxRekursif(data, 1, n, maxHigh, minLow);

    // Menghitung rasio dari deret Fibonacci secara rekursif
    double f18 = static_cast<double>(fibRekursif(18));
    double f19 = static_cast<double>(fibRekursif(19));
    double f20 = static_cast<double>(fibRekursif(20));
    double goldenRatio = f19 / f20;
    double minorRatio = f18 / f20;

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