#include "Stack.h"

void createStack(Stack &S) {
    S.top = NULL;
}

bool isEmptyStack(Stack S) {
    return S.top == NULL;
}

// Menambah transaksi baru di puncak stack
void push(Stack &S, Transaksi x) {
    adrStack P = new elmStack;
    P->info = x;
    P->next = S.top;
    S.top = P;
}

// Mengambil transaksi paling atas (terbaru), stack harus tidak kosong
void pop(Stack &S, Transaksi &x) {
    adrStack P = S.top;
    x = P->info;
    S.top = P->next;
    delete P;
}

int countStack(Stack S) {
    int n = 0;
    adrStack P = S.top;
    while (P != NULL) {
        n++;
        P = P->next;
    }
    return n;
}
