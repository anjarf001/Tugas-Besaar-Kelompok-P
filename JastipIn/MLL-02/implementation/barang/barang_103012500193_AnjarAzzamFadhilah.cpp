#include "../../header/barang.h"

// SLL Insert Last: kalau kosong langsung jadi first, kalau tidak loop sampai elemen terakhir
void insertLastBarang(ListBarang &L, adrBarang P){
    if (isEmptyBarang(L)) {
        L.first = P;
    } else {
        adrBarang Q = L.first;
        while (Q->next != NULL) {       // telusuri sampai elemen terakhir
            Q = Q->next;
        }
        Q->next = P;
    }
}

// SLL Delete Last: 1 elemen pakai deleteFirst; >1 elemen loop sampai 1 elemen sebelum terakhir (Q->next->next)
void deleteLastBarang(ListBarang &L, adrBarang &P){
    P = NULL;
    if (isEmptyBarang(L)) {
        return;
    }
    if (L.first->next == NULL) {
        deleteFirstBarang(L, P);
    } else {
        adrBarang Q = L.first;
        while (Q->next->next != NULL) {
            Q = Q->next;
        }
        P = Q->next;                    // P = elemen terakhir
        Q->next = NULL;                 // Q jadi elemen terakhir yang baru
    }
}

// SLL Insert After: sambungkan P ke elemen setelah Prec dulu, baru Prec menunjuk ke P
void insertAfterBarang(ListBarang &L, adrBarang Prec, adrBarang P){
    if (isEmptyBarang(L) || Prec == NULL) {
        return;                         // list kosong / Prec tidak valid, batalkan
    }
    P->next = Prec->next;
    Prec->next = P;
}

// SLL Delete After: simpan Prec->next ke P, lompati P (Prec->next = P->next), lalu putus P->next
void deleteAfterBarang(ListBarang &L, adrBarang Prec, adrBarang &P){
    P = NULL;
    if (isEmptyBarang(L) || Prec == NULL || Prec->next == NULL) {
        return;                         // tidak ada yang bisa dihapus
    }
    P = Prec->next;
    Prec->next = P->next;
    P->next = NULL;
}

// Traversal SLL dari first sampai NULL untuk menampilkan seluruh data barang
void printBarang(ListBarang L) {
    if (isEmptyBarang(L)) {
        cout << "Data barang kosong." << endl;
        return;
    }
    adrBarang P = L.first;
    int i = 1;
    while (P != NULL ) {
        cout << i << ". ID: " << P->info.id
             << " | Nama: " << P->info.namaBarang
             << " | Kategori: " << P->info.kategori << endl;
        P = P->next;
        i++;
    }
}

// Bersihkan seluruh list barang: lepas dari depan berulang ulang lalu dealokasi memori
void hapusSemuaBarang(ListBarang &L) {
    adrBarang P;
    while (!isEmptyBarang(L)) {
        deleteFirstBarang(L, P);
        dealokasiBarang(P);
    }
}
