# DOKUMENTASI 08: HANDLER OPERASI CRUD (INSERT, VIEW, SEARCH, UPDATE, DELETE)

Dokumen ini membedah kode sumber seluruh berkas handler antarmuka yang menjalankan 4 operasi wajib UAS di folder `src/handler/`.

---

## 1. Handler Tambah Komponen (`create_product.handler.hpp`) - Operasi Insert

```cpp
static void create_product(node *&bst, node *&avl)
{
  cout << "\n[ Tambah Komponen ]\n\n";

  string code = input_string("Kode     : ");
  if (get_by_code_avl(avl, code) != nullptr)
  {
    cout << "\nKode '" << code << "' sudah terdaftar.\n";
    return;
  }

  string name = input_string("Nama     : ");
  string category = input_string("Kategori : ");
  int price = input_int("Harga    : ");
  int stock = input_int("Stok     : ");

  product p(create_id(), code, name, category, price, stock);

  try
  {
    bst = insert_bst(bst, p);
    avl = insert_avl(avl, p);
    cout << "\nKomponen berhasil ditambahkan ke BST dan AVL (ID: " << p.id << ").\n";
  }
  catch (const err_product_duplication &err)
  {
    cout << "\nGagal: " << err.what() << "\n";
  }
}
```
- **Alur Kerja**:
  1. Pengguna memasukkan kode komponen terlebih dahulu.
  2. Program memeriksa apakah kode sudah terdaftar melalui `get_by_code_avl`. Jika ditemukan, program menolak proses untuk mencegah data kembar.
  3. Meminta nama, kategori, harga, dan stok.
  4. Membuat objek `product` dengan ID otomatis via `create_id()`.
  5. Menambahkan data secara paralel ke `bst` dan `avl` agar kedua pohon tetap sinkron.

---

## 2. Handler Tampil & Cari (`read_product.handler.hpp`) - Operasi View & Search

### 2.1. Traversal In-Order untuk Menampilkan Data
```cpp
static void display_inorder(node *n, int &count)
{
  if (n == nullptr) return;

  display_inorder(n->left, count);
  print_row(n->data);
  count++;
  display_inorder(n->right, count);
}
```
- **Karakteristik**: Mengunjungi sub-pohon kiri $\rightarrow$ cetak simpul saat ini $\rightarrow$ kunjungi sub-pohon kanan. Sifat ini otomatis menghasilkan urutan data terurut menaik (*ascending*) berdasarkan kode barang.

### 2.2. Fungsi Tampilkan Semua Komponen (`select_all`) - Operasi View
```cpp
static void select_all(node *bst, node *avl)
{
  cout << "\n[ Tampilkan Komponen ]\n\n";

  if (bst == nullptr && avl == nullptr)
  {
    cout << "Inventaris kosong.\n";
    return;
  }

  cout << "1. Melalui Binary Search Tree (BST)\n";
  cout << "2. Melalui AVL Tree\n\n";

  int opt = input_int("Pilih [1-2]: ");
  cout << "\n";

  if (opt == 1)
  {
    cout << "--- Data Komponen (BST) ---\n\n";
    print_header();
    int count = 0;
    display_inorder(bst, count);
    cout << string(88, '-') << "\n";
    cout << "Total: " << count << " komponen\n";
    return;
  }

  if (opt == 2)
  {
    cout << "--- Data Komponen (AVL Tree) ---\n\n";
    print_header();
    int count = 0;
    display_inorder(avl, count);
    cout << string(88, '-') << "\n";
    cout << "Total: " << count << " komponen\n";
    return;
  }

  cout << "Pilihan tidak valid.\n";
}
```
- Pengguna dapat memilih untuk melihat data komponen melalui pohon BST atau pohon AVL.

### 2.3. Fungsi Cari Komponen (`select`) - Operasi Search
```cpp
static void select(node *bst, node *avl)
{
  cout << "\n[ Cari Komponen ]\n\n";

  if (avl == nullptr)
  {
    cout << "Inventaris kosong.\n";
    return;
  }

  string code = input_string("Masukkan Kode: ");
  node *target = get_by_code_avl(avl, code);

  if (target == nullptr)
  {
    cout << "\nKomponen kode '" << code << "' tidak ditemukan.\n";
    return;
  }

  cout << "\nID       : " << target->data.id << "\n";
  cout << "Kode     : " << target->data.code << "\n";
  cout << "Nama     : " << target->data.name << "\n";
  cout << "Kategori : " << target->data.category << "\n";
  cout << "Harga    : Rp" << target->data.price << "\n";
  cout << "Stok     : " << target->data.stock << "\n";
}
```
- Mencari simpul dengan kode yang dimasukkan dan menampilkan informasi lengkap komponen.

