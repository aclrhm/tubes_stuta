#include <iostream>
#include "listfilm.h"
#include "stack.h"
#include "tampil.h"
#include "input.h"
using namespace std;

const int ID_MAKS = 99999;

// Minta ID lalu kembalikan node-nya (nullptr jika kosong / tidak ada)
Node *pilihFilm(const List &L) {
    if (isEmpty(L)) {
        cout << "Belum ada data film.\n";
        return nullptr;
    }
    Node *p = findById(L, bacaInt("ID film: ", 1, ID_MAKS));
    if (p == nullptr) cout << "Film tidak ditemukan.\n";
    return p;
}

void tambah(List &L) {
    Film f;
    f.id = bacaInt("ID (1-99999)   : ", 1, ID_MAKS);
    if (findById(L, f.id) != nullptr) {
        cout << "Gagal: ID sudah dipakai.\n";
        return;
    }
    f.judul = bacaTeks("Judul          : ", 30);
    f.genre = bacaTeks("Genre          : ", 15);
    f.sutradara = bacaTeks("Sutradara      : ", 20);
    f.tahun = bacaInt("Tahun rilis    : ", 1888, 2026);
    f.rating = bacaFloat("Rating (0-10)  : ", 0, 10);
    insertSorted(L, f);
    cout << "Film berhasil ditambahkan.\n";
}

// ID tidak boleh diubah supaya urutan list tetap terjaga
void ubah(List &L) {
    Node *p = pilihFilm(L);
    if (p == nullptr) return;
    Film &f = p->info;
    int pilih;
    do {
        cout << '\n';
        cetakDetail(f);
        cout << "\nUbah: 1.Judul 2.Genre 3.Sutradara 4.Tahun 5.Rating 0.Kembali\n";
        pilih = bacaInt("Pilih: ", 0, 5);
        if (pilih == 1) f.judul = bacaTeks("Judul baru: ", 30);
        else if (pilih == 2) f.genre = bacaTeks("Genre baru: ", 15);
        else if (pilih == 3) f.sutradara = bacaTeks("Sutradara baru: ", 20);
        else if (pilih == 4) f.tahun = bacaInt("Tahun baru: ", 1888, 2026);
        else if (pilih == 5) f.rating = bacaFloat("Rating baru: ", 0, 10);
        if (pilih != 0) cout << "Data diperbarui.\n";
    } while (pilih != 0);
}

void hapus(List &L, Stack &S) {
    Node *p = pilihFilm(L);
    if (p == nullptr) return;
    cetakDetail(p->info);
    if (bacaInt("Yakin hapus? (1=Ya, 0=Batal): ", 0, 1) == 0) return;
    Film f;
    deleteById(L, p->info.id, f);
    push(S, f);
    cout << "Film \"" << f.judul << "\" dihapus.\n";
}

void menuCari(const List &L) {
    cout << "\n1.Cari ID 2.Cari Judul 3.Cari Genre 0.Kembali\n";
    int pilih = bacaInt("Pilih: ", 0, 3);
    if (pilih == 0) return;
    if (isEmpty(L)) {
        cout << "Belum ada data film.\n";
    } else if (pilih == 1) {
        Node *p = pilihFilm(L);
        if (p != nullptr) cetakDetail(p->info);
    } else if (pilih == 2) {
        cariJudul(L, bacaTeks("Kata kunci judul: ", 30));
    } else {
        cariGenre(L, bacaTeks("Kata kunci genre: ", 15));
    }
}

void menuRiwayat(List &L, Stack &S) {
    cout << "\n1.Lihat riwayat hapus 2.Undo hapus terakhir 0.Kembali\n";
    int pilih = bacaInt("Pilih: ", 0, 2);
    if (pilih == 1) {
        tampilStack(S);
    } else if (pilih == 2) {
        Film f;
        if (!pop(S, f)) {
            cout << "Tidak ada yang bisa di-undo.\n";
        } else if (insertSorted(L, f)) {
            cout << "Film \"" << f.judul << "\" dikembalikan.\n";
        } else {
            push(S, f);             // ID sudah dipakai film lain, simpan lagi
            cout << "Gagal: ID " << f.id << " sudah dipakai film lain.\n";
        }
    }
}

int main() {
    List L;
    Stack S;
    createList(L);
    createStack(S);
    int pilih;
    do {
        cout << "\n===== SISTEM DATA FILM =====\n"
             << "1. Tambah Film\n2. Lihat Detail Film\n3. Ubah Film\n4. Hapus Film\n"
             << "5. Cari Film\n6. Tampilkan Semua Film\n7. Riwayat Hapus / Undo\n0. Keluar\n";
        pilih = bacaInt("Pilih menu: ", 0, 7);
        switch (pilih) {
            case 1: tambah(L); break;
            case 2: {
                Node *p = pilihFilm(L);
                if (p != nullptr) cetakDetail(p->info);
                break;
            }
            case 3: ubah(L); break;
            case 4: hapus(L, S); break;
            case 5: menuCari(L); break;
            case 6: {
                cout << "\n1.ID naik 2.ID turun 0.Kembali\n";
                int u = bacaInt("Pilih: ", 0, 2);
                if (u != 0) tampilSemua(L, u == 1);
                break;
            }
            case 7: menuRiwayat(L, S); break;
        }
    } while (pilih != 0);
    destroyList(L);
    destroyStack(S);
    cout << "Terima kasih!\n";
    return 0;
}
