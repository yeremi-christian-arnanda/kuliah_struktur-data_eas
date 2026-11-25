# DOKUMENTASI 04: MODEL DATA DAN SEEDER

Dokumen ini membedah kode sumber pada file `src/repo/model.hpp` dan `src/repo/seeder.hpp`.

---

## 1. Bedah File `model.hpp`

### 1.1. Penanganan Duplikasi (`err_product_duplication`)
```cpp
class err_product_duplication : public std::runtime_error
{
  using std::runtime_error::runtime_error;
};
```
- **Fungsi**: Kelas eksepsi khusus untuk menandai bahwa kode barang yang dimasukkan sudah ada di dalam pohon. Menggunakan fitur turunan dari `std::runtime_error`.

---

### 1.2. Struct Entitas Produk (`struct product`)
```cpp
struct product
{
  int id;
  string code;
  string name;
  string category;
  int price;
  int stock;

  product(int id = 0, string code = "", string name = "", string category = "", int price = 0, int stock = 0)
  {
    this->id = id;
    this->code = code;
    this->name = name;
    this->category = category;
    this->price = price;
    this->stock = stock;
  }
};
```
- **Atribut**:
  - `id`: Angka unik identifikasi barang.
  - `code`: Kode inventaris unik sebagai kunci (*key*) pohon biner (misal `"CPU-001"`).
  - `name`: Nama lengkap barang (misal `"Intel Core i5-13400F"`).
  - `category`: Jenis barang (misal `"Processor"`).
  - `price`: Harga satuan dalam Rupiah.
  - `stock`: Kuantitas fisik barang yang tersedia di gudang.
- **Konstruktor**: Ditulis dalam 1 baris parameter ringkas dengan nilai default.

---

### 1.3. Struct Simpul Pohon (`struct node`)
```cpp
struct node
{
  int height;
  node *left;
  node *right;
  product data;

  node(product data, int height = 1, node *left = nullptr, node *right = nullptr)
  {
    this->height = height;
    this->left = left;
    this->right = right;
    this->data = data;
  }
};
```
- **Atribut**:
  - `height`: Tinggi simpul di dalam pohon (dimulai dari 1 untuk simpul baru).
  - `left`: Pointer ke anak kiri (nilai lebih kecil).
  - `right`: Pointer ke anak kanan (nilai lebih besar).
  - `data`: Menyimpan objek produk lengkap.

---

### 1.4. Pembuat ID Otomatis (`create_id`)
```cpp
static int create_id()
{
  static int id = 0;
  return id++;
}
```
- Variabel `static int id` tersimpan di segmen data statis sehingga nilainya tidak diulang dari 0 setiap kali fungsi dipanggil. Fungsi mengembalikan nilai saat ini lalu menaikkannya 1.

---

### 1.5. Fungsi Pembanding Kode (`compare_code`)
```cpp
static int compare_code(const string &a, const string &b)
{
  if (a.length() < b.length()) return -1;
  if (a.length() > b.length()) return 1;

  for (size_t i = 0; i < a.length(); i++)
  {
    unsigned char ca = static_cast<unsigned char>(a[i]);
    unsigned char cb = static_cast<unsigned char>(b[i]);
    if (ca < cb) return -1;
    if (ca > cb) return 1;
  }

  return 0;
}
```
- **Aturan**:
  1. Jika panjang string $a < b$, kembalikan `-1`.
  2. Jika panjang string $a > b$, kembalikan `1`.
  3. Jika panjang sama, bandingkan nilai ASCII tiap karakter dari kiri ke kanan.
  4. Jika semua sama, kembalikan `0`.
- **Alasan**: Mencegah kerancuan urutan leksikografis antara kode barang dengan panjang berbeda (misal `RAM-1` vs `RAM-10`).

---

### 1.6. Fungsi Mencari Node Terkecil (`get_min_node`)
```cpp
static node *get_min_node(node *n)
{
  if (n == nullptr) return nullptr;
  node *curr = n;
  while (curr->left != nullptr)
  {
    curr = curr->left;
  }
  return curr;
}
```
- Menelusuri anak kiri sampai ujung. Simpul paling kiri adalah simpul dengan nilai terkecil pada suatu sub-pohon. Digunakan saat mencari pengganti (*In-Order Successor*) pada operasi delete.

---

## 2. Bedah File `seeder.hpp`

File ini bertugas menginisialisasi 10 data awal komponen secara otomatis saat program dijalankan:

```cpp
#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"

static void seed(node *&bst, node *&avl)
{
  const product items[] = {
      product(create_id(), "CPU-001", "Intel Core i5-13400F", "Processor", 3250000, 15),
      product(create_id(), "CPU-002", "AMD Ryzen 5 7600X", "Processor", 3800000, 12),
      product(create_id(), "GPU-001", "NVIDIA RTX 4060 8GB", "Kartu Grafis", 5100000, 10),
      product(create_id(), "GPU-002", "AMD Radeon RX 7600", "Kartu Grafis", 4500000, 8),
      product(create_id(), "MB-001", "ASUS B760M-PLUS TUF", "Motherboard", 2650000, 14),
      product(create_id(), "RAM-001", "Corsair Vengeance DDR5 32GB", "RAM", 1850000, 25),
      product(create_id(), "SSD-001", "Samsung 980 Pro NVMe 1TB", "Penyimpanan", 1600000, 30),
      product(create_id(), "PSU-001", "Seasonic Focus GX-650W Gold", "Power Supply", 1550000, 18),
      product(create_id(), "CAS-001", "NZXT H5 Flow Black", "Casing", 1300000, 10),
      product(create_id(), "CLR-001", "DeepCool AK400 Digital", "Pendingin", 550000, 20)
  };

  int total = sizeof(items) / sizeof(items[0]);
  for (int i = 0; i < total; i++)
  {
    bst = insert_bst(bst, items[i]);
    avl = insert_avl(avl, items[i]);
  }
}
```
- **Cara Kerja**:
  - Array konstan `items` berisi 10 komponen siap pakai.
  - Perulangan `for` memasukkan setiap data ke `bst` dan `avl` secara berurutan.
  - Menjamin kedua struktur data memiliki basis data awal yang identik sesuai ketentuan soal UAS.
