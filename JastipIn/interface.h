#ifndef INTERFACE_H_INCLUDED
#define INTERFACE_H_INCLUDED
#include "MLL-02/header/penawaran.h"
#include "BST/header/transaksiBST.h"

// ini sama rizky
void menu(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. list penyedia, list barang, list penawaran, dan BST terdefinisi
   F.S. menu utama ditampilkan dan pilihan pengguna diproses */

void menuFiturUmum(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. list penyedia, list barang, list penawaran, dan BST terdefinisi
   F.S. menu fitur umum ditampilkan dan pilihan pengguna diproses */

void menuFiturUmumPenawaran(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. list penyedia, list barang, list penawaran, dan BST terdefinisi
   F.S. menu penawaran ditampilkan dan pilihan pengguna diproses */

void menuFiturUmumPenyedia(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. list penyedia, list barang, list penawaran, dan BST terdefinisi
   F.S. menu penyedia ditampilkan dan pilihan pengguna diproses */

   
//selanjutnya oleh anjar
void menuFiturUmumBarang(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. list penyedia, list barang, list penawaran, dan BST terdefinisi
   F.S. menu barang ditampilkan dan pilihan pengguna diproses */

void menuFiturUmumTransaksi(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. list penyedia, list barang, list penawaran, dan BST terdefinisi
   F.S. menu transaksi ditampilkan dan pilihan pengguna diproses */

void menuFiturKhusus(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. list penyedia, list barang, list penawaran, dan BST terdefinisi
   F.S. menu fitur khusus ditampilkan dan pilihan pengguna diproses */

void menuFiturBonus(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. list penyedia, list barang, list penawaran, dan BST terdefinisi
   F.S. menu fitur bonus ditampilkan dan pilihan pengguna diproses */
#endif // INTERFACE_H_INCLUDED
