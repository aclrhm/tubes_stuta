#include <iostream>
#include <sstream>
#include <cstdlib>
#include "input.h"
using namespace std;

// Semua input dibaca per baris supaya buffer tidak tersisa
static string bacaBaris(const string &pesan) {
    cout << pesan;
    string s;
    if (!getline(cin, s)) {             // EOF (Ctrl+Z / Ctrl+D): keluar, hindari infinite loop
        cout << "\nInput ditutup. Program selesai.\n";
        exit(0);
    }
    size_t awal = s.find_first_not_of(" \t\r");
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r");
    return s.substr(awal, akhir - awal + 1);
}

string bacaTeks(const string &pesan, size_t maks) {
    while (true) {
        string s = bacaBaris(pesan);
        if (!s.empty() && s.length() <= maks) return s;
        cout << "  ! Wajib diisi, maksimal " << maks << " karakter.\n";
    }
}

int bacaInt(const string &pesan, int min, int maks) {
    while (true) {
        stringstream ss(bacaBaris(pesan));
        int x;
        char sisa;
        if (ss >> x && !(ss >> sisa) && x >= min && x <= maks) return x;
        cout << "  ! Masukkan angka bulat " << min << " - " << maks << ".\n";
    }
}

float bacaFloat(const string &pesan, float min, float maks) {
    while (true) {
        stringstream ss(bacaBaris(pesan));
        float x;
        char sisa;
        if (ss >> x && !(ss >> sisa) && x >= min && x <= maks) return x;
        cout << "  ! Masukkan angka " << min << " - " << maks << " (desimal pakai titik).\n";
    }
}
