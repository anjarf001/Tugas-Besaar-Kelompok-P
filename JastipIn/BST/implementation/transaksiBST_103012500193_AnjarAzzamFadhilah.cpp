#include "../../BST/header/transaksiBST.h"
#include <cmath>
#include <stdexcept>


void createTreeTransaksi(TreeTransaksi &T){
    T.root = NULL;
}     // inisialisasi tree baru dalam keadaan kosong (root = NULL)


bool isEmptyTreeTransaksi(TreeTransaksi T){
    return T.root == NULL;
}   // Mengecek apakah tree masih kosong (mengembalikan true jika root == NULL)


adrTransaksi createNodeTransaksi(infotypeTransaksi x){
    adrTransaksi P = new nodeTransaksi;
    P->info = x;
    P->left = NULL;
    P->right = NULL;
    return P;
}      // Alokasi memori untuk membuat satu node transaksi baru beserta datanya (left & right = NULL)


void dealokasiTransaksi(adrTransaksi &P){
    delete P;
    P = NULL;
}       // menghapus memori node yang sudah tidak terpakai agar tidak terjadi memory leak

//insert
void insertTransaksi(adrTransaksi &root, adrTransaksi P){
    if (root == NULL) {
        root = P;
    } else if (P->info.hargaSatuan < root->info.hargaSatuan) {
        insertTransaksi(root->left, P);
    } else {
        insertTransaksi(root->right, P);   // sama atau lebih besar -> kanan
    }
}

// search
adrTransaksi findTransaksi(adrTransaksi root, int hargaSatuan){
    if (root == NULL || root->info.hargaSatuan == hargaSatuan) {
        return root;
    }
    if (hargaSatuan < root->info.hargaSatuan) {
        return findTransaksi(root->left, hargaSatuan);
    }
    return findTransaksi(root->right, hargaSatuan);
}    // Mencari node transaksi berdasarkan key hargaSatuan (lebih cepat karena membagi ruang pencarian)


adrTransaksi findMinTransaksi(adrTransaksi root){
    if (root == NULL) {
        return NULL;
    }
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}      // Mencari transaksi dengan hargaSatuan termurah (menelusuri cabang paling kiri)


adrTransaksi findMaxTransaksi(adrTransaksi root){
    if (root == NULL) {
        return NULL;
    }
    while (root->right != NULL) {
        root = root->right;
    }
    return root;
}      // Mencari transaksi dengan hargaSatuan termahal (menelusuri cabang paling kanan)



// delete
void deleteTransaksi(adrTransaksi &root, int hargaSatuan){
    if (root == NULL) {
        return;                                     // data tidak ditemukan
    }
    if (hargaSatuan < root->info.hargaSatuan) {
        deleteTransaksi(root->left, hargaSatuan);
    } else if (hargaSatuan > root->info.hargaSatuan) {
        deleteTransaksi(root->right, hargaSatuan);
    } else {
        // node yang dicari sudah ditemukan (root)
        if (root->left == NULL && root->right == NULL) {
            dealokasiTransaksi(root);               // kasus 1: daun
        } else if (root->left == NULL) {
            adrTransaksi temp = root;               // kasus 2: hanya anak kanan
            root = root->right;
            dealokasiTransaksi(temp);
        } else if (root->right == NULL) {
            adrTransaksi temp = root;               // kasus 2: hanya anak kiri
            root = root->left;
            dealokasiTransaksi(temp);
        } else {
            // kasus 3: dua anak
            adrTransaksi succ = findMinTransaksi(root->right);
            root->info = succ->info;                // salin data successor ke node ini
            deleteTransaksi(root->right, succ->info.hargaSatuan); // hapus successor lama
        }
    }
}

