#ifndef PENAWARAN_H_INCLUDED
#define PENAWARAN_H_INCLUDED
#include "penyedia.h"
#include "barang.h"
#include <string>
#include <iostream>

using namespace std;

struct infotypePenawaran {
    int harga;
    int stok;
    string status;   // "ready" , "habis" , "PO"
};

typedef struct elmPenawaran *adrPenawaran; //alias untuk pointer ke elemen penawaran

// kerangka dari elemen list
struct elmPenawaran {
    infotypePenawaran info;  
    adrPenawaran next;       
    adrPenawaran prev;       
    adrPenyedia penyedia;    // pointer ke PARENT (penyedia yang menawarkan)
    adrBarang barang;        // pointer ke CHILD  (barang yang ditawarkan)
};

// kerangka dari list
struct ListPenawaran {
    adrPenawaran first;
    adrPenawaran last;
};

// pengecekan apakah list kosong
bool isEmptyPenawaran(ListPenawaran L);
/* I.S. terdefinisi list
   F.S. mengembalikan true jika list kosong dan false jika list tidak kosong */

// pembuatan list kosong
void createListPenawaran(ListPenawaran &L);
/* I.S. ~
   F.S. terbentuk list kosong */

// manajemen memori
adrPenawaran createElmPenawaran(infotypePenawaran x, adrPenyedia P, adrBarang B);
/* I.S. terdefinisi info x, alamat penyedia P dan alamat barang B
   F.S. mengembalikan alamat elemen baru yang sudah dialokasi dengan info berisi x,
        penyedia menunjuk P, barang menunjuk B, next dan prev bernilai NULL */

void dealokasiPenawaran(adrPenawaran &P);
/* I.S. terdefinisi elemen list P yang sudah tidak dipakai
   F.S. memori elemen P dikembalikan ke sistem dan P bernilai NULL */

// pencarian sebuah elemen list
adrPenawaran findPenawaran(ListPenawaran L, adrPenyedia P, adrBarang B);
/* I.S. terdefinisi list, alamat penyedia P dan alamat barang B
   F.S. mengembalikan alamat elemen penawaran yang menghubungkan P dan B
        atau NULL jika tidak ditemukan */

// penambahan elemen *
void insertFirstPenawaran(ListPenawaran &L, adrPenawaran P);
/* I.S. terdefinisi list yang mungkin kosong dan elemen list P
   F.S. elemen list P menjadi elemen pertama list,
        jika list sebelumnya kosong maka P juga menjadi elemen terakhir */

void insertAfterPenawaran(ListPenawaran &L, adrPenawaran Prec, adrPenawaran P);
/* I.S. terdefinisi list yang mungkin kosong, elemen list P dan elemen list prec
   F.S. elemen list P berada tepat setelah prec,
        jika prec adalah elemen terakhir maka P menjadi elemen terakhir,
        jika list kosong atau prec NULL maka list tidak berubah */

void insertLastPenawaran(ListPenawaran &L, adrPenawaran P);
/* I.S. terdefinisi list yang mungkin kosong dan elemen list P
   F.S. elemen list P menjadi elemen terakhir list,
        jika list sebelumnya kosong maka P juga menjadi elemen pertama */

// penghapusan sebuah elemen
void deleteFirstPenawaran(ListPenawaran &L, adrPenawaran &P);
/* I.S. terdefinisi list yang mungkin kosong dan elemen list P
   F.S. P adalah alamat dari alamat elemen pertama list
        yang akan dihapus dan elemen list setelahnya akan menjadi
        elemen list pertama atau tidak ada elemen list pertama */

void deleteLastPenawaran(ListPenawaran &L, adrPenawaran &P);
/* I.S. terdefinisi list yang mungkin kosong dan elemen list P
   F.S. P adalah alamat dari alamat elemen terakhir list
        yang akan dihapus dan elemen list sebelumnya akan menjadi
        elemen list terakhir atau tidak ada elemen list terakhir */

void deleteAfterPenawaran(ListPenawaran &L, adrPenawaran Prec, adrPenawaran &P);
/* I.S. terdefinisi list yang mungkin kosong, elemen list P dan elemen list prec
   F.S. P adalah alamat dari alamat elemen list setelah prec
        yang akan dihapus dan elemen list setelah P akan terhubung
        langsung dengan prec atau tidak ada elemen list setelahnya */

void deleteElmPenawaran(ListPenawaran &L, adrPenawaran Q, adrPenawaran &P);
/* I.S. terdefinisi list yang mungkin kosong dan elemen list Q yang ada di list
   F.S. P adalah alamat elemen Q yang sudah dilepas dari list
        P bernilai NULL jika list kosong atau Q NULL */

// tampil
void printPenawaran(ListPenawaran L);
/* I.S. terdefinisi list LMK yang mungkin kosong
   F.S. jika list tidak kosong menampilkan semua penawaran (penyedia, barang, harga,
        stok, status), jika list kosong menampilkan pesan data penawaran kosong */


