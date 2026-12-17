#include "rekursif.h"
#include "pencarian.h"

static int cariSimbolRekursifDari(const std::vector<StockSymbol>& data, const std::string& query, int idx, int n) {
    if (idx >= n) return -1;
    if (cocokKueriSaham(data[idx], query)) return idx;
    return cariSimbolRekursifDari(data, query, idx + 1, n);
}

int cariSimbolRekursif(const std::vector<StockSymbol>& data, const std::string& query, int n) {
    return cariSimbolRekursifDari(data, query, 0, n);
}
