#include "../../BST/header/transaksiBST.h"
#include <cmath>
#include <stdexcept>

// inisialisasi tree baru dalam keadaan kosong (root = NULL)
void createTreeTransaksi(TreeTransaksi &T){
    T.root = NULL;
}     

// cek apakah tree masih kosong (true jika root == NULL)
bool isEmptyTreeTransaksi(TreeTransaksi T){
    return T.root == NULL;
}   

// alokasi node transaksi baru di heap (left dan right awal = NULL)
adrTransaksi createNodeTransaksi(infotypeTransaksi x){
    adrTransaksi P = new nodeTransaksi;
    P->info = x;
    P->left = NULL;
    P->right = NULL;
    return P;
}      

 // menghapus memori node yang sudah tidak terpakai agar tidak terjadi memory leak
void dealokasiTransaksi(adrTransaksi &P){
    delete P;
    P = NULL;
}      

// BST Insert rekursif (key: hargaSatuan): lebih kecil -> kiri, sama/lebih besar -> kanan
void insertTransaksi(adrTransaksi &root, adrTransaksi P){
    if (root == NULL) {
        root = P;
    } else if (P->info.hargaSatuan < root->info.hargaSatuan) {
        insertTransaksi(root->left, P);
    } else {
        insertTransaksi(root->right, P);   // sama atau lebih besar -> kanan
    }
}

// BST Search rekursif berdasarkan hargaSatuan (bagi ruang pencarian kiri/kanan)
adrTransaksi findTransaksi(adrTransaksi root, int hargaSatuan){
    if (root == NULL || root->info.hargaSatuan == hargaSatuan) {
        return root;
    }
    if (hargaSatuan < root->info.hargaSatuan) {
        return findTransaksi(root->left, hargaSatuan);
    }
    return findTransaksi(root->right, hargaSatuan);
}    

 // Mencari transaksi dengan hargaSatuan termurah (menelusuri cabang paling kiri)
adrTransaksi findMinTransaksi(adrTransaksi root){
    if (root == NULL) {
        return NULL;
    }
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}      

// Mencari transaksi dengan hargaSatuan termahal (menelusuri cabang paling kanan)
adrTransaksi findMaxTransaksi(adrTransaksi root){
    if (root == NULL) {
        return NULL;
    }
    while (root->right != NULL) {
        root = root->right;
    }
    return root;
}      


// BST Delete rekursif — 3 kasus: (1) daun langsung hapus, (2) 1 anak ganti anaknya, (3) 2 anak ganti min subtree kanan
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

