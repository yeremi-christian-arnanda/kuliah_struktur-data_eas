# DOKUMENTASI 03: MANAJEMEN MEMORI DAN KONSEP POINTER

Dokumen ini menjelaskan konsep pointer dan manajemen alokasi memori dinamis yang menjadi inti pembentukan struktur data pohon biner.

---

## 1. Konsep Memori Stack vs Heap

Dalam bahasa C++, program menggunakan dua area memori utama:
- **Stack**: Memori otomatis dan berukuran tetap. Variabel lokal di dalam fungsi disimpan di Stack dan otomatis dibersihkan saat fungsi selesai dieksekusi.
- **Heap**: Area memori bebas yang fleksibel. Digunakan ketika ukuran data tidak diketahui sebelumnya atau ketika data harus tetap ada meskipun fungsi pembuatnya sudah selesai berjalan.

---

## 2. Mengapa Pohon Biner Wajib Menggunakan Pointer?

Sebuah pohon tidak menyimpan data secara berurutan dalam array kaku, melainkan menggunakan simpul-simpul terpisah yang dihubungkan melalui **alamat memori** (*pointer*):

```text
               [ Simpul Root ]
                 /          \
      left pointer          right pointer
           /                      \
   [ Simpul Kiri ]          [ Simpul Kanan ]
```

Dengan pointer, simpul baru dapat dibuat kapan saja di memori Heap secara dinamis tanpa batas ukuran array.

---

## 3. Jenis Pointer pada Program

### 3.1. Pointer Biasa (`node *n`)
- **Penjelasan**: Variabel yang menyimpan alamat memori dari simpul `node`.
- **Penggunaan**: Dipakai ketika fungsi hanya membaca data pohon, melakukan traversal, atau melakukan pencarian (contoh: `get_by_code_avl(node *n, ...)`). Fungsi hanya mengakses alamat tersebut tanpa perlu mengubah arah pointer root di pemanggilnya.

### 3.2. Pointer ke Referensi (`node *&root`)
- **Penjelasan**: Simbol `*&` menandakan bahwa yang dikirimkan adalah **referensi langsung** dari variabel pointer pemanggil.
- **Penggunaan**: Dipakai saat pohon pertama kali diisi atau saat terjadi penambahan/penghapusan (contoh: `void seed(node *&bst, node *&avl)`). Jika pointer `root` yang semula bernilai `nullptr` diarahkan ke simpul baru `root = new node(...)`, maka variabel `bst` di fungsi `main()` akan langsung ikut berubah ke alamat simpul baru tersebut.

---

## 4. Alokasi (`new`) dan Dealokasi (`delete`)

- **`new node(p)`**: Meminta sistem operasi untuk menyiapkan blok memori baru di Heap sebesar ukuran `struct node`, memanggil konstruktor, dan mengembalikan alamat memorinya.
- **`delete n`**: Mengembalikan blok memori yang ditempati oleh simpul `n` kembali ke sistem operasi saat simpul tersebut dihapus.
- **Pentingnya `delete`**: Jika simpul dilepas dari pohon tanpa di-`delete`, blok memori tersebut akan tetap terkunci dan tidak bisa digunakan kembali oleh sistem, fenomena ini disebut sebagai **Memory Leak**.
