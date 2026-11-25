# INDEKS DOKUMENTASI TEKNIS SISTEM INVENTARIS KOMPUTER
**Penerapan Struktur Data Binary Search Tree (BST) dan AVL Tree**

---

Selamat datang di indeks dokumentasi teknis sistem inventaris komponen komputer. Untuk memudahkan pembelajaran, seluruh materi dan bedah kode baris demi baris telah dipecah menjadi **9 dokumen spesifik** dengan bahasa yang mudah dipahami namun terperinci:

---

## 📑 DAFTAR MODUL DOKUMENTASI

| No | Modul Dokumentasi | Deskripsi Materi |
| :---: | :--- | :--- |
| **01** | [01_arsitektur_sistem.md](file:///C:/Users/Menyong%20Menying/Documents/Struktur%20Data/EAS/doc/01_arsitektur_sistem.md) | Studi kasus sistem inventaris, pembagian modular direktori, dan prinsip pemisahan tanggung jawab (*Separation of Concerns*). |
| **02** | [02_library_dan_tipe_data.md](file:///C:/Users/Menyong%20Menying/Documents/Struktur%20Data/EAS/doc/02_library_dan_tipe_data.md) | Penjelasan fungsi bawaan `<iostream>`, `<string>`, `<iomanip>`, `<stdexcept>`, manipulator `std::ws`, serta tipe data primitif dan bentukan. |
| **03** | [03_manajemen_memori_dan_pointer.md](file:///C:/Users/Menyong%20Menying/Documents/Struktur%20Data/EAS/doc/03_manajemen_memori_dan_pointer.md) | Konsep memori Stack vs Heap, alasan pohon wajib memakai pointer, perbedaan pointer biasa (`node*`) vs pointer referensi (`node*&`), serta `new` dan `delete`. |
| **04** | [04_model_dan_seeder.md](file:///C:/Users/Menyong%20Menying/Documents/Struktur%20Data/EAS/doc/04_model_dan_seeder.md) | Bedah kode `model.hpp` (struct product, struct node, ID generator `create_id`, fungsi pembanding `compare_code`, pencari nilai terkecil `get_min_node`) dan pengisian 10 basis data awal di `seeder.hpp`. |
| **05** | [05_algoritma_bst.md](file:///C:/Users/Menyong%20Menying/Documents/Struktur%20Data/EAS/doc/05_algoritma_bst.md) | Bedah baris demi baris kode algoritma murni Binary Search Tree: perhitungan tinggi rekursif, `insert_bst`, pencarian iteratif `get_by_code_bst`, 3 kasus penghapusan node `delete_bst`, dan `update_bst`. |
| **06** | [06_algoritma_avl.md](file:///C:/Users/Menyong%20Menying/Documents/Struktur%20Data/EAS/doc/06_algoritma_avl.md) | Bedah baris demi baris kode algoritma murni AVL Tree: perhitungan faktor keseimbangan (*Balance Factor*), rotasi kanan, rotasi kiri, penyeimbangan 4 kasus (*LL, LR, RR, RL*) di `rebalance_avl`, serta insert dan delete AVL. |
| **07** | [07_validasi_input.md](file:///C:/Users/Menyong%20Menying/Documents/Struktur%20Data/EAS/doc/07_validasi_input.md) | Bedah baris demi baris fungsi pembacaan input keyboard dan validasi logika angka non-negatif di `input.validator.hpp`. |
| **08** | [08_handler_crud.md](file:///C:/Users/Menyong%20Menying/Documents/Struktur%20Data/EAS/doc/08_handler_crud.md) | Bedah kode antarmuka operasi wajib: Tambah Komponen (*Insert*), Tampil Komponen secara In-Order Traversal (*View*), Cari Komponen (*Search*), Perbarui Komponen (*Update*), dan Hapus Komponen (*Delete*). |
| **09** | [09_program_utama_dan_alur.md](file:///C:/Users/Menyong%20Menying/Documents/Struktur%20Data/EAS/doc/09_program_utama_dan_alur.md) | Bedah kode berkas utama `app.cpp`, inisialisasi pointer pohon, loop menu utama, dan diagram alir (Flowchart) siklus hidup program. |

---

## 🎯 PEMENUHAN PERSYARATAN SOAL UAS
Seluruh implementasi pada kode dan dokumentasi di atas sepenuhnya memenuhi petunjuk pada [soal_uas_struktur_data.md](file:///C:/Users/Menyong%20Menying/Documents/Struktur%20Data/EAS/doc/soal_uas_struktur_data.md):
- Menggunakan studi kasus yang jelas (Inventaris Komponen Komputer).
- Menerapkan metode **Binary Search Tree (BST)** dan **AVL Tree** secara simultan.
- Menggunakan database awal minimal 10 item yang identik antara BST dan AVL.
- Menyediakan operasi wajib: **Insert**, **Delete**, **Search**, dan **View**.
