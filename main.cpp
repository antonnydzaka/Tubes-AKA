#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <chrono>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <random>
#include <filesystem>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#include "models.h"
#include "algoritma/iteratif.h"
#include "algoritma/rekursif.h"

#pragma comment(lib, "ws2_32.lib")

using namespace std;
using namespace std::chrono;
namespace fs = std::filesystem;

bool cariDirektoriProgram(fs::path& direktori) {
    wchar_t path[MAX_PATH] = {};
    const DWORD panjangPath = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (panjangPath == 0 || panjangPath >= MAX_PATH) return false;
    direktori = fs::path(wstring(path, panjangPath)).parent_path();
    return true;
}

struct DatasetEntry {
    string id;
    string name;
    vector<StockData> rows;
};

vector<StockData> bacaFileCSV(const string& pathFile) {
    vector<StockData> dataset;
    ifstream file(pathFile);
    if (!file.is_open()) return dataset;

    string baris;
    getline(file, baris); // Lewati header CSV (Date,Open,High,Low,Close,...)

    while (getline(file, baris)) {
        stringstream ss(baris);
        string date, openStr, highStr, lowStr, closeStr;
        getline(ss, date, ',');
        getline(ss, openStr, ',');
        getline(ss, highStr, ',');
        getline(ss, lowStr, ',');
        getline(ss, closeStr, ',');

        try {
            StockData row;
            row.date = date;
            row.high = stod(highStr);
            row.low = stod(lowStr);
            row.close = stod(closeStr);
            if (row.high > 0.0 && row.low > 0.0) {
                dataset.push_back(row);
            }
        } catch (...) {
            continue;
        }
    }
    return dataset;
}

vector<StockData> buatDataSimulasi(int jumlahHari, double hargaAwal = 150.0) {
    vector<StockData> dataset;
    dataset.reserve(jumlahHari);
    mt19937 gen(42);
    uniform_real_distribution<> perubahan(-3.5, 3.8);
    uniform_real_distribution<> selisihHarian(0.5, 2.5);

    double harga = hargaAwal;
    for (int i = 0; i < jumlahHari; ++i) {
        harga = max(10.0, harga + perubahan(gen));
        StockData row;
        row.date = "Hari-" + to_string(i + 1);
        row.high = harga + selisihHarian(gen);
        row.low = max(1.0, harga - selisihHarian(gen));
        row.close = harga;
        dataset.push_back(row);
    }
    return dataset;
}

map<string, DatasetEntry> muatSemuaDatasetSaham(const fs::path& direktoriProgram) {
    map<string, DatasetEntry> semuaDataset;

    // Pindai folder dataset di samping program dan folder program untuk file CSV saham
    const vector<fs::path> folderTarget = {
        direktoriProgram / "dataset",
        direktoriProgram
    };
    for (const fs::path& dir : folderTarget) {
        if (!fs::exists(dir) || !fs::is_directory(dir)) continue;
        for (const auto& entry : fs::directory_iterator(dir)) {
            if (!entry.is_regular_file()) continue;
            if (entry.path().extension() == ".csv") {
                string filename = entry.path().filename().string();
                if (filename == "symbols_valid_meta.csv") continue;

                vector<StockData> rows = bacaFileCSV(entry.path().string());
                if (!rows.empty()) {
                    string ticker = entry.path().stem().string();
                    semuaDataset[ticker] = {
                        ticker,
                        "Saham " + ticker + " (" + filename + ")",
                        rows
                    };
                }
            }
        }
    }
    return semuaDataset;
}

string escapeJson(const string& value) {
    string escaped;
    for (unsigned char karakter : value) {
        switch (karakter) {
        case '"': escaped += "\\\""; break;
        case '\\': escaped += "\\\\"; break;
        case '\n': escaped += "\\n"; break;
        case '\r': escaped += "\\r"; break;
        case '\t': escaped += "\\t"; break;
        default: escaped += static_cast<char>(karakter);
        }
    }
    return escaped;
}

string ambilParameterQuery(const string& query, const string& key, const string& defaultVal) {
    const string searchKey = key + "=";
    size_t pos = 0;
    while ((pos = query.find(searchKey, pos)) != string::npos) {
        if (pos == 0 || query[pos - 1] == '&') {
            pos += searchKey.length();
            const size_t endPos = query.find('&', pos);
            return endPos == string::npos ? query.substr(pos) : query.substr(pos, endPos - pos);
        }
        pos += searchKey.length();
    }
    return defaultVal;
}

bool parsePositiveInt(const string& text, int& value) {
    if (text.empty()) return false;
    long long parsed = 0;
    for (char karakter : text) {
        if (!isdigit(static_cast<unsigned char>(karakter))) return false;
        parsed = parsed * 10 + (karakter - '0');
        if (parsed > 2147483647) return false;
    }
    if (parsed < 1) return false;
    value = static_cast<int>(parsed);
    return true;
}

