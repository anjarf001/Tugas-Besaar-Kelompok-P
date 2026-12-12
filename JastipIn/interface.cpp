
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
        cout<< "================================================"<< endl;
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
 