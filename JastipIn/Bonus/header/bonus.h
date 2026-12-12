#ifndef BONUS_H_INCLUDED
#define BONUS_H_INCLUDED
#include "../../MLL-02/header/barang.h"
#include "../../MLL-02/header/penyedia.h"
#include "../../MLL-02/header/penawaran.h"
#include "../../BST/header/transaksiBST.h"


// 1. BARANG DENGAN PENJUALAN TERBANYAK
int hitungTerjualBarang(adrTransaksi root, string idBarang);
/* I.S. terdefinisi tree BMK dan id barang
   F.S. mengembalikan jumlah seluruh barang tersebut yang terjual
        (penjumlahan jumlahBarang dari semua transaksinya), 0 jika belum pernah terjual */

void printBarangTerlaris(ListBarang LB, TreeTransaksi T);
/* I.S. terdefinisi list barang LB (LMK) dan tree transaksi T (BMK)
   F.S. menampilkan barang dengan jumlah terjual terbanyak beserta jumlahnya
        (jika ada beberapa yang sama banyak, semuanya ditampilkan),
        atau pesan belum ada penjualan jika tidak ada transaksi */


// 2. PENYEDIA DENGAN HARGA TERMURAH UNTUK SUATU BARANG
void printPenyediaTermurah(ListBarang LB, ListPenawaran LR, string idBarang);
/* I.S. terdefinisi list barang LB (LMK), list penawaran LR (LMK), dan id barang
   F.S. menampilkan penyedia yang menawarkan barang tersebut dengan harga paling murah
        di antara penawaran yang tersedia (status ready dan stok > 0),
        (jika harganya sama, semuanya ditampilkan),
        atau pesan yang sesuai jika barang tidak ditemukan atau tidak ada penawaran tersedia */

// 3. RIWAYAT TRANSAKSI BERDASARKAN NAMA PELANGGAN
void printRiwayatPelanggan(TreeTransaksi T, string namaPelanggan);
/* I.S. terdefinisi tree transaksi T (BMK) dan nama pelanggan
   F.S. menampilkan semua transaksi milik pelanggan tersebut (huruf besar/kecil diabaikan)
        terurut naik berdasarkan harga satuan, beserta banyaknya transaksi dan total belanja,
        atau pesan tidak ditemukan jika pelanggan belum pernah bertransaksi */

// FUNGSI BANTU (dipakai juga oleh interface.cpp)
string hurufKecil(string s);
/* I.S. terdefinisi string s
   F.S. mengembalikan string baru dengan seluruh hurufnya menjadi huruf kecil
        (dipakai agar pencocokan teks tidak membedakan huruf besar dan kecil) */

#endif // BONUS_H_INCLUDED