string bacaFileHTML(const fs::path& path) {
    ifstream file(path);
    if (!file.is_open()) return "<h1>Error: File index.html tidak ditemukan!</h1>";
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main() {
    fs::path direktoriProgram;
    if (!cariDirektoriProgram(direktoriProgram)) {
        cerr << "Gagal menentukan lokasi program.exe.\n";
        return 1;
    }

    map<string, DatasetEntry> semuaDataset = muatSemuaDatasetSaham(direktoriProgram);

    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "Gagal inisialisasi Winsock.\n";
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);

    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        cerr << "Port 8080 sedang digunakan.\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    listen(serverSocket, 10);

    cout << "=================================================================\n";
    cout << "  SERVER BENCHMARK FIBONACCI RETRACEMENT SAHAM BERJALAN!\n";
    cout << "  Jumlah dataset saham dimuat: " << semuaDataset.size() << "\n";
    cout << "  Buka di browser: http://localhost:8080\n";
    cout << "  Tekan Ctrl+C di terminal ini untuk menghentikan server.\n";
    cout << "=================================================================\n";

    system("start http://localhost:8080");

    while (true) {
        SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket == INVALID_SOCKET) continue;

        char buffer[4096] = {0};
        const int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesReceived <= 0) {
            closesocket(clientSocket);
            continue;
        }

        const string request(buffer, bytesReceived);
        const size_t firstLineEnd = request.find("\r\n");
        const string requestLine = firstLineEnd != string::npos ? request.substr(0, firstLineEnd) : request;

        string responseBody;
        string contentType = "text/html; charset=UTF-8";
        const size_t qPos = requestLine.find('?');
        const size_t spPos = requestLine.find(' ', qPos);
        const string query = qPos != string::npos && spPos != string::npos
                           ? requestLine.substr(qPos + 1, spPos - qPos - 1) : "";

        if (requestLine.find("GET /api/datasets ") == 0) {
            contentType = "application/json; charset=UTF-8";
            ostringstream json;
            json << '[';
            bool first = true;
            for (const auto& pair : semuaDataset) {
                if (!first) json << ',';
                first = false;
                json << "{\"id\":\"" << escapeJson(pair.second.id)
                     << "\",\"name\":\"" << escapeJson(pair.second.name)
                     << "\",\"rows\":" << pair.second.rows.size() << "}";
            }
            json << ']';
            responseBody = json.str();
        } else if (requestLine.find("GET /api/calculate?") == 0 ||
                   requestLine.find("GET /api/calculate ") == 0) {
            contentType = "application/json; charset=UTF-8";
            const string datasetId = ambilParameterQuery(query, "dataset", "simulasi");
            const string algo = ambilParameterQuery(query, "algo", "keduanya");
            int n = 0;

            auto it = semuaDataset.find(datasetId);
            if (it == semuaDataset.end()) {
                responseBody = "{\"error\":\"Dataset saham tidak ditemukan.\"}";
            } else if (!parsePositiveInt(ambilParameterQuery(query, "n", "100"), n)) {
                responseBody = "{\"error\":\"Ukuran input n harus bilangan bulat positif.\"}";
            } else if (algo != "iteratif" && algo != "rekursif" && algo != "keduanya") {
                responseBody = "{\"error\":\"Pilihan algoritma tidak valid.\"}";
            } else {
                const vector<StockData>& dataSaham = it->second.rows;
                n = min(n, static_cast<int>(dataSaham.size()));

                const bool jalankanIteratif = algo == "iteratif" || algo == "keduanya";
                const bool jalankanRekursif = algo == "rekursif" || algo == "keduanya";
                double iteratifUs = -1.0;
                double rekursifUs = -1.0;
                FibResult hasilFib{};

                if (jalankanIteratif) {
                    double total = 0.0;
                    for (int i = 0; i < 10; ++i) {
                        const auto mulai = high_resolution_clock::now();
                        hasilFib = hitungFibRetracementIteratif(dataSaham, n);
                        const auto selesai = high_resolution_clock::now();
                        total += duration<double, micro>(selesai - mulai).count();
                    }
                    iteratifUs = total / 10.0;
                }

                if (jalankanRekursif) {
                    double total = 0.0;
                    for (int i = 0; i < 10; ++i) {
                        const auto mulai = high_resolution_clock::now();
                        hasilFib = hitungFibRetracementRekursif(dataSaham, n);
                        const auto selesai = high_resolution_clock::now();
                        total += duration<double, micro>(selesai - mulai).count();
                    }
                    rekursifUs = total / 10.0;
                }

                ostringstream json;
                json << fixed << setprecision(4)
                     << "{\"n\":" << n
                     << ",\"stockName\":\"" << escapeJson(it->second.name) << "\""
                     << ",\"startDate\":\"" << escapeJson(dataSaham[0].date) << "\""
                     << ",\"endDate\":\"" << escapeJson(dataSaham[n - 1].date) << "\""
                     << ",\"iteratifUs\":" << (jalankanIteratif ? to_string(iteratifUs) : "null")
                     << ",\"rekursifUs\":" << (jalankanRekursif ? to_string(rekursifUs) : "null")
                     << ",\"fib\":{"
                     << "\"level_0\":" << hasilFib.level_0 << ","
                     << "\"level_236\":" << hasilFib.level_236 << ","
                     << "\"level_382\":" << hasilFib.level_382 << ","
                     << "\"level_500\":" << hasilFib.level_500 << ","
                     << "\"level_618\":" << hasilFib.level_618 << ","
                     << "\"level_786\":" << hasilFib.level_786 << ","
                     << "\"level_100\":" << hasilFib.level_100
                     << "}}";
                responseBody = json.str();
            }
        } else {
            responseBody = bacaFileHTML(direktoriProgram / "index.html");
        }

        ostringstream httpResponse;
        httpResponse << "HTTP/1.1 200 OK\r\n"
                     << "Content-Type: " << contentType << "\r\n"
                     << "Content-Length: " << responseBody.size() << "\r\n"
                     << "Connection: close\r\n\r\n"
                     << responseBody;

        const string response = httpResponse.str();
        size_t sent = 0;
        while (sent < response.size()) {
            const int bytesSent = send(clientSocket, response.c_str() + sent,
                                       static_cast<int>(response.size() - sent), 0);
            if (bytesSent <= 0) break;
            sent += static_cast<size_t>(bytesSent);
        }
        closesocket(clientSocket);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}