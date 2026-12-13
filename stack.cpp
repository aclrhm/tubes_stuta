#include <iostream>
#include "stack.h"
#include "tampil.h"

void createStack(Stack &S) { S.top = nullptr; }

bool isEmpty(const Stack &S) { return S.top == nullptr; }

void push(Stack &S, const Film &f) {
    S.top = new Elemen{f, S.top};
}

bool pop(Stack &S, Film &f) {
    if (isEmpty(S)) return false;
    Elemen *p = S.top;
    f = p->info;
    S.top = p->next;
    delete p;
    return true;
}

void tampilStack(const Stack &S) {
    if (isEmpty(S)) {
        std::cout << "Riwayat hapus kosong.\n";
        return;
    }
    cetakHeader();                      // baris teratas = terakhir dihapus
    for (Elemen *p = S.top; p != nullptr; p = p->next) cetakBaris(p->info);
}

void destroyStack(Stack &S) {
    Film buang;
    while (pop(S, buang)) {}
}
