# DOKUMENTASI 09: PROGRAM UTAMA DAN ALUR EKSEKUSI

Dokumen ini membedah alur eksekusi aplikasi pada berkas utama `src/cmd/app.cpp` beserta diagram alir jalannya program.

---

## 1. Bedah File `app.cpp` Baris Demi Baris

```cpp
#include <iostream>
#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"
#include "../repo/seeder.hpp"
#include "../handler/input.validator.hpp"
#include "../handler/create_product.handler.hpp"
#include "../handler/read_product.handler.hpp"
#include "../handler/update_product.handler.hpp"
#include "../handler/delete_product.handler.hpp"

using std::cout;

static void print_menu()
{
  cout << "\n--- Inventaris Komputer (BST & AVL Tree) ---\n";
  cout << "1. Tambah Komponen\n";
  cout << "2. Tampilkan Komponen\n";
  cout << "3. Cari Komponen\n";
  cout << "4. Perbarui Komponen\n";
  cout << "5. Hapus Komponen\n";
  cout << "0. Keluar\n\n";
}

int main()
{
  node *bst = nullptr;
  node *avl = nullptr;

  seed(bst, avl);

  bool running = true;

  while (running)
  {
    print_menu();
    int opt = input_int("Pilih [0-5]: ");

    if (opt == 0)
    {
      cout << "\nSelesai.\n";
      running = false;
      continue;
    }

    if (opt == 1)
    {
      create_product(bst, avl);
      continue;
    }

    if (opt == 2)
    {
      select_all(bst, avl);
      continue;
    }

    if (opt == 3)
    {
      select(bst, avl);
      continue;
    }

    if (opt == 4)
    {
      update_product(bst, avl);
      continue;
    }

    if (opt == 5)
    {
      delete_product(bst, avl);
      continue;
    }

    cout << "\nPilihan tidak valid.\n";
  }

  return 0;
}
```

---

## 2. Alur Eksekusi Langkah Demi Langkah

1. **Inisialisasi Akar Pohon (`main`)**:
   - `node *bst = nullptr;` dan `node *avl = nullptr;`: Dua pointer pohon biner disiapkan dalam kondisi kosong.
2. **Penyuntikan Data Seeder (`seed`)**:
   - Memasukkan 10 komponen komputer awal ke `bst` dan `avl` secara paralel. Begitu program berjalan, data inventaris sudah terisi dan siap digunakan.
3. **Looping Menu Utama (`while (running)`)**:
   - Menu dicetak ke layar konsol melalui fungsi `print_menu()`.
   - Mengambil pilihan pengguna menggunakan `input_int("Pilih [0-5]: ")`.
4. **Percabangan Logika**:
   - **Opsi 0**: Mengubah flag `running = false;` untuk mengakhiri program.
   - **Opsi 1**: Memanggil `create_product` (Operasi Insert).
   - **Opsi 2**: Memanggil `select_all` (Operasi View).
   - **Opsi 3**: Memanggil `select` (Operasi Search).
   - **Opsi 4**: Memanggil `update_product` (Operasi Update).
   - **Opsi 5**: Memanggil `delete_product` (Operasi Delete).
   - **Pilihan Lain**: Menampilkan pesan `"Pilihan tidak valid."`.

---

## 3. Diagram Alur (Flowchart)

```mermaid
flowchart TD
    Start([Mulai Program]) --> InitRoots[Inisialisasi bst = nullptr, avl = nullptr]
    InitRoots --> RunSeed[Jalankan Seeder: 10 Data Awal Disuntikkan]
    RunSeed --> ShowMenu[Tampilkan Menu Pilihan 0 - 5]
    ShowMenu --> GetInput[Minta Input Pilihan Pengguna]

    GetInput --> CheckChoice{Pilihan Pengguna?}

    CheckChoice -->|1| OpInsert[Handler Tambah Komponen: Insert BST & AVL]
    CheckChoice -->|2| OpView[Handler Tampilkan Komponen: In-Order Traversal]
    CheckChoice -->|3| OpSearch[Handler Cari Komponen: Search by Code]
    CheckChoice -->|4| OpUpdate[Handler Perbarui Komponen: Update Data Non-Key]
    CheckChoice -->|5| OpDelete[Handler Hapus Komponen: Delete BST & Rebalance AVL]
    CheckChoice -->|0| OpExit([Keluar dari Program])
    CheckChoice -->|Lainnya| OpInvalid[Cetak Pilihan Tidak Valid]

    OpInsert --> ShowMenu
    OpView --> ShowMenu
    OpSearch --> ShowMenu
    OpUpdate --> ShowMenu
    OpDelete --> ShowMenu
    OpInvalid --> ShowMenu
```
