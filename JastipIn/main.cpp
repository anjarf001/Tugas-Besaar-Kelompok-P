#include <iostream>
#include "interface.h"
#include "dummy.h"

using namespace std;

int main()
{
    ListPenyedia LP;
    ListBarang LB;
    ListPenawaran LR;
    TreeTransaksi T;

    createListPenyedia(LP);
    createListBarang(LB);
    createListPenawaran(LR);
    createTreeTransaksi(T);

    dummyPenyedia(LP);
    dummyBarang(LB);
    dummyPenawaran(LP, LB, LR);
    dummyTransaksi(LP, LB, LR, T);

    menu(LP, LB, LR, T);

    // bebaskan seluruh memori sebelum program berakhir
    // relasi dulu, baru penyedia dan barang yang ditunjuknya
    hapusSemuaPenawaran(LR);
    hapusSemuaPenyedia(LP);
    hapusSemuaBarang(LB);
    hapusSemuaTransaksi(T.root);

    return 0;
}
