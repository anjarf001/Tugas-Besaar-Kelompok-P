# Jastip.in - Aplikasi Jasa Titipan

Tugas Besar Struktur Data, Kelompok P, Fakultas Informatika, Telkom University.

Aplikasi konsol (C++) untuk mengelola jasa titipan: beberapa penyedia jastip menawarkan
berbagai barang dengan harga dan ketersediaan yang berbeda, pelanggan membeli dari penyedia
yang dipilih, dan seluruh transaksi dicatat untuk memudahkan pencarian riwayat pembelian.

## Anggota

| Nama | NIM |
|---|---|
| Anjar Azzam Fadhilah | 103012500193 |
| Rizqy Putranto | 103012500340 |

## Spesifikasi Kelompok (Topik 1 - Jasa Titipan)

| Komponen | Isi data | Struktur |
|---|---|---|
| Parent: Penyedia | id, nama, kota | Doubly Linked List (DLL) |
| Child: Barang | id, nama barang, kategori | Singly Linked List (SLL) |
| Relasi: Penawaran | harga, stok, status (ready/habis/PO) | Doubly Linked List (DLL) |
| Transaksi | nama pelanggan, id penyedia, id barang, jumlah, harga satuan, total harga, status pembayaran | Binary Search Tree, key = harga satuan |

Jenis MLL: **MLL-02** (list parent dan child terpisah, dihubungkan oleh list relasi
yang menyimpan pointer ke parent dan ke child).

## Struktur Folder

```
JastipIn/
├── MLL-02/
│   ├── header/           penyedia.h, barang.h, penawaran.h
│   └── implementation/   penyedia.cpp, barang.cpp, penawaran.cpp
├── BST/
│   ├── header/           transaksiBST.h
│   └── implementation/   transaksiBST.cpp
├── Khusus/               khusus1 sampai khusus4 (khusus.h / khusus.cpp)
├── Bonus/                fungsional tambahan (bonus.h / bonus.cpp)
├── dummy.h / dummy.cpp   data contoh
├── interface.h / .cpp    menu dan input pengguna
└── main.cpp              program utama (membuat list/tree, memuat dummy, memanggil menu)
```

## Cara Menjalankan

Code::Blocks: buka `JastipIn.cbp`, pastikan semua file `.cpp` di atas terdaftar
pada project, lalu Build and Run.

Terminal (g++):

```
g++ -o jastip main.cpp interface.cpp dummy.cpp \
    MLL-02/implementation/*.cpp BST/implementation/*.cpp \
    Khusus/implementation/*.cpp Bonus/implementation/*.cpp
./jastip
```

Data contoh (dummy) dimuat otomatis oleh `main` saat program dimulai.

## Fitur

**Fungsional umum (MLL)**
- Tambah, hapus, dan tampil penyedia, barang, dan penawaran
- Hapus penyedia atau barang otomatis menghapus semua penawarannya (cascade)
- Tampil penyedia beserta barangnya, barang milik satu penyedia, dan penyedia dari satu barang

**Fungsional umum (BST)**
- Tambah, cari, hapus transaksi berdasarkan harga satuan
- Tampil in-order, pre-order, post-order
- Info tree: jumlah node, tinggi, harga terkecil dan terbesar

**Fungsional khusus** (`Khusus/`, tepat empat fungsi)
1. `khusus1`: transaksi pembelian dengan memilih penyedia dan barang yang tersedia,
   lalu memperbarui stok penawaran setelah transaksi berhasil
2. `khusus2`: menyimpan transaksi pembelian ke BST berdasarkan harga satuan
   (dipanggil oleh `khusus1` setelah transaksi berhasil)
3. `khusus3`: menampilkan penyedia dengan pendapatan terbanyak
4. `khusus4`: menampilkan total transaksi aplikasi

**Fungsional tambahan (bonus)**
1. Menampilkan barang dengan penjualan terbanyak
2. Menampilkan penyedia dengan penawaran harga termurah untuk suatu barang
3. Menampilkan riwayat transaksi berdasarkan nama pelanggan

## Menu

Struktur menu mengikuti template dosen (`interface.h` berisi 8 fungsi menu):

```
menu                          MENU UTAMA
├── menuFiturUmum             1. Fitur umum
│   ├── menuFiturUmumPenyedia     Penyedia  (tampil, tambah, hapus, lihat barangnya)
│   ├── menuFiturUmumBarang       Barang    (tampil, tambah, hapus, lihat penyedianya)
│   ├── menuFiturUmumPenawaran    Penawaran (tampil, tampil per penyedia, tambah, hapus)
│   └── menuFiturUmumTransaksi    Transaksi BST (tampil, cari, hapus, info tree)
├── menuFiturKhusus           2. Fitur khusus
│       Transaksi pembelian (khusus1 + khusus2), pendapatan terbanyak (khusus3),
│       total transaksi (khusus4)
└── menuFiturBonus            3. Fitur bonus
        Barang terlaris, penyedia termurah, riwayat pelanggan
```

Layar dibersihkan setiap berpindah menu (`system("cls")`), dan setelah sebuah fitur
selesai program menunggu tombol (`system("pause")`) agar hasilnya sempat dibaca.
Perintah ini khusus Windows.

## Aturan dan Keputusan Desain

- **Harga satuan yang sama** pada BST dimasukkan ke subtree kanan. Pencarian berdasarkan
  harga menampilkan semua transaksi yang kembar.
- **Barang yang bisa dibeli** hanya penawaran berstatus `ready` dengan stok lebih dari 0.
  Stok berkurang setelah transaksi berhasil dan status berubah menjadi `habis` jika stok 0.
- **Harga transaksi** diambil dari penawaran, bukan diketik manual.
- **Pendapatan** penyedia dan **total transaksi** menjumlahkan semua transaksi, dengan
  rincian bagian yang sudah lunas dan yang belum dibayar.
- **Penjualan terbanyak** diukur dari jumlah unit terjual, bukan banyaknya transaksi.
- **Harga termurah** hanya membandingkan penawaran yang tersedia (ready dan stok > 0).
- **Riwayat pelanggan** tampil terurut menurut harga satuan (urutan in-order BST),
  pencocokan nama tidak membedakan huruf besar dan kecil.
- Seluruh memori dibebaskan saat program keluar.
