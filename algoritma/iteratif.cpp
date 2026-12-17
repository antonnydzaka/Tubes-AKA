#include "iteratif.h"
#include "pencarian.h"

int cariSimbolIteratif(const std::vector<StockSymbol>& data, const std::string& query, int n) {
    for (int i = 0; i < n; ++i) {
        if (cocokKueriSaham(data[i], query)) return i;
    }
    return -1;
}