//baru oprasi primitif saja belum ada tambahan!!!
//oprasi umum akan diisi oleh anjar

// Bagian 2 : Fungsional umum MLL
// (operasi yang melibatkan ketiga list: penyedia, barang, penawaran)
// diisii oleh anjar

bool hubungkanPenawaran(ListPenyedia LP, ListBarang LB, ListPenawaran &LR,
                        string idPenyedia, string idBarang, infotypePenawaran x);
/* I.S. terdefinisi list penyedia LP, list barang LB, list penawaran LR (LMK),
        id penyedia, id barang, dan info penawaran x
   F.S. jika penyedia dan barang ditemukan dan belum pernah dihubungkan,
        penawaran baru ditambahkan di akhir LR dan fungsi mengembalikan true,
        selain itu LR tidak berubah dan fungsi mengembalikan false */

bool hapusPenawaran(ListPenawaran &LR, string idPenyedia, string idBarang);
/* I.S. terdefinisi list penawaran LR (LMK), id penyedia dan id barang
   F.S. jika penawaran antara penyedia dan barang tersebut ada, elemennya dihapus dari LR
        dan memorinya dikembalikan lalu fungsi mengembalikan true,
        selain itu LR tidak berubah dan fungsi mengembalikan false */

bool hapusPenyediaMLL(ListPenyedia &LP, ListPenawaran &LR, string idPenyedia);
/* I.S. terdefinisi list penyedia LP dan list penawaran LR (LMK) dan id penyedia
   F.S. jika penyedia ditemukan, SEMUA penawaran milik penyedia tersebut dihapus dari LR
        lalu penyedia dihapus dari LP, fungsi mengembalikan true,
        selain itu list tidak berubah dan fungsi mengembalikan false.
        (hapus parent harus menghapus relasinya agar tidak ada pointer menggantung) */

bool hapusBarangMLL(ListBarang &LB, ListPenawaran &LR, string idBarang);
/* I.S. terdefinisi list barang LB dan list penawaran LR (LMK) dan id barang
   F.S. jika barang ditemukan, SEMUA penawaran yang memuat barang tersebut dihapus dari LR
        lalu barang dihapus dari LB, fungsi mengembalikan true,
        selain itu list tidak berubah dan fungsi mengembalikan false */

int countBarangPenyedia(ListPenawaran LR, adrPenyedia P);
/* I.S. terdefinisi list penawaran LR (LMK) dan alamat penyedia P
   F.S. mengembalikan jumlah barang yang ditawarkan oleh penyedia P, 0 jika tidak ada */

int countPenyediaBarang(ListPenawaran LR, adrBarang B);
/* I.S. terdefinisi list penawaran LR (LMK) dan alamat barang B
   F.S. mengembalikan jumlah penyedia yang menawarkan barang B, 0 jika tidak ada */

void printBarangDariPenyedia(ListPenawaran LR, adrPenyedia P);
/* I.S. terdefinisi list penawaran LR (LMK) dan alamat penyedia P
   F.S. menampilkan semua barang yang ditawarkan penyedia P beserta harga, stok, status,
        atau pesan tidak ada barang jika penyedia belum punya penawaran */

void printPenyediaDariBarang(ListPenawaran LR, adrBarang B);
/* I.S. terdefinisi list penawaran LR (LMK) dan alamat barang B
   F.S. menampilkan semua penyedia yang menawarkan barang B beserta harga, stok, status,
        atau pesan tidak ada penyedia jika barang belum ditawarkan siapapun */

void printSemuaPenyediaBeserta(ListPenyedia LP, ListPenawaran LR);
/* I.S. terdefinisi list penyedia LP dan list penawaran LR (LMK)
   F.S. menampilkan setiap penyedia beserta daftar barang yang ditawarkannya
        (tampilan khas MLL: parent lalu child-nya) */

// Pembersih memori
void hapusSemuaPenawaran(ListPenawaran &L);
/* I.S. terdefinisi list LMK yang mungkin kosong
   F.S. semua elemen list dihapus dan memorinya dikembalikan, list menjadi kosong */

// Ketersediaan & Stok
int printBarangTersedia(ListPenawaran LR, adrPenyedia P);
/* I.S. terdefinisi list penawaran LR (LMK) dan alamat penyedia P
   F.S. menampilkan hanya barang milik P yang tersedia (status ready dan stok > 0)
        lengkap dengan id, harga, dan stok, serta mengembalikan jumlah barang yang ditampilkan,
        0 jika tidak ada barang tersedia */

void kurangiStokPenawaran(adrPenawaran R, int jumlah);
/* I.S. terdefinisi elemen penawaran R yang tersedia dan jumlah > 0 tidak melebihi stok R
   F.S. stok R berkurang sebesar jumlah, jika stok menjadi 0 maka status R menjadi habis */

#endif // PENAWARAN_H_INCLUDED
