#ifndef STACK_H_INCLUDED
#define STACK_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// Data satu transaksi (pelanggan yang selesai dilayani)
struct Transaksi {
    int idPelanggan;
    string nama;
    int idMeja;
    int bayar;           // total yang dibayar (harga + tip)
    int sisaKesabaran;   // sisa kesabaran saat dilayani
};

typedef struct elmStack *adrStack;

struct elmStack {
    Transaksi info;
    adrStack next;
};

// Stack riwayat transaksi (LIFO): top = transaksi terbaru
struct Stack {
    adrStack top;
};

void createStack(Stack &S);
bool isEmptyStack(Stack S);
void push(Stack &S, Transaksi x);
void pop(Stack &S, Transaksi &x);
int countStack(Stack S);

#endif // STACK_H_INCLUDED

