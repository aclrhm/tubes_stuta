#include "listfilm.h"

void createList(List &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmpty(const List &L) {
    return L.first == nullptr;
}

Node *findById(const List &L, int id) {
    Node *p = L.first;
    while (p != nullptr && p->info.id != id) p = p->next;
    return p;
}

bool insertSorted(List &L, const Film &f) {
    if (findById(L, f.id) != nullptr) return false;

    Node *baru = new Node{f, nullptr, nullptr};
    Node *q = L.first;                       // cari node pertama yang ID-nya lebih besar
    while (q != nullptr && q->info.id < f.id) q = q->next;

    baru->next = q;
    baru->prev = (q != nullptr) ? q->prev : L.last;

    if (baru->prev != nullptr) baru->prev->next = baru;
    else L.first = baru;                     // insert di awal
    if (q != nullptr) q->prev = baru;
    else L.last = baru;                      // insert di akhir
    return true;
}

bool deleteById(List &L, int id, Film &hapus) {
    Node *p = findById(L, id);
    if (p == nullptr) return false;

    if (p->prev != nullptr) p->prev->next = p->next;
    else L.first = p->next;                  // hapus awal
    if (p->next != nullptr) p->next->prev = p->prev;
    else L.last = p->prev;                   // hapus akhir

    hapus = p->info;
    delete p;
    return true;
}

void destroyList(List &L) {
    Film buang;
    while (!isEmpty(L)) deleteById(L, L.first->info.id, buang);
}
