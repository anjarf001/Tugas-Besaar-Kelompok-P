#ifndef DUMMY_H_INCLUDED
#define DUMMY_H_INCLUDED

#include "MLL-02/header/penawaran.h"
#include "BST/header/transaksiBST.h"   

void dummyPenyedia(ListPenyedia &LP);
/* I.S. LP terdefinisi dan kosong
   F.S. LP berisi minimal 5 data penyedia */

void dummyBarang(ListBarang &LB);
/* I.S. LB terdefinisi dan kosong
   F.S. LB berisi minimal 5 data barang */

void dummyPenawaran(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR);
/* I.S. LP berisi 5 penyedia, LB berisi 5 barang, dan LR terdefinisi dan kosong
   F.S. LR berisi minimal 10 relasi penawaran antara penyedia dan barang
        (dengan beragam harga, stok, dan status ready/habis/PO) */

void dummyTransaksi(ListPenyedia &LP, ListBarang &LB, ListPenawaran &LR, TreeTransaksi &T);
/* I.S. LP, LB, dan LR sudah berisi data dummy, T terdefinisi dan kosong
   F.S. T berisi minimal 10 data transaksi (termasuk harga satuan kembar),
        dan stok penawaran ikut berkurang sesuai jumlah yang dibeli */

#endif // DUMMY_H_INCLUDED
