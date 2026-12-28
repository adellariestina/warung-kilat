#include <iostream>
#include <cstdlib>
#include <ctime>
#include "MLL.h"
#include "Stack.h"
using namespace std;

const int DURASI = 30;          // lama permainan
const int MAX_ANTRE = 4;        // maksimal pelanggan di antrean
const int PELUANG_DATANG = 30;  // peluang pelanggan datang tiap waktu (%)

const Menu DAFTAR_MENU[3] = {
    {"Nasi Goreng", 15000},
    {"Mie Ayam", 12000},
    {"Soto Ayam", 13000}
};
const string DAFTAR_NAMA[6] = {"Budi", "Siti", "Andi", "Dewi", "Rudi", "Sari"};

// ===== SUBPROGRAM 1: cari meja kosong yang muat =====
adrParent cariMejaKosong(MLL L, int jumlah) {
    adrParent P = L.first->next;            // lewati antrean
    while (P != NULL) {
        if (!P->terisi && P->kapasitas >= jumlah) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// ===== SUBPROGRAM 2: kurangi kesabaran semua pelanggan =====
void kurangiKesabaran(MLL &L) {
    adrParent P = L.first;
    while (P != NULL) {
        adrChild C = P->firstChild;
        while (C != NULL) {
            adrChild next = C->next;        // simpan dulu, C bisa dihapus
            C->info.kesabaran--;
            if (C->info.kesabaran <= 0) {
                cout << "- " << C->info.nama << " kehabisan kesabaran dan pergi!\n";
                L.pergi++;
                if (P->idTempat != 0) {
                    P->terisi = false;
                }
                adrChild hapus;
                deleteChild(P, C->info.id, hapus);
                delete hapus;
            }
            C = next;
        }
        P = P->next;
    }
}

// ===== SUBPROGRAM 3: hitung pendapatan (harga + tip dari sisa kesabaran) =====
int hitungPendapatan(int harga, int sisaKesabaran) {
    return harga + sisaKesabaran * 500;
}

// ===== SUBPROGRAM 4: tingkat kepuasan dari sisa kesabaran =====
string teksKepuasan(int sisaKesabaran) {
    if (sisaKesabaran >= 7) return "Sangat Puas";
    if (sisaKesabaran >= 4) return "Puas";
    return "Kurang Puas";
}

// ===== Pelanggan datang: masuk ke akhir antrean =====
void pelangganDatang(MLL &L, int &idBaru) {
    if (rand() % 100 >= PELUANG_DATANG) {
        return;
    }
    adrParent antrean = L.first;
    if (countChild(antrean) >= MAX_ANTRE) {
        cout << "- Antrean penuh, ada pelanggan yang langsung pergi.\n";
        L.pergi++;
        return;
    }
    Pelanggan x;
    x.id = idBaru++;
    x.nama = DAFTAR_NAMA[rand() % 6];
    x.jumlah = rand() % 6 + 1;
    x.idMenu = rand() % 3;
    x.kesabaran = 10 + rand() % 4;
    insertLastChild(antrean, alokasiChild(x));
    cout << "- " << x.nama << " (" << x.jumlah << " orang) masuk antrean.\n";
}

// ===== Tampilan =====
void tampilkan(MLL L, int waktu) {
    cout << "\n=============== WARUNG KILAT ===============\n";
    cout << "Waktu: " << waktu << "/" << DURASI
         << " | Pendapatan: Rp" << L.pendapatan << "\n";
    adrParent P = L.first;
    while (P != NULL) {
        if (P->idTempat == 0) {
            cout << "\n[ANTREAN]\n";
        } else {
            cout << "\n[MEJA " << P->idTempat << "] kapasitas " << P->kapasitas
                 << (P->terisi ? " - TERISI" : " - kosong") << "\n";
        }
        adrChild C = P->firstChild;
        while (C != NULL) {
            cout << "   " << C->info.nama << " (" << C->info.jumlah << " org)"
                 << " | " << DAFTAR_MENU[C->info.idMenu].nama
                 << " | Sabar: " << C->info.kesabaran << "\n";
            C = C->next;
        }
        P = P->next;
    }
    if (L.first->firstChild != NULL) {
        adrParent saran = cariMejaKosong(L, L.first->firstChild->info.jumlah);
        if (saran != NULL) {
            cout << "\nSaran: dudukkan " << L.first->firstChild->info.nama
                 << " di Meja " << saran->idTempat << "\n";
        }
    }
}

int bacaInt() {
    int x;
    if (!(cin >> x)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return -1;
    }
    return x;
}

// ===== Aksi pemain (true = berhasil, memakan 1 waktu) =====
bool aksiDudukkan(MLL &L) {
    adrParent antrean = L.first;
    if (antrean->firstChild == NULL) {
        cout << "Antrean kosong.\n";
        return false;
    }
    cout << "Nomor meja: ";
    adrParent meja = findParent(L, bacaInt());
    if (meja == NULL || meja->idTempat == 0 || meja->terisi) {
        cout << "Meja tidak valid atau sudah terisi.\n";
        return false;
    }
    if (meja->kapasitas < antrean->firstChild->info.jumlah) {
        cout << "Kapasitas meja kurang.\n";
        return false;
    }
    adrChild C;
    deleteFirstChild(antrean, C);   // keluar dari antrean
    insertLastChild(meja, C);       // masuk ke meja
    meja->terisi = true;
    cout << C->info.nama << " duduk di Meja " << meja->idTempat << ".\n";
    return true;
}

bool aksiLayani(MLL &L, Stack &riwayat) {
    cout << "Nomor meja: ";
    adrParent meja = findParent(L, bacaInt());
    if (meja == NULL || meja->idTempat == 0 || meja->firstChild == NULL) {
        cout << "Tidak ada pelanggan di meja itu.\n";
        return false;
    }
    adrChild C = meja->firstChild;
    int harga = DAFTAR_MENU[C->info.idMenu].harga * C->info.jumlah;
    int bayar = hitungPendapatan(harga, C->info.kesabaran);
    L.pendapatan += bayar;
    L.dilayani++;
    cout << C->info.nama << " (" << teksKepuasan(C->info.kesabaran)
         << ") membayar Rp" << bayar << ".\n";
    Transaksi t;                    // catat ke riwayat (push)
    t.idPelanggan = C->info.id;
    t.nama = C->info.nama;
    t.idMeja = meja->idTempat;
    t.bayar = bayar;
    t.sisaKesabaran = C->info.kesabaran;
    push(riwayat, t);
    adrChild hapus;
    deleteChild(meja, C->info.id, hapus);
    delete hapus;
    meja->terisi = false;
    return true;
}

bool aksiUbahKapasitas(MLL &L) {
    cout << "Nomor meja: ";
    int no = bacaInt();
    cout << "Kapasitas baru: ";
    int baru = bacaInt();
    int hasil = updateKapasitas(L, no, baru);
    if (hasil == 0) {
        cout << "Kapasitas Meja " << no << " diubah menjadi " << baru << ".\n";
    } else if (hasil == 1) {
        cout << "Meja tidak ditemukan.\n";
    } else if (hasil == 2) {
        cout << "Kapasitas baru harus minimal 1.\n";
    } else {
        cout << "Kapasitas baru lebih kecil dari jumlah pelanggan di meja itu.\n";
    }
    return false;   // mengatur meja tidak memakan waktu permainan
}

// Lihat riwayat dari yang terbaru (traversal stack dari top)
bool aksiLihatRiwayat(Stack riwayat) {
    if (isEmptyStack(riwayat)) {
        cout << "Riwayat transaksi masih kosong.\n";
        return false;
    }
    cout << "\n--- Riwayat Transaksi (terbaru di atas) ---\n";
    adrStack P = riwayat.top;
    int no = 1;
    while (P != NULL) {
        cout << no << ". " << P->info.nama << " | Meja " << P->info.idMeja
             << " | Rp" << P->info.bayar << " | "
             << teksKepuasan(P->info.sisaKesabaran) << "\n";
        P = P->next;
        no++;
    }
    return false;   // melihat riwayat tidak memakan waktu
}

// Refund transaksi terakhir (pop stack), pendapatan dikembalikan
bool aksiRefund(MLL &L, Stack &riwayat) {
    if (isEmptyStack(riwayat)) {
        cout << "Tidak ada transaksi untuk di-refund.\n";
        return false;
    }
    Transaksi t;
    pop(riwayat, t);
    L.pendapatan -= t.bayar;
    L.dilayani--;
    cout << "Transaksi " << t.nama << " (Rp" << t.bayar << ") di-refund.\n";
    return false;   // tidak memakan waktu
}

int main() {
    srand((unsigned) time(NULL));

    // Inisialisasi: parent 0 = antrean, parent 1..5 = meja
    MLL L;
    createMLL(L);
    insertLastParent(L, alokasiParent(0, 0));
    int kapasitas[5] = {2, 2, 4, 4, 6};
    for (int i = 0; i < 5; i++) {
        insertLastParent(L, alokasiParent(i + 1, kapasitas[i]));
    }

    Stack riwayat;
    createStack(riwayat);

    int idBaru = 1;
    int waktu = 1;
    while (waktu <= DURASI) {
        tampilkan(L, waktu);
        cout << "\n1. Dudukkan pelanggan terdepan\n";
        cout << "2. Layani meja (sajikan + bayar)\n";
        cout << "3. Tunggu\n";
        cout << "4. Ubah kapasitas meja\n";
        cout << "5. Lihat riwayat transaksi\n";
        cout << "6. Refund transaksi terakhir\n";
        cout << "0. Berhenti\n";
        cout << "Pilih: ";
        int pilih = bacaInt();
        if (pilih == 0) {
            break;
        }
        bool berhasil = false;
        if (pilih == 1) berhasil = aksiDudukkan(L);
        else if (pilih == 2) berhasil = aksiLayani(L, riwayat);
        else if (pilih == 3) berhasil = true;
        else if (pilih == 4) berhasil = aksiUbahKapasitas(L);
        else if (pilih == 5) berhasil = aksiLihatRiwayat(riwayat);
        else if (pilih == 6) berhasil = aksiRefund(L, riwayat);
        else cout << "Pilihan tidak valid.\n";

        if (berhasil) {
            kurangiKesabaran(L);
            pelangganDatang(L, idBaru);
            waktu++;
        }
    }

    cout << "\n=============== HASIL AKHIR ===============\n";
    cout << "Pelanggan dilayani : " << L.dilayani << "\n";
    cout << "Pelanggan pergi    : " << L.pergi << "\n";
    cout << "Total pendapatan   : Rp" << L.pendapatan << "\n";
    cout << "Skor               : " << L.dilayani * 10 - L.pergi * 5 << "\n";
    return 0;
}
