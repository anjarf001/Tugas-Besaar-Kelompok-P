#include "../../header/penawaran.h"

// BAGIAN 1 : PRIMITIF LIST PENAWARAN (Doubly Linked List)
// Cara kerjanya sama persis dengan list penyedia (sama-sama DLL)

// Membuat list kosong
void createListPenawaran(ListPenawaran &L){
    L.first = NULL;
    L.last = NULL;
}

// List kosong bila first dan last sama-sama NULL
bool isEmptyPenawaran(ListPenawaran L){
    return L.first == NULL && L.last == NULL;
}

// Alokasi elemen baru. Selain info, elemen relasi menyimpan pointer ke
// parent (P) dan child (B) -- inilah "sambungan" antar dua list yang terpisah
adrPenawaran createElmPenawaran(infotypePenawaran x, adrPenyedia P, adrBarang B){
    adrPenawaran R = new elmPenawaran;
    R->info = x;
    R->next = NULL;
    R->prev = NULL;
    R->penyedia = P;
    R->barang = B;
    return R;
}

// Dealokasi: hanya menghapus elemen relasi, penyedia dan barang TIDAK ikut terhapus
void dealokasiPenawaran(adrPenawaran &P){
    delete P;
    P = NULL;
}

adrPenawaran findPenawaran(ListPenawaran L, adrPenyedia P, adrBarang B){
    adrPenawaran R = L.first;
    while (R != NULL) {
        if (R->penyedia == P && R->barang == B) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

// INSERT FIRST: sisip di awal (list kosong -> first = last = P)
void insertFirstPenawaran(ListPenawaran &L, adrPenawaran P){
    if (isEmptyPenawaran(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

// INSERT AFTER: sisip P setelah Prec (bila Prec elemen terakhir = insertLast)
void insertAfterPenawaran(ListPenawaran &L, adrPenawaran Prec, adrPenawaran P){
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

// INSERT LAST: sisip di akhir, memakai pointer last (tanpa menelusuri list)
void insertLastPenawaran(ListPenawaran &L, adrPenawaran P){
    if (isEmptyPenawaran(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

// DELETE FIRST: lepas elemen pertama (kasus: kosong / satu elemen / banyak)
void deleteFirstPenawaran(ListPenawaran &L, adrPenawaran &P){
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

// DELETE LAST: lepas elemen terakhir (kasus: kosong / satu elemen / banyak)
void deleteLastPenawaran(ListPenawaran &L, adrPenawaran &P){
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

// DELETE AFTER: lepas elemen tepat setelah Prec
void deleteAfterPenawaran(ListPenawaran &L, adrPenawaran Prec, adrPenawaran &P){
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


void deleteElmPenawaran(ListPenawaran &L, adrPenawaran Q, adrPenawaran &P){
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

// PRINT: tampilkan seluruh penawaran dengan nama penyedia dan nama barang
void printPenawaran(ListPenawaran L){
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

// HUBUNGKAN: membuat penawaran baru antara penyedia dan barang
// Langkah: (1) cari parent, (2) cari child, (3) pastikan belum pernah
//          dihubungkan (tidak boleh ganda), (4) buat elemen relasi lalu sisip

bool hubungkanPenawaran(ListPenyedia LP, ListBarang LB, ListPenawaran &LR,
                        string idPenyedia, string idBarang, infotypePenawaran x){
    adrPenyedia P = findPenyedia(LP, idPenyedia);
    adrBarang B = findBarang(LB, idBarang);
    if (P == NULL || B == NULL) {
        return false;                           // parent atau child tidak ada
    }
    if (findPenawaran(LR, P, B) != NULL) {
        return false;                           // pasangan ini sudah ada
    }
    insertLastPenawaran(LR, createElmPenawaran(x, P, B));
    return true;
}

// HAPUS PENAWARAN: cari pasangan (id penyedia, id barang) lalu lepas
// Karena list relasi hanya menyimpan pointer, pencocokan memakai id
// yang ada di dalam penyedia dan barang yang ditunjuk
bool hapusPenawaran(ListPenawaran &LR, string idPenyedia, string idBarang){
    adrPenawaran R = LR.first;
    while (R != NULL) {
        if (R->penyedia->info.id == idPenyedia && R->barang->info.id == idBarang) {
            adrPenawaran X;
            deleteElmPenawaran(LR, R, X);
            dealokasiPenawaran(X);
            return true;
        }
        R = R->next;
    }
    return false;
}

// HAPUS PENYEDIA (CASCADE): parent dihapus -> relasinya harus ikut dihapus.
// Kalau tidak, elemen penawaran akan menunjuk ke penyedia yang sudah
// tidak ada (dangling pointer) dan program bisa crash.
bool hapusPenyediaMLL(ListPenyedia &LP, ListPenawaran &LR, string idPenyedia){
    adrPenyedia P = findPenyedia(LP, idPenyedia);
    if (P == NULL) {
        return false;
    }
    // 1. hapus semua penawaran milik P
    adrPenawaran R = LR.first;
    while (R != NULL) {
        adrPenawaran nextR = R->next;           // simpan dulu, R akan dihapus
        if (R->penyedia == P) {
            adrPenawaran X;
            deleteElmPenawaran(LR, R, X);
            dealokasiPenawaran(X);
        }
        R = nextR;
    }
    // 2. hapus P dari list penyedia (DLL, predecessor lewat prev)
    adrPenyedia Y;
    if (P == LP.first) {
        deleteFirstPenyedia(LP, Y);
    } else if (P == LP.last) {
        deleteLastPenyedia(LP, Y);
    } else {
        deleteAfterPenyedia(LP, P->prev, Y);
    }
    dealokasiPenyedia(Y);
    return true;
}

// HAPUS BARANG (CASCADE): sama seperti hapus penyedia, tetapi child
// Barang memakai SLL sehingga predecessor dicari dengan menelusuri list
bool hapusBarangMLL(ListBarang &LB, ListPenawaran &LR, string idBarang){
     adrBarang B = findBarang(LB, idBarang);
    if (B == NULL) {
        return false;
    }
    // 1. hapus semua penawaran yang memuat B
    adrPenawaran R = LR.first;
    while (R != NULL) {
        adrPenawaran nextR = R->next;
        if (R->barang == B) {
            adrPenawaran X;
            deleteElmPenawaran(LR, R, X);
            dealokasiPenawaran(X);
        }
        R = nextR;
    }
    // 2. hapus B dari list barang (SLL, cari predecessor dulu)
    adrBarang Y;
    if (B == LB.first) {
        deleteFirstBarang(LB, Y);
    } else {
        adrBarang Q = LB.first;
        while (Q->next != B) {
            Q = Q->next;
        }
        deleteAfterBarang(LB, Q, Y);
    }
    dealokasiBarang(Y);
    return true;
}

// COUNT: hitung berapa penawaran yang menunjuk penyedia P
int countBarangPenyedia(ListPenawaran LR, adrPenyedia P){
    int n = 0;
    adrPenawaran R = LR.first;
    while (R != NULL) {
        if (R->penyedia == P) {
            n++;
        }
        R = R->next;
    }
    return n;
}

// COUNT: hitung berapa penawaran yang menunjuk barang B
int countPenyediaBarang(ListPenawaran LR, adrBarang B){
    int n = 0;
    adrPenawaran R = LR.first;
    while (R != NULL) {
        if (R->barang == B) {
            n++;
        }
        R = R->next;
    }
    return n;
}

// PRINT barang milik satu penyedia: telusuri relasi, ambil yang parent-nya P
void printBarangDariPenyedia(ListPenawaran LR, adrPenyedia P){
    int i = 0;
    adrPenawaran R = LR.first;
    while (R != NULL) {
        if (R->penyedia == P) {
            i++;
            cout << "   " << i << ". " << R->barang->info.namaBarang
                 << " [" << R->barang->info.kategori << "]"
                 << " | Harga: " << R->info.harga
                 << " | Stok: " << R->info.stok
                 << " | Status: " << R->info.status << endl;
        }
        R = R->next;
    }
    if (i == 0) {
        cout << "   (belum ada barang yang ditawarkan)" << endl;
    }
}

// PRINT penyedia dari satu barang: telusuri relasi, ambil yang child-nya B
void printPenyediaDariBarang(ListPenawaran LR, adrBarang B){
    int i = 0;
    adrPenawaran R = LR.first;
    while (R != NULL) {
        if (R->barang == B) {
            i++;
            cout << "   " << i << ". " << R->penyedia->info.nama
                 << " (" << R->penyedia->info.kota << ")"
                 << " | Harga: " << R->info.harga
                 << " | Stok: " << R->info.stok
                 << " | Status: " << R->info.status << endl;
        }
        R = R->next;
    }
    if (i == 0) {
        cout << "   (belum ada penyedia yang menawarkan barang ini)" << endl;
    }
}

// PRINT SEMUA: untuk tiap penyedia (parent), tampilkan barangnya (child)
void printSemuaPenyediaBeserta(ListPenyedia LP, ListPenawaran LR){
    if (isEmptyPenyedia(LP)) {
        cout << "Data penyedia kosong." << endl;
        return;
    }
    adrPenyedia P = LP.first;
    while (P != NULL) {
        cout << P->info.id << " | " << P->info.nama << " | " << P->info.kota
             << " (" << countBarangPenyedia(LR, P) << " barang)" << endl;
        printBarangDariPenyedia(LR, P);
        P = P->next;
    }
}

// PEMBERSIHAN MEMORI
// HAPUS SEMUA: lepas elemen pertama berulang-ulang sampai list kosong
// Hanya elemen relasi yang dihapus, penyedia dan barang tidak tersentuh
void hapusSemuaPenawaran(ListPenawaran &L){
    adrPenawaran P;
    while (!isEmptyPenawaran(L)) {
        deleteFirstPenawaran(L, P);
        dealokasiPenawaran(P);
    }
}


// Ketersediaan & Stok
// Menampilkan hanya barang yang BOLEH dibeli: status "ready" dan stok > 0
// Mengembalikan jumlah yang tampil, agar pemanggil tahu ada pilihan atau tidak
int printBarangTersedia(ListPenawaran LR, adrPenyedia P) {
    int n = 0;
    adrPenawaran R = LR.first;
    while (R != NULL) {
        if (R->penyedia == P && R->info.status == "ready" && R->info.stok > 0) {
            n++;
            cout << "   " << n << ". [" << R->barang->info.id << "] "
                 << R->barang->info.namaBarang
                 << " | Harga: " << R->info.harga
                 << " | Stok: " << R->info.stok << endl;
        }
        R = R->next;
    }
    if (n == 0) {
        cout << "   (tidak ada barang tersedia)" << endl;
    }
    return n;
}

// Mengurangi stok setelah pembelian berhasil. Bila stok habis, status ikut berubah
// Pengecekan (tersedia, jumlah <= stok) dilakukan oleh pemanggil sebelum fungsi ini
void kurangiStokPenawaran(adrPenawaran R, int jumlah) {
    R->info.stok = R->info.stok - jumlah;
    if (R->info.stok == 0) {
        R->info.status = "habis";
    }
}