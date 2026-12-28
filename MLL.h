#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Menu {
    string nama;
    int harga;
};

// CHILD: data pelanggan
struct Pelanggan {
    int id;
    string nama;
    int jumlah;       // jumlah orang
    int idMenu;       // menu yang dipesan (index DAFTAR_MENU)
    int kesabaran;    // sisa kesabaran
};

typedef struct elmChild *adrChild;
typedef struct elmParent *adrParent;

struct elmChild {
    Pelanggan info;
    adrChild next;
};

// PARENT: tempat (idTempat 0 = antrean, 1..5 = meja)
struct elmParent {
    int idTempat;
    int kapasitas;
    bool terisi;
    adrChild firstChild;
    adrParent next;
};

// RESTORAN: pegangan list + data hasil permainan
struct MLL {
    adrParent first;
    int pendapatan;
    int dilayani;
    int pergi;
};

void createMLL(MLL &L);
adrParent alokasiParent(int id, int kapasitas);
adrChild alokasiChild(Pelanggan x);
void insertLastParent(MLL &L, adrParent P);
void insertLastChild(adrParent P, adrChild C);
void deleteFirstChild(adrParent P, adrChild &C);
void deleteChild(adrParent P, int idPelanggan, adrChild &C);
adrParent findParent(MLL L, int idTempat);
int countChild(adrParent P);
int updateKapasitas(MLL &L, int idMeja, int kapasitasBaru);

#endif // MLL_H_INCLUDED
