#include "../../header/penawaran.h"

// buat list kosong
void createListPenawaran(ListPenawaran &L) {
    L.first = NULL;
    L.last = NULL;
}

// List kosong bila first dan last sama-sama NULL
bool isEmptyPenawaran(ListPenawaran L) {
    return L.first == NULL && L.last == NULL;
}

// Alokasi elemen baru 
// Selain info, elemen relasi menyimpan pointer ke
// parent P dan child B  ini adalah sambungan atau penyambung antar dua list yang terpisah
adrPenawaran createElmPenawaran(infotypePenawaran x, adrPenyedia P, adrBarang B) {
    adrPenawaran R = new elmPenawaran;
    R->info = x;
    R->next = NULL;
    R->prev = NULL;
    R->penyedia = P;
    R->barang = B;
    return R;
}

// Dealokasi hanya menghapus elemen relasi, penyedia dan barang TIDAK ikut terhapus
void dealokasiPenawaran(adrPenawaran &P) {
    delete P;
    P = NULL;
}

// Insert first
void insertFirstPenawaran(ListPenawaran &L, adrPenawaran P) {
    if (isEmptyPenawaran(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

// Insert last
void insertLastPenawaran(ListPenawaran &L, adrPenawaran P) {
    if (isEmptyPenawaran(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

// Insert After: sisip P setelah Prec (bila Prec elemen terakhir = insertLast)
void insertAfterPenawaran(ListPenawaran &L, adrPenawaran Prec, adrPenawaran P) {
    if (isEmptyPenawaran(L) || Prec == NULL) {
        return;
    }
    if (Prec == L.last) {
        insertLastPenawaran(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

// Delete First: lepas elemen pertama (kasus: kosong / satu elemen / banyak)
void deleteFirstPenawaran(ListPenawaran &L, adrPenawaran &P) {
    P = NULL;
    if (isEmptyPenawaran(L)) {
        return;
    }
    P = L.first;
    if (L.first == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else {
        L.first = P->next;
        L.first->prev = NULL;
        P->next = NULL;
    }
}

// Delete Last: lepas elemen terakhir (kasus: kosong / satu elemen / banyak)
void deleteLastPenawaran(ListPenawaran &L, adrPenawaran &P) {
    P = NULL;
    if (isEmptyPenawaran(L)) {
        return;
    }
    P = L.last;
    if (L.first == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else {
        L.last = P->prev;
        L.last->next = NULL;
        P->prev = NULL;
    }
}

// Delete After: lepas elemen tepat setelah Prec
void deleteAfterPenawaran(ListPenawaran &L, adrPenawaran Prec, adrPenawaran &P) {
    P = NULL;
    if (isEmptyPenawaran(L) || Prec == NULL || Prec->next == NULL) {
        return;
    }
    if (Prec->next == L.last) {
        deleteLastPenawaran(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next->prev = Prec;
        P->next = NULL;
        P->prev = NULL;
    }
}

// Delete Elm: lepas elemen Q di posisi manapun.
// Dipakai saat penghapusan cascade, karena elemen yang dihapus
// bisa berada di awal, tengah, atau akhir list.
// Trik DLL: predecessor Q bisa langsung diambil lewat Q->prev
void deleteElmPenawaran(ListPenawaran &L, adrPenawaran Q, adrPenawaran &P) {
    P = NULL;
    if (isEmptyPenawaran(L) || Q == NULL) {
        return;
    }
    if (Q == L.first) {
        deleteFirstPenawaran(L, P);
    } else if (Q == L.last) {
        deleteLastPenawaran(L, P);
    } else {
        deleteAfterPenawaran(L, Q->prev, P);   // Q->next dari Q->prev adalah Q sendiri
    }
}

// Find: sebuah penawaran dikenali dari pasangan penyedia dan barang
// Perbandingan memakai alamat (pointer), bukan id, karena elemen relasi menyimpan alamat parent dan child
//(dipakai untuk mencegah penawaran ganda pada hubungkanPenawaran
adrPenawaran findPenawaran(ListPenawaran L, adrPenyedia P, adrBarang B) {
    adrPenawaran R = L.first;
    while (R != NULL) {
        if (R->penyedia == P && R->barang == B) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

// Print: tampilkan seluruh penawaran dengan nama penyedia dan nama barang
void printPenawaran(ListPenawaran L) {
    if (isEmptyPenawaran(L)) {
        cout << "Data penawaran kosong." << endl;
        return;
    }
    adrPenawaran R = L.first;
    int i = 1;
    while (R != NULL) {
        cout << i << ". " << R->penyedia->info.nama << " (" << R->penyedia->info.id << ")"
             << " -> " << R->barang->info.namaBarang << " (" << R->barang->info.id << ")"
             << " | Harga: " << R->info.harga
             << " | Stok: " << R->info.stok
             << " | Status: " << R->info.status << endl;
        R = R->next;
        i++;
    }
}
