#ifndef FILM_H
#define FILM_H
#include <string>

// Tipe data satu film
struct Film {
    int id;                 // kunci unik
    std::string judul;
    std::string genre;
    std::string sutradara;
    int tahun;
    float rating;           // 0.0 - 10.0
};
#endif
