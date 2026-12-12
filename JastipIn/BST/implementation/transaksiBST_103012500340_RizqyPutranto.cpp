#include "../header/transaksiBST.h"

// Mencetak satu data transaksi dalam satu baris
void printInfoTransaksi(infotypeTransaksi x) {
    cout << "Pelanggan: " << x.namaPelanggan
         << " | Penyedia: " << x.idPenyedia
         << " | Barang: " << x.idBarang
         << " | Jumlah: " << x.jumlahBarang
         << " | Harga satuan: " << x.hargaSatuan
         << " | Total: " << x.totalHarga
         << " | Status: " << x.statusBayar << endl;
}

// In Order: kiri -> node -> kanan
// Pada BST hasilnya TERURUT NAIK berdasarkan harga satuan
void inOrderTransaksi(adrTransaksi root) {
    if (root != NULL) {
        inOrderTransaksi(root->left);
        printInfoTransaksi(root->info);
        inOrderTransaksi(root->right);
    }
}

// Pre Order: node -> kiri -> kanan (berguna untuk menyalin bentuk tree)
void preOrderTransaksi(adrTransaksi root) {
    if (root != NULL) {
        printInfoTransaksi(root->info);
        preOrderTransaksi(root->left);
        preOrderTransaksi(root->right);
    }
}

// Post Order: kiri -> kanan -> node (berguna untuk menghapus seluruh tree)
void postOrderTransaksi(adrTransaksi root) {
    if (root != NULL) {
        postOrderTransaksi(root->left);
        postOrderTransaksi(root->right);
        printInfoTransaksi(root->info);
    }
}

// Count Node: jumlah node = 1 (node ini) + jumlah kiri + jumlah kanan
// Berguna untuk fitur "menampilkan total transaksi" nantinya
int countNodeTransaksi(adrTransaksi root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + countNodeTransaksi(root->left) + countNodeTransaksi(root->right);
}

// Height: tinggi = 1 + tinggi subtree yang lebih tinggi
// Tree kosong tingginya 0
int heightTransaksi(adrTransaksi root) {
    if (root == NULL) {
        return 0;
    }
    int l = heightTransaksi(root->left);
    int r = heightTransaksi(root->right);
    return 1 + (l > r ? l : r);
}

// Print transaksi dengan harga tertentu (termasuk yang kembar)
// Harga kembar selalu berada di subtree kanan (aturan insert kelompok),
// sehingga setelah menemukan satu yang cocok, pencarian lanjut ke kanan
int printTransaksiHarga(adrTransaksi root, int hargaSatuan) {
    if (root == NULL) {
        return 0;
    }
    if (hargaSatuan < root->info.hargaSatuan) {
        return printTransaksiHarga(root->left, hargaSatuan);
    }
    if (hargaSatuan > root->info.hargaSatuan) {
        return printTransaksiHarga(root->right, hargaSatuan);
    }
    printInfoTransaksi(root->info);
    return 1 + printTransaksiHarga(root->right, hargaSatuan);
}

// Hapus semua: harus Post Order (kiri, kanan, baru node)
// Anak dihapus lebih dulu, kalau node dihapus duluan alamat anaknya hilang
void hapusSemuaTransaksi(adrTransaksi &root) {
    if (root != NULL) {
        hapusSemuaTransaksi(root->left);
        hapusSemuaTransaksi(root->right);
        dealokasiTransaksi(root);
    }
}


// Perhitungan pada tree
int hitungPendapatanPenyedia(adrTransaksi root, string idPenyedia) {
    if (root == NULL) {
        return 0;
    }
    int total = hitungPendapatanPenyedia(root->left, idPenyedia)+ hitungPendapatanPenyedia(root->right, idPenyedia);
    if (root->info.idPenyedia == idPenyedia) {
        total = total + root->info.totalHarga;
    }
    return total;
}

int hitungPendapatanLunas(adrTransaksi root, string idPenyedia) {
    if (root == NULL) {
        return 0;
    }
    int total = hitungPendapatanLunas(root->left, idPenyedia)
              + hitungPendapatanLunas(root->right, idPenyedia);
    if (root->info.idPenyedia == idPenyedia && (root->info.statusBayar == "Lunas" || root->info.statusBayar == "lunas")) {
        total = total + root->info.totalHarga;
    }
    return total;
}

int totalNilaiTransaksi(adrTransaksi root) {
    if (root == NULL) {
        return 0;
    }
    return root->info.totalHarga + totalNilaiTransaksi(root->left) + totalNilaiTransaksi(root->right);
}

int totalNilaiLunas(adrTransaksi root) {
    if (root == NULL) {
        return 0;
    }
    int total = totalNilaiLunas(root->left) + totalNilaiLunas(root->right);
    if (root->info.statusBayar == "lunas" || root->info.statusBayar == "Lunas") {
        total = total + root->info.totalHarga;
    }
    return total;
}
