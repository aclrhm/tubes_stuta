#ifndef LISTFILM_H
#define LISTFILM_H
#include "film.h"

// Doubly Linked List, selalu terurut naik berdasarkan ID
struct Node {
    Film info;
    Node *prev;
    Node *next;
};
struct List {
    Node *first;
    Node *last;
};

void createList(List &L);
bool isEmpty(const List &L);
Node *findById(const List &L, int id);
bool insertSorted(List &L, const Film &f);       // false jika ID sudah ada
bool deleteById(List &L, int id, Film &hapus);   // false jika tidak ditemukan
void destroyList(List &L);
#endif
