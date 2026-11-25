# DOKUMENTASI 06: ALGORITMA AVL TREE DAN ROTASI

Dokumen ini membedah kode sumber algoritma murni AVL Tree (Adelson-Velsky and Landis) pada file `src/repo/avl.repo.hpp` baris demi baris.

---

## 1. Konsep Dasar AVL Tree
AVL Tree adalah pohon pencarian biner seimbang mandiri (*Self-Balancing Binary Search Tree*). Pada AVL Tree:
- Setiap simpul menyimpan atribut tinggi (`height`).
- Faktor Keseimbangan (*Balance Factor*) dihitung dari:
  $$\text{Balance Factor (BF)} = \text{Height}(\text{left}) - \text{Height}(\text{right})$$
- Jika selisih tinggi melebihi batas yang diizinkan (BF $> 1$ atau BF $< -1$), struktur pohon akan dirotasi secara otomatis agar tetap seimbang.

---

## 2. Bedah Fungsi Pendukung AVL

### 2.1. Pengambilan dan Pembaruan Tinggi (`height`)
```cpp
static int get_height_avl(node *n)
{
  if (n == nullptr) return 0;
  return n->height;
}

static void update_height_avl(node *n)
{
  if (n == nullptr) return;
  n->height = max(get_height_avl(n->left), get_height_avl(n->right)) + 1;
}
```
- **`get_height_avl`**: Menghindari error dereferensi pointer `nullptr`. Jika simpul kosong, tingginya 0.
- **`update_height_avl`**: Memperbarui tinggi simpul berdasarkan nilai maksimum dari tinggi anak kiri dan anak kanannya ditambah 1.

### 2.2. Menghitung Faktor Keseimbangan (`get_balance_avl`)
```cpp
static int get_balance_avl(node *n)
{
  if (n == nullptr) return 0;
  return get_height_avl(n->left) - get_height_avl(n->right);
}
```

---

## 3. Bedah Operasi Rotasi Pohon

Rotasi adalah operasi pengubahan arah pointer untuk menyeimbangkan pohon tanpa mengubah urutan In-Order traversal:

### 3.1. Rotasi Kanan (`right_rotate_avl`)
Dipakai saat cabang kiri lebih tinggi (*Left-Heavy*):
```cpp
static node *right_rotate_avl(node *root)
{
  node *new_root = root->left;
  node *transfer = new_root->right;

  new_root->right = root;
  root->left = transfer;

  update_height_avl(root);
  update_height_avl(new_root);

  return new_root;
}
```
- **Cara Kerja**:
  1. `new_root` diangkat dari anak kiri `root`.
  2. Sub-pohon kanan milik `new_root` dipindahkan menjadi anak kiri `root`.
  3. `root` lama menjadi anak kanan `new_root`.
  4. Tinggi kedua simpul diperbarui kembali.

### 3.2. Rotasi Kiri (`left_rotate_avl`)
Dipakai saat cabang kanan lebih tinggi (*Right-Heavy*):
```cpp
static node *left_rotate_avl(node *root)
{
  node *new_root = root->right;
  node *transfer = new_root->left;

  new_root->left = root;
  root->right = transfer;

  update_height_avl(root);
  update_height_avl(new_root);

  return new_root;
}
```

---

## 4. Bedah 4 Kasus Penyeimbangan (`rebalance_avl`)

```cpp
static node *rebalance_avl(node *n)
{
  if (n == nullptr) return nullptr;

  update_height_avl(n);
  int bf = get_balance_avl(n);

  // Kasus Left-Heavy
  if (bf > 1)
  {
    // Kasus Left-Right (LR): anak kiri miring ke kanan
    if (get_balance_avl(n->left) < 0)
    {
      n->left = left_rotate_avl(n->left);
    }
    // Kasus Left-Left (LL): rotasi kanan
    return right_rotate_avl(n);
  }

  // Kasus Right-Heavy
  if (bf < -1)
  {
    // Kasus Right-Left (RL): anak kanan miring ke kiri
    if (get_balance_avl(n->right) > 0)
    {
      n->right = right_rotate_avl(n->right);
    }
    // Kasus Right-Right (RR): rotasi kiri
    return left_rotate_avl(n);
  }

  return n;
}
```

---

## 5. Insert dan Delete pada AVL Tree

### 5.1. Penyisipan AVL (`insert_avl`)
```cpp
static node *insert_avl(node *n, product p)
{
  if (n == nullptr) return new node(p);

  int cmp = compare_code(p.code, n->data.code);

  if (cmp == 0) throw err_product_duplication("Terjadi duplikasi produk (AVL).");

  if (cmp < 0)
  {
    n->left = insert_avl(n->left, p);
    return rebalance_avl(n);
  }

  n->right = insert_avl(n->right, p);
  return rebalance_avl(n);
}
```
- Setiap simpul yang dilewati pada fase kembali (*backtracking*) rekursif selalu dibungkus dengan `rebalance_avl(n)` sehingga pohon otomatis seimbang dari daun ke akar.

### 5.2. Penghapusan AVL (`delete_avl`)
- Alur penghapusan node identik dengan BST (menggunakan 3 kasus dan *In-Order Successor*), namun setiap kembalian rekursif wajib menjalankan `return rebalance_avl(n);`.
