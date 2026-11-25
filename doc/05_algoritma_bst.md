# DOKUMENTASI 05: ALGORITMA BINARY SEARCH TREE (BST)

Dokumen ini membedah kode sumber algoritma murni Binary Search Tree pada file `src/repo/bst.repo.hpp` baris demi baris.

---

## 1. Aturan Dasar Binary Search Tree
- Untuk setiap simpul $N$:
  - Semua simpul di sub-pohon kiri memiliki kunci < kunci $N$.
  - Semua simpul di sub-pohon kanan memiliki kunci > kunci $N$.
- BST murni tidak memiliki rotasi atau penyeimbangan otomatis.

---

## 2. Bedah Fungsi Baris Demi Baris

### 2.1. Menghitung Tinggi BST Rekursif (`get_height_bst`)
```cpp
static int get_height_bst(node *n)
{
  if (n == nullptr)
  {
    return 0;
  }
  return 1 + max(get_height_bst(n->left), get_height_bst(n->right));
}
```
- **Penjelasan**:
  - `if (n == nullptr) return 0;`: Basis kasus rekursi. Pohon kosong memiliki tinggi 0.
  - `max(get_height_bst(n->left), get_height_bst(n->right))`: Memanggil fungsi rekursif untuk mencari tinggi tertinggi di antara cabang kiri dan kanan.
  - `1 + ...`: Menambahkan 1 untuk menghitung simpul saat ini.

---

### 2.2. Penyisipan Data BST (`insert_bst`)
```cpp
static node *insert_bst(node *n, product p)
{
  if (n == nullptr)
  {
    return new node(p);
  }

  int cmp = compare_code(p.code, n->data.code);

  if (cmp == 0)
  {
    throw err_product_duplication("Terjadi duplikasi produk (BST).");
  }

  if (cmp < 0)
  {
    n->left = insert_bst(n->left, p);
    return n;
  }

  n->right = insert_bst(n->right, p);
  return n;
}
```
- **Penjelasan**:
  - `if (n == nullptr) return new node(p);`: Jika menemukan cabang kosong, buat simpul baru di Heap dan kembalikan pointernya.
  - `int cmp = compare_code(...)`: Bandingkan kode baru dengan kode simpul saat ini.
  - `if (cmp == 0)`: Duplikasi tidak diizinkan, lempar eksepsi.
  - `if (cmp < 0)`: Jika kode baru lebih kecil, turun ke cabang kiri secara rekursif (`n->left = ...`).
  - Jika kode lebih besar, turun ke cabang kanan secara rekursif (`n->right = ...`).
  - Kembalikan pointer `n` yang telah diperbarui cabangnya.

---

### 2.3. Pencarian Data BST (`get_by_code_bst`)
```cpp
static node *get_by_code_bst(node *n, const string &code)
{
  node *curr = n;
  while (curr != nullptr)
  {
    int cmp = compare_code(code, curr->data.code);

    if (cmp == 0)
    {
      return curr;
    }

    if (cmp < 0)
    {
      curr = curr->left;
      continue;
    }

    curr = curr->right;
  }

  return nullptr;
}
```
- **Penjelasan**:
  - Menggunakan perulangan iteratif `while (curr != nullptr)`.
  - Jika kode sama (`cmp == 0`), kembalikan pointer simpulnya langsung.
  - Jika kode yang dicari lebih kecil, geser penelusuran ke cabang kiri (`curr = curr->left`).
  - Jika lebih besar, geser ke cabang kanan (`curr = curr->right`).
  - Jika loop berhenti tanpa kecocokan, kembalikan `nullptr`.

---

### 2.4. Penghapusan Simpul BST (`delete_bst`)
```cpp
static node *delete_bst(node *n, const string &code)
{
  if (n == nullptr)
  {
    return nullptr;
  }

  int cmp = compare_code(code, n->data.code);

  if (cmp < 0)
  {
    n->left = delete_bst(n->left, code);
    return n;
  }

  if (cmp > 0)
  {
    n->right = delete_bst(n->right, code);
    return n;
  }

  // Kasus 1: Simpul daun (tidak punya anak sama sekali)
  if (n->left == nullptr && n->right == nullptr)
  {
    delete n;
    return nullptr;
  }

  // Kasus 2a: Hanya punya anak kanan
  if (n->left == nullptr)
  {
    node *child = n->right;
    delete n;
    return child;
  }

  // Kasus 2b: Hanya punya anak kiri
  if (n->right == nullptr)
  {
    node *child = n->left;
    delete n;
    return child;
  }

  // Kasus 3: Memiliki 2 anak (kiri dan kanan)
  node *succ = get_min_node(n->right);
  n->data = succ->data;
  n->right = delete_bst(n->right, succ->data.code);
  return n;
}
```
- **Penjelasan Kasus Hapus**:
  - **Mencari Simpul**: Jika `cmp < 0` rekursif ke kiri; jika `cmp > 0` rekursif ke kanan.
  - **Kasus 1 (Daun)**: Simpul langsung dibebaskan memorinya dengan `delete n` dan kembalikan `nullptr`.
  - **Kasus 2 (Punya 1 Anak)**: Simpan alamat anaknya di pointer `child`, hapus simpul `n`, lalu sambungkan `child` ke atas.
  - **Kasus 3 (Punya 2 Anak)**:
    1. Cari pengganti terdekat yang valid menggunakan *In-Order Successor* (simpul terkecil di sub-pohon kanan, `get_min_node(n->right)`).
    2. Ganti data simpul `n` dengan data successor (`n->data = succ->data`).
    3. Hapus simpul successor aslinya di sub-pohon kanan secara rekursif (`delete_bst(n->right, succ->data.code)`).

---

### 2.5. Pembaruan Data BST (`update_bst`)
```cpp
static bool update_bst(node *root, const string &code, string name = "", string category = "", int price = -1, int stock = -1)
{
  node *target = get_by_code_bst(root, code);
  if (target == nullptr)
  {
    return false;
  }

  if (!name.empty())     target->data.name = name;
  if (!category.empty()) target->data.category = category;
  if (price >= 0)        target->data.price = price;
  if (stock >= 0)        target->data.stock = stock;

  return true;
}
```
- **Penjelasan**: Mencari simpul target dengan `get_by_code_bst`. Jika ditemukan, ubah atribut nama, kategori, harga, atau stok sesuai parameter yang diisi (bukan default). Kode tidak boleh diubah agar susunan pohon tetap valid.
