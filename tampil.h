#ifndef TAMPIL_H
#define TAMPIL_H
#include <string>
#include "listfilm.h"

void cetakHeader();
void cetakBaris(const Film &f);
void cetakDetail(const Film &f);
void tampilSemua(const List &L, bool naik);
void cariJudul(const List &L, const std::string &kunci);
void cariGenre(const List &L, const std::string &kunci);
#endif
