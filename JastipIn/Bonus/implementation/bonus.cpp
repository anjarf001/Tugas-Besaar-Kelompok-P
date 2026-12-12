#include "../header/bonus.h"
#include <cctype>

// 1. BARANG DENGAN PENJUALAN TERBANYAK
// Ukuran "penjualan" = jumlah unit barang (jumlahBarang), bukan banyaknya transaksi

int hitungTerjualBarang(adrTransaksi root, string idBarang) {
    if (root == NULL) {
        return 0;                                   // base case: node kosong
    }
    int jumlah = hitungTerjualBarang(root->left, idBarang)
               + hitungTerjualBarang(root->right, idBarang);
    if (root->info.idBarang == idBarang) {
        jumlah = jumlah + root->info.jumlahBarang;  // node ini ikut dihitung
    }
    return jumlah;
}

// Dua tahap seperti pada pendapatan terbanyak:
// (1) cari nilai terjual terbesar, (2) tampilkan semua barang dengan nilai itu
void printBarangTerlaris(ListBarang LB, TreeTransaksi T) {
    int maks = 0;
    adrBarang B = LB.first;
    while (B != NULL) {
        int terjual = hitungTerjualBarang(T.root, B->info.id);
        if (terjual > maks) {
            maks = terjual;
        }
        B = B->next;
    }
    if (maks == 0) {
        cout << "Belum ada penjualan." << endl;
        return;
    }
    cout << "Barang dengan penjualan terbanyak:" << endl;
    B = LB.first;
    while (B != NULL) {
        if (hitungTerjualBarang(T.root, B->info.id) == maks) {
            cout << " - " << B->info.namaBarang << " (" << B->info.id << ", "
                 << B->info.kategori << ") | Terjual: " << maks << " unit" << endl;
        }
        B = B->next;
    }
}

// 2. PENYEDIA DENGAN HARGA TERMURAH UNTUK SUATU BARANG
// Hanya penawaran yang benar-benar bisa dibeli (ready dan stok > 0) yang
// dibandingkan, karena harga murah dari penawaran habis tidak berguna

void printPenyediaTermurah(ListBarang LB, ListPenawaran LR, string idBarang) {
    adrBarang B = findBarang(LB, idBarang);
    if (B == NULL) {
        cout << "Barang tidak ditemukan." << endl;
        return;
    }
    // tahap 1: cari harga terendah
    bool ada = false;
    int termurah = 0;
    adrPenawaran R = LR.first;
    while (R != NULL) {
        if (R->barang == B && hurufKecil(R->info.status) == "ready" && R->info.stok > 0) {
            if (!ada || R->info.harga < termurah) {
                termurah = R->info.harga;
                ada = true;
            }
        }
        R = R->next;
    }
    if (!ada) {
        cout << "Belum ada penyedia dengan stok tersedia untuk " << B->info.namaBarang << "." << endl;
        return;
    }
    // tahap 2: tampilkan semua penyedia dengan harga tersebut
    cout << "Penawaran termurah untuk " << B->info.namaBarang << ":" << endl;
    R = LR.first;
    while (R != NULL) {
        if (R->barang == B && hurufKecil(R->info.status) == "ready" && R->info.stok > 0
            && R->info.harga == termurah) {
            cout << " - " << R->penyedia->info.nama << " (" << R->penyedia->info.kota << ")"
                 << " | Harga: Rp " << R->info.harga
                 << " | Stok: " << R->info.stok << endl;
        }
        R = R->next;
    }
}

// 3. RIWAYAT TRANSAKSI BERDASARKAN NAMA PELANGGAN
// Fungsi bantu: ubah ke huruf kecil agar "Andi" dan "andi" dianggap sama
string hurufKecil(string s) {
    for (unsigned int i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

// Telusuri tree secara IN-ORDER (hasil terurut naik menurut harga satuan)
// sambil menghitung banyaknya transaksi dan total belanja pelanggan
void telusuriRiwayat(adrTransaksi root, string namaKecil, int &banyak, int &total) {
    if (root == NULL) {
        return;
    }
    telusuriRiwayat(root->left, namaKecil, banyak, total);
    if (hurufKecil(root->info.namaPelanggan) == namaKecil) {
        banyak++;
        total = total + root->info.totalHarga;
        printInfoTransaksi(root->info);
    }
    telusuriRiwayat(root->right, namaKecil, banyak, total);
}

void printRiwayatPelanggan(TreeTransaksi T, string namaPelanggan) {
    int banyak = 0;
    int total = 0;
    cout << "Riwayat transaksi " << namaPelanggan << ":" << endl;
    telusuriRiwayat(T.root, hurufKecil(namaPelanggan), banyak, total);
    if (banyak == 0) {
        cout << "Tidak ada transaksi atas nama tersebut." << endl;
    } else {
        cout << "Jumlah transaksi: " << banyak << " | Total belanja: Rp " << total << endl;
    }
}
