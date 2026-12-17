
#include <cstdlib>
#include "interface.h"
#include "Khusus/header/khusus.h"
#include "Bonus/header/bonus.h"
 
// Menu Utama: menampilkan menu utama dan memproses pilihan pengguna
void menu(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T)
{
    system("cls");
    int pilih;
    do {
        system("cls");
        cout<< "================================================"<< endl;
        cout<< "||          JASTIP.IN - Jasa Titipan          ||"<< endl;
        cout<< "||           Tugas Besar Kelompok P           ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 1. Fitur umum                              ||"<< endl;
        cout<< "|| 2. Fitur khusus                            ||"<< endl;
        cout<< "|| 3. Fitur bonus                             ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 0. exit                                    ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "Pilih : "; cin>>pilih;
        if (cin.fail()) {                   // input bukan angka, atau input sudah habis (Ctrl+Z)
            if (cin.eof()) {
                pilih = 0;                  // input habis: keluar dari menu ini
            } else {
                pilih = -1;                 // bukan angka: dianggap pilihan tidak valid
            }
            cin.clear();                    // pulihkan cin agar bisa dipakai lagi
            cin.ignore(1000, '\n');         // buang sisa input yang salah
        }
        switch (pilih) {
            case 1:
                menuFiturUmum(LP, LB, LR, T);
                break;
            case 2:
                menuFiturKhusus(LP, LB, LR, T);
                break;
            case 3:
                menuFiturBonus(LP, LB, LR, T);
                break;
            case 0:
                cout << "Terima kasih telah menggunakan Jastip.in." << endl;
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
                system("pause");
        }
    } while (pilih != 0);
}
 

// Fitur Umum: menampilkan menu fitur umum
void menuFiturUmum(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T)
{
    int pilih;
    do {
        system("cls");
        cout<< "================================================"<< endl;
        cout<< "||                 FITUR UMUM                 ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 1. Penyedia   (parent)                     ||"<< endl;
        cout<< "|| 2. Barang     (child)                      ||"<< endl;
        cout<< "|| 3. Penawaran  (relasi)                     ||"<< endl;
        cout<< "|| 4. Transaksi  (BST)                        ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 0. kembali                                 ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "Pilih : "; cin>>pilih;
        if (cin.fail()) {                   // input bukan angka, atau input sudah habis (Ctrl+Z)
            if (cin.eof()) {
                pilih = 0;                  // input habis: keluar dari menu ini
            } else {
                pilih = -1;                 // bukan angka: dianggap pilihan tidak valid
            }
            cin.clear();                    // pulihkan cin agar bisa dipakai lagi
            cin.ignore(1000, '\n');         // buang sisa input yang salah
        }
        switch (pilih) {
            case 1:
                menuFiturUmumPenyedia(LP, LB, LR, T);
                break;
            case 2:
                menuFiturUmumBarang(LP, LB, LR, T);
                break;
            case 3:
                menuFiturUmumPenawaran(LP, LB, LR, T);
                break;
            case 4:
                menuFiturUmumTransaksi(LP, LB, LR, T);
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
                system("pause");
        }
    } while (pilih != 0);
}
 

