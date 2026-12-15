#include "../../header/penyedia.h"

// Inisialisasi DLL penyedia kosong (first dan last = NULL)
void createListPenyedia(ListPenyedia &L){
    L.first = NULL;
    L.last = NULL;
}

// Cek list kosong: bernilai true jika first dan last sama sama NULL
bool isEmptyPenyedia(ListPenyedia L){
    return L.first == NULL && L.last == NULL;
}

// Alokasi elemen penyedia baru dengan pointer next & prev masih NULL
adrPenyedia createElmPenyedia(infotypePenyedia x){
    adrPenyedia P = new elmPenyedia;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

// Bebaskan memori elemen P dan set NULL agar tidak jadi dangling pointer(data pointer yang menunjuk ke memori yang sudah dibebaskan)
void dealokasiPenyedia(adrPenyedia &P){
    delete P;
    P = NULL;
}

// DLL Insert First: kosong -> first = last = P; isi -> sambung 2 arah (next & prev) lalu geser first
void insertFirstPenyedia(ListPenyedia &L, adrPenyedia P){
    if (isEmptyPenyedia(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;      // P menunjuk ke elemen pertama lama
        L.first->prev = P;      // elemen pertama lama menunjuk balik ke P
        L.first = P;            // P resmi menjadi elemen pertama
    }
}

// DLL Delete First: tangani 3 kasus (kosong, 1 elemen -> NULL semua, banyak -> geser first & putus prev)
void deleteFirstPenyedia(ListPenyedia &L, adrPenyedia &P){
    P = NULL;
    if (isEmptyPenyedia(L)) {
        return;
    }
    P = L.first;
    if (L.first == L.last) {            // hanya satu elemen
        L.first = NULL;
        L.last = NULL;
    } else {
        L.first = P->next;              // elemen kedua jadi first
        L.first->prev = NULL;           // first tidak punya elemen sebelumnya
        P->next = NULL;                 // putus P dari list
    }
    
}

// Traversal DLL dari first sampai NULL untuk menampilkan seluruh penyedia
void printPenyedia(ListPenyedia L){
    if (isEmptyPenyedia(L)) {
        cout << "Data penyedia kosong." << endl;
        return;
    }
    adrPenyedia P = L.first;
    int i = 1;
    while (P != NULL) {
        cout << i << ". ID: " << P->info.id
             << " | Nama: " << P->info.nama
             << " | Kota: " << P->info.kota << endl;
        P = P->next;
        i++;
    }
}

// Pencarian linear penyedia berdasarkan ID; kembalikan alamatnya atau NULL jika tidak ketemu
adrPenyedia findPenyedia(ListPenyedia L, string id){
    adrPenyedia P = L.first;
    while (P != NULL) {
        if (P->info.id == id) {
            return P;
        }
        P = P->next;                    // lanjut ke elemen berikutnya
    }
    return NULL;

}

// Bersihkan seluruh list penyedia: hapus dari depan berulang ulang lalu dealokasi memori
void hapusSemuaPenyedia(ListPenyedia &L){
    adrPenyedia P;
    while (!isEmptyPenyedia(L)) {
        deleteFirstPenyedia(L, P);
        dealokasiPenyedia(P);
    }
}