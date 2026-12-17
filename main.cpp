#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <chrono>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <winsock2.h>
#include <ws2tcpip.h>

#include "models.h"
#include "algoritma/iteratif.h"
#include "algoritma/rekursif.h"
#include "algoritma/pencarian.h"

#pragma comment(lib, "ws2_32.lib")

using namespace std;
using namespace std::chrono;

vector<string> parseBarisCsv(const string& baris) {
    vector<string> fields;
    string field;
    bool diDalamKutipan = false;

    for (size_t i = 0; i < baris.size(); ++i) {
        char karakter = baris[i];
        if (karakter == '"') {
            if (diDalamKutipan && i + 1 < baris.size() && baris[i + 1] == '"') {
                field += '"';
                ++i;
            } else {
                diDalamKutipan = !diDalamKutipan;
            }
        } else if (karakter == ',' && !diDalamKutipan) {
            fields.push_back(field);
            field.clear();
        } else {
            field += karakter;
        }
    }

    fields.push_back(field);
    return fields;
}

vector<StockSymbol> bacaMetadataSimbol(const string& namaFile) {
    vector<StockSymbol> simbol;
    ifstream file(namaFile);
    if (!file.is_open()) return simbol;

    string baris;
    getline(file, baris);
    while (getline(file, baris)) {
        vector<string> fields = parseBarisCsv(baris);
        if (fields.size() >= 3 && !fields[1].empty()) {
            simbol.push_back({fields[1], fields[2]});
        }
    }
    return simbol;
}

string escapeJson(const string& value) {
    const char* hex = "0123456789abcdef";
    string escaped;
    for (unsigned char karakter : value) {
        switch (karakter) {
        case '"': escaped += "\\\""; break;
        case '\\': escaped += "\\\\"; break;
        case '\b': escaped += "\\b"; break;
        case '\f': escaped += "\\f"; break;
        case '\n': escaped += "\\n"; break;
        case '\r': escaped += "\\r"; break;
        case '\t': escaped += "\\t"; break;
        default:
            if (karakter < 0x20) {
                escaped += "\\u00";
                escaped += hex[karakter >> 4];
                escaped += hex[karakter & 0x0f];
            } else {
                escaped += static_cast<char>(karakter);
            }
        }
    }
    return escaped;
}

string decodeQueryValue(const string& value) {
    string decoded;
    for (size_t i = 0; i < value.size(); ++i) {
        if (value[i] == '+' ) {
            decoded += ' ';
        } else if (value[i] == '%' && i + 2 < value.size()) {
            auto hexValue = [](char c) -> int {
                if (c >= '0' && c <= '9') return c - '0';
                if (c >= 'a' && c <= 'f') return c - 'a' + 10;
                if (c >= 'A' && c <= 'F') return c - 'A' + 10;
                return -1;
            };
            const int high = hexValue(value[i + 1]);
            const int low = hexValue(value[i + 2]);
            if (high >= 0 && low >= 0) {
                decoded += static_cast<char>((high << 4) | low);
                i += 2;
            } else {
                decoded += value[i];
            }
        } else {
            decoded += value[i];
        }
    }
    return decoded;
}

