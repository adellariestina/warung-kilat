#include "mll.h"

void createMLL(MLL &L) {
    L.first = NULL;
    L.pendapatan = 0;
    L.dilayani = 0;
    L.pergi = 0;
}

adrParent alokasiParent(int id, int kapasitas) {
    adrParent P = new elmParent;
    P->idTempat = id;
    P->kapasitas = kapasitas;
    P->terisi = false;
    P->firstChild = NULL;
    P->next = NULL;
    return P;
}

adrChild alokasiChild(Pelanggan x) {
    adrChild C = new elmChild;
    C->info = x;
    C->next = NULL;
    return C;
}

void insertLastParent(MLL &L, adrParent P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrParent Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertLastChild(adrParent P, adrChild C) {
    if (P->firstChild == NULL) {
        P->firstChild = C;
    } else {
        adrChild Q = P->firstChild;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

void deleteFirstChild(adrParent P, adrChild &C) {
    C = P->firstChild;
    if (C != NULL) {
        P->firstChild = C->next;
        C->next = NULL;
    }
}

void deleteChild(adrParent P, int idPelanggan, adrChild &C) {
    C = NULL;
    adrChild Q = P->firstChild;
    adrChild prev = NULL;
    while (Q != NULL && Q->info.id != idPelanggan) {
        prev = Q;
        Q = Q->next;
    }
    if (Q != NULL) {
        if (prev == NULL) {
            P->firstChild = Q->next;
        } else {
            prev->next = Q->next;
        }
        Q->next = NULL;
        C = Q;
    }
}

adrParent findParent(MLL L, int idTempat) {
    adrParent P = L.first;
    while (P != NULL && P->idTempat != idTempat) {
        P = P->next;
    }
    return P;
}

int countChild(adrParent P) {
    int n = 0;
    adrChild C = P->firstChild;
    while (C != NULL) {
        n++;
        C = C->next;
    }
    return n;
}

// 0 = berhasil, 1 = meja tidak ada, 2 = kapasitas < 1,
// 3 = lebih kecil dari jumlah pelanggan yang duduk
int updateKapasitas(MLL &L, int idMeja, int kapasitasBaru) {
    adrParent P = findParent(L, idMeja);
    if (P == NULL || P->idTempat == 0) {
        return 1;
    }
    if (kapasitasBaru < 1) {
        return 2;
    }
    if (P->firstChild != NULL && kapasitasBaru < P->firstChild->info.jumlah) {
        return 3;
    }
    P->kapasitas = kapasitasBaru;
    return 0;
}
