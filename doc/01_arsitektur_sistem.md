# DOKUMENTASI 01: ARSITEKTUR SISTEM DAN STRUKTUR PROYEK

Dokumen ini menjelaskan latar belakang sistem, studi kasus yang diangkat, dan rancangan modular folder pada proyek.

---

## 1. Latar Belakang & Studi Kasus
Proyek ini mengimplementasikan sistem inventaris barang komponen komputer (misalnya CPU, GPU, RAM, Motherboard, Casing, dll).

Tujuan utama dari pembuatan program ini adalah mempraktikkan dua struktur data pohon pencarian biner:
1. **Binary Search Tree (BST)** klasik / murni.
2. **AVL Tree** (Adelson-Velsky and Landis) yang seimbang secara mandiri (*self-balancing*).

Kedua struktur data ini berjalan berdampingan (*dual-storage*) menggunakan data awal yang sama, sehingga pembaca atau penguji dapat melihat bagaimana pohon biner bekerja dalam menyimpan, mencari, memperbarui, dan menghapus data secara nyata.

---

## 2. Struktur Direktori Proyek

Kode program disusun secara modular untuk memisahkan logika matematika/struktur data murni dari logika tampilan/antarmuka:

```text
EAS/
├── src/
│   ├── cmd/
│   │   ├── app.cpp                  # Program utama (CLI loop dan interaksi menu)
│   │   └── repo.test.cpp            # Berkas unit test otomatis untuk memvalidasi algoritma
│   ├── handler/
│   │   ├── input.validator.hpp      # Fungsi pembaca & validator input pengguna
│   │   ├── create_product.handler.hpp # Alur penambahan data barang baru (Insert)
│   │   ├── read_product.handler.hpp   # Alur menampilkan data (View) & pencarian (Search)
│   │   ├── update_product.handler.hpp # Alur perubahan informasi barang
│   │   └── delete_product.handler.hpp # Alur penghapusan data barang (Delete)
│   └── repo/
│       ├── model.hpp                # Definisi struct product, struct node, dan helper
│       ├── bst.repo.hpp             # Algoritma murni Binary Search Tree
│       ├── avl.repo.hpp             # Algoritma murni AVL Tree beserta rotasinya
│       └── seeder.hpp               # Inisialisasi 10 data dummy pertama
├── doc/                             # Kumpulan dokumentasi teknis rinci
├── out/                             # Folder penyimpanan file binary (.exe) hasil kompilasi
├── app.bat                          # Skrip untuk kompilasi dan menjalankan program
└── repo.test.bat                    # Skrip untuk kompilasi dan menjalankan unit test
```

---

## 3. Prinsip Separation of Concerns (Pemisahan Tanggung Jawab)
- **Folder `src/repo/`**: Hanya berisi algoritma dan manipulasi pointer. Folder ini **tidak boleh** memanggil `cin` atau menampilkan menu console. Ini memastikan bahwa struktur data bersifat murni, independen, dan mudah diuji.
- **Folder `src/handler/`**: Menjembatani pengguna dengan struktur data. Bertugas mencetak teks panduan, meminta input dari pengguna, melakukan validasi, lalu memanggil fungsi di `repo/`.
- **Folder `src/cmd/`**: Titik awal (*entry point*) aplikasi (`main()`) yang mengatur jalannya perulangan menu utama.
