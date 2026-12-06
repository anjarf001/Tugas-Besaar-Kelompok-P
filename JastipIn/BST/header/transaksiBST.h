#ifndef TRANSAKSIBST_H_INCLUDED
#define TRANSAKSIBST_H_INCLUDED
#include <string>
#include <iostream>

using namespace std;

struct infotypeTransaksi
{
    string namaPelanggan;
    string idPenyedia; //menghubungkan transaksi dengan parent(penyedia jastip)
    string idBarang; // menghubungkan transaksi dengam child(barang)
    int jumlahBarang;
    int hargaSatuan; //Key
    int totalHarga; // hasil dari jumlahBarang * hargaSatuan
    string statusBayar; // contoh: "Lunas" atau "Belum Lunas"
};

// pointer adrTransaksi penunjuk alamat memori menuju suatu node di BST
typedef  struct nodeTransaksi *adrTransaksi;   

// kerangka dari elemen node
struct nodeTransaksi
{
    infotypeTransaksi info; //menyimpan data transaksi
    adrTransaksi left; // pointer ke anak kiri(hargsatuan lebih kecil)
    adrTransaksi right; // pointer ke anak kanan(hargsatuan lebih besar)
};

// wadah utama BST yang menyimpan alamat akar(root) 
struct TreeTransaksi
{
      adrTransaksi root;
};

//primitif
void createTreeTransaksi(TreeTransaksi &T);     // inisialisasi tree baru dalam keadaan kosong (root = NULL)
/* I.S. sembarang
   F.S. terbentuk tree kosong: root bernilai NULL */

bool isEmptyTreeTransaksi(TreeTransaksi T);`    // Mengecek apakah tree masih kosong (mengembalikan true jika root == NULL)
/* I.S. terdefinisi tree BMK
   F.S. mengembalikan true jika tree kosong dan false jika tree tidak kosong */


adrTransaksi createNodeTransaksi(infotypeTransaksi x);      // Alokasi memori untuk membuat satu node transaksi baru beserta datanya (left & right = NULL)
/* I.S. terdefinisi info x
   F.S. mengembalikan alamat node baru yang sudah dialokasi
        dengan info berisi x, left dan right bernilai NULL */

void dealokasiTransaksi(adrTransaksi &P);       // menghapus memori node yang sudah tidak terpakai agar tidak terjadi memory leak
/* I.S. terdefinisi node P yang sudah tidak dipakai
   F.S. memori node P dikembalikan ke sistem dan P bernilai NULL */

//insert
void insertTransaksi(adrTransaksi &root, adrTransaksi P);
/* I.S. terdefinisi tree BMK dan node P
   F.S. node P tersisip pada posisi yang sesuai aturan BST berdasarkan hargaSatuan,
        harga lebih kecil ke kiri, harga sama atau lebih besar ke kanan,
        jika tree kosong maka P menjadi root */


// search
adrTransaksi findTransaksi(adrTransaksi root, int hargaSatuan);     // Mencari node transaksi berdasarkan key hargaSatuan (lebih cepat karena membagi ruang pencarian)
/* I.S. terdefinisi tree BMK dan harga satuan
   F.S. mengembalikan alamat node yang cocok (yang pertama ditemui dari root
        jika ada harga yang sama) atau NULL jika tidak ditemukan */

adrTransaksi findMinTransaksi(adrTransaksi root);       // Mencari transaksi dengan hargaSatuan termurah (menelusuri cabang paling kiri)
/* I.S. terdefinisi tree BMK
   F.S. mengembalikan alamat node dengan harga satuan terkecil (paling kiri)
        atau NULL jika tree kosong */

adrTransaksi findMaxTransaksi(adrTransaksi root);       // Mencari transaksi dengan hargaSatuan termahal (menelusuri cabang paling kanan)
/* I.S. terdefinisi tree BMK
   F.S. mengembalikan alamat node dengan harga satuan terbesar (paling kanan)
        atau NULL jika tree kosong */


// delete
void deleteTransaksi(adrTransaksi &root, int hargaSatuan);
/* I.S. terdefinisi tree BMK dan harga satuan
   F.S. node dengan harga satuan tersebut dihapus dan aturan BST tetap terjaga:
        daun langsung dihapus, node dengan satu anak digantikan anaknya,
        node dengan dua anak diganti info-nya dengan node terkecil subtree kanan
        lalu node terkecil tersebut dihapus,
        tree tidak berubah jika kosong atau harga tidak ditemukan */

// traversal
// Menampilkan detail satu data transaksi agar tidak menulis cout berulang kali
void printInfoTransaksi(infotypeTransaksi x);
/* I.S. terdefinisi info x
   F.S. menampilkan seluruh isi info x dalam satu baris */

void inOrderTransaksi(adrTransaksi root);
/* I.S. terdefinisi tree BMK
   F.S. jika tree tidak kosong menampilkan semua info dengan urutan
        kiri, node, kanan (terurut naik berdasarkan harga satuan) */

void preOrderTransaksi(adrTransaksi root);
/* I.S. terdefinisi tree BMK
   F.S. jika tree tidak kosong menampilkan semua info dengan urutan
        node, kiri, kanan */

void postOrderTransaksi(adrTransaksi root);
/* I.S. terdefinisi tree BMK
   F.S. jika tree tidak kosong menampilkan semua info dengan urutan
        kiri, kanan, node */

// pendukung
// Menghitung total seluruh node transaksi di dalam BST (bisa dipakai untuk fungsional total transaksi aplikasi)
int countNodeTransaksi(adrTransaksi root);
/* I.S. terdefinisi tree BMK
   F.S. mengembalikan jumlah seluruh node (jumlah transaksi),
        0 jika tree kosong */

int heightTransaksi(adrTransaksi root);
/* I.S. terdefinisi tree BMK
   F.S. mengembalikan tinggi tree (jumlah node pada lintasan terpanjang
        dari root ke daun), 0 jika tree kosong */

// pencarian semua harga yg sama dan pembersih memori
int printTransaksiHarga(adrTransaksi root, int hargaSatuan);
/* I.S. terdefinisi tree BMK dan harga satuan
   F.S. menampilkan semua transaksi dengan harga satuan tersebut (termasuk yang kembar)
        dan mengembalikan jumlahnya, 0 jika tidak ada */

void hapusSemuaTransaksi(adrTransaksi &root);
/* I.S. terdefinisi tree BMK
   F.S. semua node dihapus dan memorinya dikembalikan, root bernilai NULL */


// Perhitungan pada tree (rekursif, menelusuri seluruh node)
int hitungPendapatanPenyedia(adrTransaksi root, string idPenyedia);
/* I.S. terdefinisi tree BMK dan id penyedia
   F.S. mengembalikan jumlah totalHarga seluruh transaksi milik penyedia tersebut,
        0 jika tidak ada transaksi */

int hitungPendapatanLunas(adrTransaksi root, string idPenyedia);
/* I.S. terdefinisi tree BMK dan id penyedia
   F.S. mengembalikan jumlah totalHarga transaksi penyedia tersebut yang statusnya lunas,
        0 jika tidak ada */

int totalNilaiTransaksi(adrTransaksi root);
/* I.S. terdefinisi tree BMK
   F.S. mengembalikan jumlah totalHarga seluruh transaksi, 0 jika tree kosong */

int totalNilaiLunas(adrTransaksi root);
/* I.S. terdefinisi tree BMK
   F.S. mengembalikan jumlah totalHarga seluruh transaksi yang statusnya lunas,
        0 jika tidak ada */
#endif // TRANSAKSIBST_H_INCLUDED
