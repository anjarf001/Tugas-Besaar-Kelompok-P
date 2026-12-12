#ifndef INTERFACE_H_INCLUDED
#define INTERFACE_H_INCLUDED
#include "MLL-02/header/penawaran.h"
#include "BST/header/transaksiBST.h"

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
#endif // INTERFACE_H_INCLUDED
