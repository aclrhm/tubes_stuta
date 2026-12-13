#ifndef STACK_H
#define STACK_H
#include "film.h"

// Stack (linked list) untuk menyimpan film yang dihapus -> bisa di-undo
struct Elemen {
    Film info;
    Elemen *next;
};
struct Stack {
    Elemen *top;
};

void createStack(Stack &S);
bool isEmpty(const Stack &S);
void push(Stack &S, const Film &f);
bool pop(Stack &S, Film &f);
void tampilStack(const Stack &S);
void destroyStack(Stack &S);
#endif