// Penyedia (parent). ListBarang dan TreeTransaksi tidak dipakai
void menuFiturUmumPenyedia(ListPenyedia &LP, ListBarang &, ListPenawaran &LR, TreeTransaksi &)
{
    int pilih;
    do {
        system("cls");
        cout<< "================================================"<< endl;
        cout<< "||                  PENYEDIA                  ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 1. Tampil semua penyedia                   ||"<< endl;
        cout<< "|| 2. Tambah penyedia                         ||"<< endl;
        cout<< "|| 3. Hapus penyedia                          ||"<< endl;
        cout<< "|| 4. Lihat barang yang ditawarkan            ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 0. kembali                                 ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "Pilih : "; cin>>pilih;
        if (cin.fail()) {                   // input bukan angka, atau input sudah habis (Ctrl+Z)
            if (cin.eof()) {
                pilih = 0;                  // input habis: keluar dari menu ini
            } else {
                pilih = -1;                 // bukan angka: dianggap pilihan tidak valid
            }
            cin.clear();                    // pulihkan cin agar bisa dipakai lagi
            cin.ignore(1000, '\n');         // buang sisa input yang salah
        }
        switch (pilih) {
            case 1: {
                printPenyedia(LP);
                break;
            }
            case 2: {
                infotypePenyedia x;
                cout << "ID penyedia: ";
                cin >> x.id;
                if (findPenyedia(LP, x.id) != NULL) {
                    cout << "ID sudah dipakai." << endl;
                } else {
                    cout << "Nama: ";
                    cin.ignore();                   // buang sisa Enter sebelum getline
                    getline(cin, x.nama);           // getline agar nama boleh berspasi
                    cout << "Kota: ";
                    getline(cin, x.kota);
                    insertLastPenyedia(LP, createElmPenyedia(x));
                    cout << "Penyedia berhasil ditambahkan." << endl;
                }
                break;
            }
            case 3: {
                printPenyedia(LP);
                string id;
                cout << "ID penyedia yang dihapus: ";
                cin >> id;
                adrPenyedia P = findPenyedia(LP, id);
                if (P == NULL) {
                    cout << "Penyedia tidak ditemukan." << endl;
                } else {
                    cout << "Penyedia " << P->info.nama << " memiliki " << countBarangPenyedia(LR, P)
                         << " penawaran yang ikut terhapus." << endl;
                    char yakin;
                    cout << "Yakin menghapus? (y/n): ";
                    cin >> yakin;
                    if (yakin == 'y' || yakin == 'Y') {
                        hapusPenyediaMLL(LP, LR, id);
                        cout << "Penyedia dan seluruh penawarannya berhasil dihapus." << endl;
                    } else {
                        cout << "Dibatalkan." << endl;
                    }
                }
                break;
            }
            case 4: {
                printPenyedia(LP);
                string id;
                cout << "ID penyedia: ";
                cin >> id;
                adrPenyedia P = findPenyedia(LP, id);
                if (P == NULL) {
                    cout << "Penyedia tidak ditemukan." << endl;
                } else {
                    cout << P->info.nama << " menawarkan:" << endl;
                    printBarangDariPenyedia(LR, P);
                }
                break;
            }
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
        if (pilih != 0) {
            system("pause");
        }
    } while (pilih != 0);
}
 

// Barang (child). ListPenyedia dan TreeTransaksi tidak dipakai
void menuFiturUmumBarang(ListPenyedia &, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &)
{
    int pilih;
    do {
        system("cls");
        cout<< "===========================================  ====="<< endl;
        cout<< "||                   BARANG                   ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 1. Tampil semua barang                     ||"<< endl;
        cout<< "|| 2. Tambah barang                           ||"<< endl;
        cout<< "|| 3. Hapus barang                            ||"<< endl;
        cout<< "|| 4. Lihat penyedia yang menawarkan          ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 0. kembali                                 ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "Pilih : "; cin>>pilih;
        if (cin.fail()) {                   // input bukan angka, atau input sudah habis (Ctrl+Z)
            if (cin.eof()) {
                pilih = 0;                  // input habis: keluar dari menu ini
            } else {
                pilih = -1;                 // bukan angka: dianggap pilihan tidak valid
            }
            cin.clear();                    // pulihkan cin agar bisa dipakai lagi
            cin.ignore(1000, '\n');         // buang sisa input yang salah
        }
        switch (pilih) {
            case 1: {
                printBarang(LB);
                break;
            }
            case 2: {
                infotypeBarang x;
                cout << "ID barang: ";
                cin >> x.id;
                if (findBarang(LB, x.id) != NULL) {
                    cout << "ID sudah dipakai." << endl;
                } else {
                    cout << "Nama barang: ";
                    cin.ignore();
                    getline(cin, x.namaBarang);
                    cout << "Kategori: ";
                    getline(cin, x.kategori);
                    insertLastBarang(LB, createElmBarang(x));
                    cout << "Barang berhasil ditambahkan." << endl;
                }
                break;
            }
            case 3: {
                printBarang(LB);
                string id;
                cout << "ID barang yang dihapus: ";
                cin >> id;
                adrBarang B = findBarang(LB, id);
                if (B == NULL) {
                    cout << "Barang tidak ditemukan." << endl;
                } else {
                    cout << "Barang " << B->info.namaBarang << " ditawarkan oleh "
                         << countPenyediaBarang(LR, B) << " penyedia, penawarannya ikut terhapus." << endl;
                    char yakin;
                    cout << "Yakin menghapus? (y/n): ";
                    cin >> yakin;
                    if (yakin == 'y' || yakin == 'Y') {
                        hapusBarangMLL(LB, LR, id);
                        cout << "Barang dan seluruh penawarannya berhasil dihapus." << endl;
                    } else {
                        cout << "Dibatalkan." << endl;
                    }
                }
                break;
            }
            case 4: {
                printBarang(LB);
                string id;
                cout << "ID barang: ";
                cin >> id;
                adrBarang B = findBarang(LB, id);
                if (B == NULL) {
                    cout << "Barang tidak ditemukan." << endl;
                } else {
                    cout << B->info.namaBarang << " ditawarkan oleh:" << endl;
                    printPenyediaDariBarang(LR, B);
                }
                break;
            }
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
        if (pilih != 0) {
            system("pause");
        }
    } while (pilih != 0);
}
 
void menuFiturUmumTransaksi(ListPenyedia &, ListBarang &, ListPenawaran &, TreeTransaksi &T)
{
    int pilih;
    do {
        system("cls");
        cout<< "================================================"<< endl;
        cout<< "||              TRANSAKSI (BST)               ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 1. Tampil semua transaksi                  ||"<< endl;
        cout<< "|| 2. Cari berdasarkan harga satuan           ||"<< endl;
        cout<< "|| 3. Hapus berdasarkan harga satuan          ||"<< endl;
        cout<< "|| 4. Info tree transaksi                     ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 0. kembali                                 ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "Pilih : "; cin>>pilih;
        if (cin.fail()) {                   // input bukan angka, atau input sudah habis (Ctrl+Z)
            if (cin.eof()) {
                pilih = 0;                  // input habis: keluar dari menu ini
            } else {
                pilih = -1;                 // bukan angka: dianggap pilihan tidak valid
            }
            cin.clear();                    // pulihkan cin agar bisa dipakai lagi
            cin.ignore(1000, '\n');         // buang sisa input yang salah
        }
        switch (pilih) {
            case 1: {
                if (isEmptyTreeTransaksi(T)) {
                    cout << "Data transaksi kosong." << endl;
                    break;
                }
                int j;
                cout << "1. In-order (Terkecil -> Terbesar)" << endl; 
                cout << "2. Pre-order(Akar dulu/Atas -> Bawah)"<< endl;  
                cout << "3. Post-order(Anak dulu/Bawah -> Atas)"<< endl;
                cout << "Pilih : ";
                cin >> j;
                if (j == 2) {
                    preOrderTransaksi(T.root);
                } else if (j == 3) {
                    postOrderTransaksi(T.root);
                } else {
                    inOrderTransaksi(T.root);
                }
                break;
            }
            case 2: {
                int h;
                cout << "Harga satuan yang dicari: ";
                cin >> h;
                if (printTransaksiHarga(T.root, h) == 0) {
                    cout << "Transaksi tidak ditemukan." << endl;
                }
                break;
            }
            case 3: {
                int h;
                cout << "Harga satuan yang dihapus: ";
                cin >> h;
                adrTransaksi N = findTransaksi(T.root, h);
                if (N == NULL) {
                    cout << "Transaksi tidak ditemukan." << endl;
                    break;
                }
                cout << "Transaksi yang akan dihapus:" << endl;
                printInfoTransaksi(N->info);
                char yakin;
                cout << "Yakin menghapus? (y/n): ";
                cin >> yakin;
                if (yakin == 'y' || yakin == 'Y') {
                    deleteTransaksi(T.root, h);
                    cout << "Transaksi berhasil dihapus." << endl;
                } else {
                    cout << "Dibatalkan." << endl;
                }
                break;
            }
            case 4: {
                if (isEmptyTreeTransaksi(T)) {
                    cout << "Data transaksi kosong." << endl;
                    break;
                }
                cout << "Jumlah transaksi : " << countNodeTransaksi(T.root) << endl;
                cout << "Tinggi tree      : " << heightTransaksi(T.root) << endl;
                cout << "Harga terkecil   : Rp " << findMinTransaksi(T.root)->info.hargaSatuan << endl;
                cout << "Harga terbesar   : Rp " << findMaxTransaksi(T.root)->info.hargaSatuan << endl;
                break;
            }
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
        if (pilih != 0) {
            system("pause");
        }
    } while (pilih != 0);
}

void menuFiturKhusus(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T)
{
    int pilih;
    do {
        system("cls");
        cout<< "================================================"<< endl;
        cout<< "||                FITUR KHUSUS                ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 1. Transaksi pembelian                     ||"<< endl;
        cout<< "|| 2. Penyedia dengan pendapatan terbanyak    ||"<< endl;
        cout<< "|| 3. Total transaksi aplikasi                ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 0. kembali                                 ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "Pilih : "; cin>>pilih;
        if (cin.fail()) {                   // input bukan angka, atau input sudah habis (Ctrl+Z)
            if (cin.eof()) {
                pilih = 0;                  // input habis: keluar dari menu ini
            } else {
                pilih = -1;                 // bukan angka: dianggap pilihan tidak valid
            }
            cin.clear();                    // pulihkan cin agar bisa dipakai lagi
            cin.ignore(1000, '\n');         // buang sisa input yang salah
        }
        switch (pilih) {
            case 1:
                khusus1(LP, LB, LR, T);
                break;
            case 2:
                khusus3(LP, LB, LR, T);
                break;
            case 3:
                khusus4(LP, LB, LR, T);
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
        if (pilih != 0) {
            system("pause");
        }
    } while (pilih != 0);
}

void menuFiturBonus(ListPenyedia &, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T)
{
    int pilih;
    do {
        system("cls");
        cout<< "================================================"<< endl;
        cout<< "||                FITUR BONUS                 ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 1. Barang dengan penjualan terbanyak       ||"<< endl;
        cout<< "|| 2. Penyedia termurah untuk suatu barang    ||"<< endl;
        cout<< "|| 3. Riwayat transaksi pelanggan             ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 0. kembali                                 ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "Pilih : "; cin>>pilih;
        if (cin.fail()) {                   // input bukan angka, atau input sudah habis (Ctrl+Z)
            if (cin.eof()) {
                pilih = 0;                  // input habis: keluar dari menu ini
            } else {
                pilih = -1;                 // bukan angka: dianggap pilihan tidak valid
            }
            cin.clear();                    // pulihkan cin agar bisa dipakai lagi
            cin.ignore(1000, '\n');         // buang sisa input yang salah
        }
        switch (pilih) {
            case 1:
                printBarangTerlaris(LB, T);
                break;
            case 2: {
                printBarang(LB);
                string id;
                cout << "ID barang: ";
                cin >> id;
                printPenyediaTermurah(LB, LR, id);
                break;
            }
            case 3: {
                string nama;
                cout << "Nama pelanggan: ";
                cin.ignore();
                getline(cin, nama);
                printRiwayatPelanggan(T, nama);
                break;
            }
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
        if (pilih != 0) {
            system("pause");
        }
    } while (pilih != 0);
}

void menuFiturUmumPenawaran(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &)
{
    int pilih;
    do {
        system("cls");
        cout<< "================================================"<< endl;
        cout<< "||                 PENAWARAN                  ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 1. Tampil semua penawaran                  ||"<< endl;
        cout<< "|| 2. Tampil penyedia beserta barangnya       ||"<< endl;
        cout<< "|| 3. Tambah penawaran                        ||"<< endl;
        cout<< "|| 4. Hapus penawaran                         ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "|| 0. kembali                                 ||"<< endl;
        cout<< "================================================"<< endl;
        cout<< "Pilih : "; cin>>pilih;
        if (cin.fail()) {                   // input bukan angka, atau input sudah habis (Ctrl+Z)
            if (cin.eof()) {
                pilih = 0;                  // input habis: keluar dari menu ini
            } else {
                pilih = -1;                 // bukan angka: dianggap pilihan tidak valid
            }
            cin.clear();                    // pulihkan cin agar bisa dipakai lagi
            cin.ignore(1000, '\n');         // buang sisa input yang salah
        }
        switch (pilih) {
            case 1: {
                printPenawaran(LR);
                break;
            }
            case 2: {
                printSemuaPenyediaBeserta(LP, LR);
                break;
            }
            case 3: {
                printPenyedia(LP);
                string idP, idB;
                cout << "ID penyedia: ";
                cin >> idP;
                adrPenyedia P = findPenyedia(LP, idP);
                if (P == NULL) {
                    cout << "Penyedia tidak ditemukan." << endl;
                    break;
                }
                printBarang(LB);
                cout << "ID barang: ";
                cin >> idB;
                adrBarang B = findBarang(LB, idB);
                if (B == NULL) {
                    cout << "Barang tidak ditemukan." << endl;
                    break;
                }
                if (findPenawaran(LR, P, B) != NULL) {
                    cout << "Penyedia ini sudah menawarkan barang tersebut." << endl;
                    break;
                }
                infotypePenawaran x;
                cout << "Harga: ";
                cin >> x.harga;
                cout << "Stok: ";
                cin >> x.stok;
                cout << "Status (ready/habis/PO): ";
                cin >> x.status;
                if (x.status != "ready" && x.status != "habis" && x.status != "PO") {
                    cout << "Status harus 'ready', 'habis', atau 'PO'." << endl;
                    break;
                }
                if (x.harga <= 0 || x.stok < 0) {
                    cout << "Harga harus lebih dari 0 dan stok tidak boleh negatif." << endl;
                    break;
                }
                // jaga konsistensi stok dan status
                if (x.status == "ready" && x.stok == 0) {
                    x.status = "habis";
                    cout << "Stok 0, status otomatis diubah menjadi 'habis'." << endl;
                } else if (x.status == "habis" && x.stok != 0) {
                    x.stok = 0;
                    cout << "Status 'habis', stok otomatis diubah menjadi 0." << endl;
                }
                hubungkanPenawaran(LP, LB, LR, idP, idB, x);
                cout << "Penawaran berhasil ditambahkan." << endl;
                break;
            }
            case 4: {
                printPenawaran(LR);
                string idP, idB;
                cout << "ID penyedia: ";
                cin >> idP;
                cout << "ID barang: ";
                cin >> idB;
                if (hapusPenawaran(LR, idP, idB)) {
                    cout << "Penawaran berhasil dihapus." << endl;
                } else {
                    cout << "Penawaran tidak ditemukan." << endl;
                }
                break;
            }
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
        if (pilih != 0) {
            system("pause");
        }
    } while (pilih != 0);
}