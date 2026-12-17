#ifndef PENCARIAN_H
#define PENCARIAN_H

#include <algorithm>
#include <cctype>
#include <string>
#include "../models.h"

inline std::string normalisasiTeks(const std::string& teks) {
    std::string hasil = teks;
    std::transform(hasil.begin(), hasil.end(), hasil.begin(), [](unsigned char karakter) {
        return static_cast<char>(std::tolower(karakter));
    });
    return hasil;
}

inline bool cocokKueriSaham(const StockSymbol& saham, const std::string& kueri) {
    return normalisasiTeks(saham.symbol) == kueri ||
           normalisasiTeks(saham.name).find(kueri) != std::string::npos;
}

#endif
