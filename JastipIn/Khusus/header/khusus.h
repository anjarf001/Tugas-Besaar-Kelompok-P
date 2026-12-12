#ifndef KHUSUS_H_INCLUDED
#define KHUSUS_H_INCLUDED
#include "../../MLL-02/header/penawaran.h"
#include "../../BST/header/transaksiBST.h"
#include "../../MLL-02/header/penyedia.h"
#include "../../MLL-02/header/barang.h"

void khusus1(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. -
   F.S. Melakukan transaksi pembelian dengan memilih penyedia dan barang yang tersedia
        (status ready dan stok > 0), lalu memperbarui stok penawaran setelah transaksi berhasil.
        Transaksi yang berhasil disimpan ke BST melalui khusus2 */

void khusus2(TreeTransaksi &T, infotypeTransaksi x);
/* I.S. terdefinisi tree transaksi T (BMK) dan transaksi x
   F.S. Menyimpan transaksi pembelian x ke BST berdasarkan harga satuan
        (harga lebih kecil ke kiri, harga sama atau lebih besar ke kanan) */

void khusus3(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. -
   F.S. Menampilkan informasi penyedia dengan pendapatan terbanyak
        (jika ada beberapa yang sama besar, semuanya ditampilkan) */

void khusus4(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. -
   F.S. Menampilkan total transaksi aplikasi, yaitu banyaknya transaksi dan
        total nilainya (beserta rincian yang sudah lunas dan belum dibayar) */

#endif // KHUSUS_H_INCLUDED
