#include "../header/khusus.h"
#include "../../interface.h"

// Khusus 1: Transaksi Pembelian
// Urutan: pilih penyedia -> tampil barang yang TERSEDIA -> pilih barang -> input pembelian -> perbarui stok -> simpan transaksi (khusus2)
// Semua pengecekan dilakukan SEBELUM stok diubah, sehingga bila gagal stok dan BST dijamin tidak berubah (tidak ada transaksi setengah jadi)
void khusus1(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T) {
    // pertama: pilih penyedia
    printPenyedia(LP);
    string idP, idB;
    cout << "Pilih ID penyedia: ";
    cin >> idP;
    adrPenyedia P = findPenyedia(LP, idP);
    if (P == NULL) {
        cout << "Penyedia tidak ditemukan." << endl;
        return;
    }

    // kedua: hanya barang yang tersedia yang ditampilkan, lalu pilih
    cout << "Barang tersedia dari " << P->info.nama << ":" << endl;
    if (printBarangTersedia(LR, P) == 0) {
        return;
    }
    cout << "Pilih ID barang: ";
    cin >> idB;
    adrBarang B = findBarang(LB, idB);
    if (B == NULL) {
        cout << "GAGAL: Barang tidak ditemukan." << endl;
        return;
    }
    adrPenawaran R = findPenawaran(LR, P, B);
    if (R == NULL) {
        cout << "GAGAL: Penyedia tidak menawarkan barang tersebut." << endl;
        return;
    }
    if (R->info.status != "ready" || R->info.stok <= 0) {
        cout << "GAGAL: Barang tidak tersedia (status bukan ready atau stok kosong)." << endl;
        return;
    }

    // ketiga: data pembelian (jumlah diperiksa terhadap stok sebelum lanjut)
    int jumlah;
    cout << "Jumlah beli: ";
    cin >> jumlah;
    if (jumlah <= 0) {
        cout << "GAGAL: Jumlah barang harus lebih dari 0." << endl;
        return;
    }
    if (jumlah > R->info.stok) {
        cout << "GAGAL: Stok tidak mencukupi untuk jumlah yang diminta." << endl;
        return;
    }
    string nama, status;
    cout << "Nama pelanggan: ";
    cin.ignore();                                   // buang sisa Enter sebelum getline
    getline(cin, nama);                             // getline agar nama boleh berspasi
    cout << "Status pembayaran (lunas/belum): ";
    cin >> status;
    if (status != "lunas" && status != "belum") {
        cout << "GAGAL: Status pembayaran harus 'lunas' atau 'belum'." << endl;
        return;
    }

    // keempat: transaksi berhasil -> bentuk transaksi, perbarui stok, simpan
    infotypeTransaksi x;
    x.namaPelanggan = nama;
    x.idPenyedia = P->info.id;
    x.idBarang = B->info.id;
    x.jumlahBarang = jumlah;
    x.hargaSatuan = R->info.harga;                  // harga diambil dari penawaran
    x.totalHarga = jumlah * R->info.harga;
    x.statusBayar = status;

    kurangiStokPenawaran(R, jumlah);                // perbarui stok penawaran
    khusus2(T, x);                                  // simpan transaksi ke BST

    cout << endl << "--- Transaksi berhasil ---" << endl;
    cout << "Pelanggan : " << x.namaPelanggan << endl;
    cout << "Penyedia  : " << P->info.nama << endl;
    cout << "Barang    : " << B->info.namaBarang << endl;
    cout << "Jumlah    : " << x.jumlahBarang << " x Rp " << x.hargaSatuan << endl;
    cout << "Total     : Rp " << x.totalHarga << " (" << x.statusBayar << ")" << endl;
    cout << "Sisa stok : " << R->info.stok << " (" << R->info.status << ")" << endl;
}

// Khusus 2: Menyimpan transaksi ke BST berdasarkan harga satuan
// Penempatan node diatur oleh insertTransaksi pada ADT BST
void khusus2(TreeTransaksi &T, infotypeTransaksi x) {
    insertTransaksi(T.root, createNodeTransaksi(x));
}

// Khusus 3: Penyedia dengan pendapata terbanyak
// Dua tahap: pertama cari nilai pendapatan terbesar, kedua tampilkan semua
// penyedia yang pendapatannya sama dengan nilai itu (aman bila ada yang seri)
void khusus3(ListPenyedia &LP, ListBarang &, ListPenawaran &, TreeTransaksi &T) {
    int maks = 0;
    adrPenyedia P = LP.first;
    while (P != NULL) {
        int total = hitungPendapatanPenyedia(T.root, P->info.id);
        if (total > maks) {
            maks = total;
        }
        P = P->next;
    }
    if (maks == 0) {
        cout << "Belum ada transaksi, belum ada pendapatan." << endl;
        return;
    }
    cout << "Penyedia dengan pendapatan terbanyak:" << endl;
    P = LP.first;
    while (P != NULL) {
        int total = hitungPendapatanPenyedia(T.root, P->info.id);
        if (total == maks) {
            cout << " - " << P->info.nama << " (" << P->info.id << ", " << P->info.kota << ")"
                 << " | Pendapatan: Rp " << total
                 << " (sudah lunas: Rp " << hitungPendapatanLunas(T.root, P->info.id) << ")" << endl;
        }
        P = P->next;
    }
}


// Khusus 4 : Total transaksi aplikasi
void khusus4(ListPenyedia &, ListBarang &, ListPenawaran &, TreeTransaksi &T) {
    if (isEmptyTreeTransaksi(T)) {
        cout << "Belum ada transaksi." << endl;
        return;
    }
    int nilai = totalNilaiTransaksi(T.root);
    int lunas = totalNilaiLunas(T.root);
    cout << "Jumlah transaksi     : " << countNodeTransaksi(T.root) << endl;
    cout << "Total nilai transaksi: Rp " << nilai << endl;
    cout << "  - sudah lunas      : Rp " << lunas << endl;
    cout << "  - belum dibayar    : Rp " << (nilai - lunas) << endl;
}