string ambilParameterQuery(const string& query, const string& key, const string& defaultVal) {
    const string searchKey = key + "=";
    size_t pos = 0;
    while ((pos = query.find(searchKey, pos)) != string::npos) {
        if (pos == 0 || query[pos - 1] == '&') {
            pos += searchKey.length();
            const size_t endPos = query.find('&', pos);
            const string value = endPos == string::npos ? query.substr(pos) : query.substr(pos, endPos - pos);
            return decodeQueryValue(value);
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

string bacaFileHTML(const string& path) {
    ifstream file(path);
    if (!file.is_open()) return "<h1>Error: File html/index.html tidak ditemukan!</h1>";
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main() {
    const vector<StockSymbol> daftarSimbol = bacaMetadataSimbol("symbols_valid_meta.csv");
    if (daftarSimbol.empty()) {
        cerr << "Gagal membaca symbols_valid_meta.csv atau file tidak berisi simbol.\n";
    }

    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "Gagal inisialisasi Winsock.\n";
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        cerr << "Gagal membuat socket server.\n";
        WSACleanup();
        return 1;
    }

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

    if (listen(serverSocket, 10) == SOCKET_ERROR) {
        cerr << "Gagal memulai server pada port 8080.\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "==========================================================\n";
    cout << "  SERVER BENCHMARK PENCARIAN SAHAM BERJALAN!\n";
    cout << "  Data simbol dimuat: " << daftarSimbol.size() << "\n";
    cout << "  Buka di browser: http://localhost:8080\n";
    cout << "  Tekan Ctrl+C di terminal ini untuk menghentikan server.\n";
    cout << "==========================================================\n";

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

        if (requestLine.find("GET /api/symbols ") == 0) {
            contentType = "application/json; charset=UTF-8";
            if (daftarSimbol.empty()) {
                responseBody = "{\"error\":\"Metadata simbol tidak tersedia.\"}";
            } else {
                ostringstream json;
                json << '[';
                for (size_t i = 0; i < daftarSimbol.size(); ++i) {
                    if (i > 0) json << ',';
                    json << "{\"symbol\":\"" << escapeJson(daftarSimbol[i].symbol)
                         << "\",\"name\":\"" << escapeJson(daftarSimbol[i].name) << "\"}";
                }
                json << ']';
                responseBody = json.str();
            }
        } else if (requestLine.find("GET /api/search?") == 0 ||
                   requestLine.find("GET /api/search ") == 0) {
            contentType = "application/json; charset=UTF-8";
            const string kueri = normalisasiTeks(ambilParameterQuery(query, "q", ""));
            const string algo = ambilParameterQuery(query, "algo", "keduanya");
            int n = 0;

            if (daftarSimbol.empty()) {
                responseBody = "{\"error\":\"Metadata simbol tidak tersedia.\"}";
            } else if (kueri.empty()) {
                responseBody = "{\"error\":\"Masukkan simbol atau nama perusahaan untuk dicari.\"}";
            } else if (!parsePositiveInt(ambilParameterQuery(query, "n", "100"), n)) {
                responseBody = "{\"error\":\"Ukuran input harus berupa bilangan bulat positif.\"}";
            } else if (algo != "iteratif" && algo != "rekursif" && algo != "keduanya") {
                responseBody = "{\"error\":\"Pilihan algoritma tidak valid.\"}";
            } else {
                n = min(n, static_cast<int>(daftarSimbol.size()));
                const bool jalankanIteratif = algo == "iteratif" || algo == "keduanya";
                const bool jalankanRekursif = algo == "rekursif" || algo == "keduanya";
                double iteratifUs = -1.0;
                double rekursifUs = -1.0;
                int indeksIteratif = -1;
                int indeksRekursif = -1;

                if (jalankanIteratif) {
                    double total = 0.0;
                    for (int i = 0; i < 10; ++i) {
                        const auto mulai = high_resolution_clock::now();
                        indeksIteratif = cariSimbolIteratif(daftarSimbol, kueri, n);
                        const auto selesai = high_resolution_clock::now();
                        total += duration<double, micro>(selesai - mulai).count();
                    }
                    iteratifUs = total / 10.0;
                }

                if (jalankanRekursif) {
                    double total = 0.0;
                    for (int i = 0; i < 10; ++i) {
                        const auto mulai = high_resolution_clock::now();
                        indeksRekursif = cariSimbolRekursif(daftarSimbol, kueri, n);
                        const auto selesai = high_resolution_clock::now();
                        total += duration<double, micro>(selesai - mulai).count();
                    }
                    rekursifUs = total / 10.0;
                }

                const int indeksHasil = jalankanIteratif ? indeksIteratif : indeksRekursif;
                ostringstream json;
                json << fixed << setprecision(4)
                     << "{\"n\":" << n
                     << ",\"query\":\"" << escapeJson(kueri)
                     << "\",\"found\":" << (indeksHasil >= 0 ? "true" : "false")
                     << ",\"symbol\":\"" << (indeksHasil >= 0 ? escapeJson(daftarSimbol[indeksHasil].symbol) : "")
                     << "\",\"name\":\"" << (indeksHasil >= 0 ? escapeJson(daftarSimbol[indeksHasil].name) : "")
                     << "\",\"iteratifUs\":" << (jalankanIteratif ? to_string(iteratifUs) : "null")
                     << ",\"rekursifUs\":" << (jalankanRekursif ? to_string(rekursifUs) : "null")
                     << '}';
                responseBody = json.str();
            }
        } else {
            responseBody = bacaFileHTML("html/index.html");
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
