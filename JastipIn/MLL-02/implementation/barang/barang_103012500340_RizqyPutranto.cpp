#include "../../header/barang.h"
bool isEmptyBarang(ListBarang L) {
    return L.first == NULL;
}

void createListBarang(ListBarang &L) {
    L.first = NULL;
}

adrBarang createElmBarang(infotypeBarang x) {
    adrBarang P = new elmBarang;
    P->info = x;
    P->next = NULL;
    return P;
}

void dealokasiBarang(adrBarang &P) {
    delete P;
    P = NULL;
}

void insertFirstBarang(ListBarang &L, adrBarang P) {
    P->next = L.first;
    L.first = P;
}

void deleteFirstBarang(ListBarang &L, adrBarang &P) {
    P = NULL;
    if (isEmptyBarang(L)) {
        return;
    }
    P = L.first;
    L.first = P->next;                  // first geser ke elemen kedua
    P->next = NULL;                     // putus P dari list
}


adrBarang findBarang(ListBarang L, string id) {
    adrBarang P = L.first;
    while (P != NULL) {
        if (P->info.id == id) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}
