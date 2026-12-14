#include <iostream>
#include <iomanip>
#include <cctype>
#include "tampil.h"
using namespace std;

static string hurufKecil(string s) {
    for (char &c : s) c = tolower((unsigned char)c);
    return s;
}

void cetakHeader() {
    cout << left << setw(6) << "ID" << setw(32) << "Judul" << setw(17) << "Genre"
         << setw(22) << "Sutradara" << setw(7) << "Tahun" << "Rating\n";
    cout << string(90, '-') << '\n';
}

void cetakBaris(const Film &f) {
    cout << left << setw(6) << f.id << setw(32) << f.judul << setw(17) << f.genre
         << setw(22) << f.sutradara << setw(7) << f.tahun
         << fixed << setprecision(1) << f.rating << '\n';
}

void cetakDetail(const Film &f) {
    cout << "ID        : " << f.id << "\nJudul     : " << f.judul
         << "\nGenre     : " << f.genre << "\nSutradara : " << f.sutradara
         << "\nTahun     : " << f.tahun
         << "\nRating    : " << fixed << setprecision(1) << f.rating << '\n';
}

// Traversal maju (next) atau mundur (prev)
void tampilSemua(const List &L, bool naik) {
    if (isEmpty(L)) {
        cout << "Belum ada data film.\n";
        return;
    }
    cetakHeader();
    for (Node *p = naik ? L.first : L.last; p != nullptr; p = naik ? p->next : p->prev)
        cetakBaris(p->info);
}

// Linear search: cocok sebagian, tidak peduli huruf besar/kecil
static void cari(const List &L, const string &kunci, bool pakaiJudul) {
    string k = hurufKecil(kunci);
    int jumlah = 0;
    for (Node *p = L.first; p != nullptr; p = p->next) { //cek film satu satu
        string isi = hurufKecil(pakaiJudul ? p->info.judul : p->info.genre); // ambil dari judul atau genre trs di kecilin
    
        if (isi.find(k) != string::npos) { // kalo kata kuncinya ketemu, filmnya cocok
            if (jumlah == 0) cetakHeader(); 
            cetakBaris(p->info); // film yang cocok ditampilin
            jumlah++; // hasilnya tambah 1
        }
    }
    if (jumlah == 0) cout << "Film dengan kata kunci \"" << kunci << "\" tidak ditemukan.\n"; // gada film yang ketemu
    else cout << "Ditemukan " << jumlah << " film.\n"; // kalo ada hasil, dikasi tau jumlahnya selesai
}

void cariJudul(const List &L, const string &kunci) { cari(L, kunci, true); } //true untuk cari pake judul
void cariGenre(const List &L, const string &kunci) { cari(L, kunci, false); } // false untuk cari pake genre