---

## 3. Handler Perbarui Komponen (`update_product.handler.hpp`)

```cpp
static void update_product(node *bst, node *avl)
{
  cout << "\n[ Perbarui Komponen ]\n\n";

  if (avl == nullptr)
  {
    cout << "Inventaris kosong.\n";
    return;
  }

  string code = input_string("Masukkan Kode: ");
  node *curr = get_by_code_avl(avl, code);

  if (curr == nullptr)
  {
    cout << "\nKomponen kode '" << code << "' tidak ditemukan.\n";
    return;
  }

  cout << "\nData Saat Ini (" << curr->data.code << "):\n";
  cout << "Nama     : " << curr->data.name << "\n";
  cout << "Kategori : " << curr->data.category << "\n";
  cout << "Harga    : " << curr->data.price << "\n";
  cout << "Stok     : " << curr->data.stock << "\n\n";

  string name = input_string_opt("Nama baru     : ");
  string category = input_string_opt("Kategori baru : ");
  int price = input_int_opt("Harga baru    : ");
  int stock = input_int_opt("Stok baru     : ");

  bool ok_bst = update_bst(bst, code, name, category, price, stock);
  bool ok_avl = update_avl(avl, code, name, category, price, stock);

  if (!ok_bst || !ok_avl)
  {
    cout << "\nGagal memperbarui komponen.\n";
    return;
  }

  cout << "\nKomponen berhasil diperbarui pada BST dan AVL.\n";
}
```
- Menampilkan data lama terlebih dahulu. Jika pengguna mengosongkan input (hanya tekan Enter), atribut tersebut tetap mempertahankan nilai lama.

---

## 4. Handler Hapus Komponen (`delete_product.handler.hpp`) - Operasi Delete

```cpp
static void delete_product(node *&bst, node *&avl)
{
  cout << "\n[ Hapus Komponen ]\n\n";

  if (avl == nullptr)
  {
    cout << "Inventaris kosong.\n";
    return;
  }

  string code = input_string("Masukkan Kode: ");
  node *curr = get_by_code_avl(avl, code);

  if (curr == nullptr)
  {
    cout << "\nKomponen kode '" << code << "' tidak ditemukan.\n";
    return;
  }

  bst = delete_bst(bst, code);
  avl = delete_avl(avl, code);

  cout << "\nKomponen (" << code << ") berhasil dihapus dari BST dan AVL.\n";
}
```
- Memastikan barang yang ingin dihapus ada di memori, lalu menghapusnya secara sinkron dari pohon BST dan AVL Tree.


---

## 5. Utilitas Visualisasi Tree, Langkah Node & Perbandingan (`tree_visual.hpp`)

Untuk mendukung pemahaman struktur data BST dan AVL secara langsung di terminal dengan tampilan yang modern sederhana, ditambahkan berkas `src/handler/tree_visual.hpp` yang menyediakan:

1. **`print_tree(node *root, const string &title)`**:
   - Menampilkan struktur tree BST dan AVL menggunakan karakter ASCII (`/`, `\`, `|`, `[id]`).
   - Ditampilkan pada operasi **View (`select_all`)**, **Create**, **Update**, dan **Delete** (menunjukkan kondisi tree terbaru setelah operasi).
2. **`trace_node_steps(node *root, int id, const string &tree_name, const string &action_label)`**:
   - Mencatat dan menampilkan jalur langkah node dari `Root` menuju node target (misalnya `Root[3] -> Kanan[5] -> Sisip [6] (2 langkah)`).
   - Ditampilkan pada operasi **Search (`select`)**, **Create**, **Update**, dan **Delete**.
3. **`print_bst_avl_comparison(node *bst, node *avl, int bst_steps, int avl_steps, const string &op_label)`**:
   - Menampilkan tabel perbandingan singkat antara **BST** dan **AVL Tree** pada setiap operasi, meliputi:
     - Tinggi Tree (`Height`)
     - Jumlah Node
     - Langkah Traversal (pada operasi Search, Create, Update, Delete)
     - Status Keseimbangan (`Tidak otomatis` vs `Seimbang (O(log n))`)
