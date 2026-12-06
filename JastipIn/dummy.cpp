#include "dummy.h"

// PARENT: penyedia (DLL), 5 data
void dummyPenyedia(ListPenyedia &LP) {
    infotypePenyedia data[5] = {
        {"P01", "Rina Jastip",   "Tokyo"},
        {"P02", "Budi Titip",    "Seoul"},
        {"P03", "Sari Global",   "Singapura"},
        {"P04", "Dimas Trip",    "Bangkok"},
        {"P05", "Maya Express",  "Kuala Lumpur"}
    };

    for (int i = 0; i < 5; i++) {
        insertLastPenyedia(LP, createElmPenyedia(data[i]));
    }
}

// CHILD: barang (SLL), 5 data
void dummyBarang(ListBarang &LB) {
    infotypeBarang data[5] = {
        {"B01", "Matcha Kit Kat",    "Makanan"},
        {"B02", "Sunscreen Biore",   "Skincare"},
        {"B03", "Tas Lipat Uniqlo",  "Fashion"},
        {"B04", "Ramyeon Samyang",   "Makanan"},
        {"B05", "Cushion Laneige",   "Skincare"}
    };

    for (int i = 0; i < 5; i++) {
        insertLastBarang(LB, createElmBarang(data[i]));
    }
}

// RELASI: penawaran (DLL), 12 data
// Fungsi bantu: mencari penyedia dan barang dulu, relasi hanya dibuat bila keduanya ditemukan
void tambahPenawaranDummy(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, string idPenyedia, string idBarang, int harga, int stok, string status) {
    adrPenyedia pP = findPenyedia(LP, idPenyedia);
    adrBarang pB = findBarang(LB, idBarang);
    if (pP != NULL && pB != NULL) {
        infotypePenawaran x;
        x.harga = harga;
        x.stok = stok;
        x.status = status;
        insertLastPenawaran(LR, createElmPenawaran(x, pP, pB));
    }
}

// Sengaja ada status habis dan PO supaya barang tersebut engga muncul pada daftar barang yang bisa dibeli
void dummyPenawaran(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR) {
    tambahPenawaranDummy(LP, LB, LR, "P01", "B01",  45000, 20, "ready");
    tambahPenawaranDummy(LP, LB, LR, "P01", "B02",  95000, 10, "ready");
    tambahPenawaranDummy(LP, LB, LR, "P01", "B03", 250000,  0, "habis");
    tambahPenawaranDummy(LP, LB, LR, "P02", "B04",  18000, 50, "ready");
    tambahPenawaranDummy(LP, LB, LR, "P02", "B05", 320000,  5, "ready");
    tambahPenawaranDummy(LP, LB, LR, "P02", "B01",  48000,  0, "PO");
    tambahPenawaranDummy(LP, LB, LR, "P03", "B01",  42000, 15, "ready");
    tambahPenawaranDummy(LP, LB, LR, "P03", "B03", 230000,  8, "ready");
    tambahPenawaranDummy(LP, LB, LR, "P04", "B04",  16000, 30, "ready");
    tambahPenawaranDummy(LP, LB, LR, "P05", "B02",  90000, 12, "ready");
    tambahPenawaranDummy(LP, LB, LR, "P05", "B05", 310000,  6, "ready");
    tambahPenawaranDummy(LP, LB, LR, "P05", "B04",  20000, 25, "ready");
}

// BST: transaksi, 11 data 
// Urutan isi: pelanggan, id penyedia, id barang, jumlah, harga satuan, total harga, status bayar
// Data dimasukkan lewat prosesTransaksi (bukan insertTransaksi langsung)
// agar stok penawaran ikut berkurang. Harga satuan dan total pada array ditulis untuk kemudahan membaca, nilai yang tersimpan diambil dari 
// penawaran sehingga harus sama dengan data pada dummyPenawaran

void dummyTransaksi(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T) {
    infotypeTransaksi data[11] = {
        {"Andi",  "P01", "B01", 2,  45000,  90000, "lunas"},
        {"Bella", "P02", "B04", 5,  18000,  90000, "lunas"},
        {"Citra", "P02", "B05", 1, 320000, 320000, "belum"},
        {"Dewi",  "P03", "B03", 1, 230000, 230000, "lunas"},
        {"Eko",   "P01", "B02", 3,  95000, 285000, "belum"},
        {"Fajar", "P04", "B04", 4,  16000,  64000, "lunas"},
        {"Gita",  "P03", "B01", 2,  42000,  84000, "lunas"},
        {"Andi",  "P03", "B01", 3,  42000, 126000, "lunas"},
        {"Bella", "P04", "B04", 2,  16000,  32000, "belum"},
        {"Hana",  "P05", "B02", 2,  90000, 180000, "lunas"},
        {"Ivan",  "P05", "B05", 1, 310000, 310000, "belum"}
    };

    for (int i = 0; i < 11; i++) {
        adrPenyedia pP = findPenyedia(LP, data[i].idPenyedia);
        adrBarang pB = findBarang(LB, data[i].idBarang);
        adrPenawaran R = findPenawaran(LR, pP, pB);
        if (R != NULL && R->info.status == "ready" && data[i].jumlahBarang <= R->info.stok) {
            kurangiStokPenawaran(R, data[i].jumlahBarang);
            insertTransaksi(T.root, createNodeTransaksi(data[i]));
        }
    }
}
