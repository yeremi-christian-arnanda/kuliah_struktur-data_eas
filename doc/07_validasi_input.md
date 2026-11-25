# DOKUMENTASI 07: VALIDASI INPUT PENGGUNA

Dokumen ini membedah modul pembacaan dan validasi input pada file `src/handler/input.validator.hpp`.

---

## 1. Filosofi Validasi Logika Bersih

Dalam sistem aplikasi konsol (CLI), input dari pengguna rentan terhadap kesalahan, seperti:
- Karakter *newline* sisa dari perintah sebelumnya yang menyebabkan input teks terlewati secara otomatis.
- Nilai angka yang tidak masuk akal secara logika bisnis (misal harga atau stok bernilai negatif).

Modul `input.validator.hpp` dirancang untuk menangani masalah tersebut secara ringkas dan berbasis logika.

---

## 2. Bedah Fungsi Baris Demi Baris

### 2.1. Input String Wajib (`input_string`)
```cpp
static string input_string(const string &msg)
{
  string val;
  cout << msg;
  std::getline(cin >> std::ws, val);
  return val;
}
```
- **Cara Kerja**:
  - `cout << msg`: Mencetak label petunjuk (misal: `"Kode     : "`).
  - `cin >> std::ws`: Membuang sisa spasi atau Enter yang tertinggal di antrean keyboard sebelumnya.
  - `std::getline(..., val)`: Mengambil seluruh teks hingga akhir baris, sehingga teks berspasi seperti `"NVIDIA RTX 4060 8GB"` terbaca utuh.

---

### 2.2. Input String Opsional (`input_string_opt`)
```cpp
static string input_string_opt(const string &msg)
{
  string val;
  cout << msg;
  std::getline(cin, val);
  return val;
}
```
- **Cara Kerja**: Digunakan pada saat pengguna memperbarui data (Update). Jika pengguna hanya menekan tombol Enter, fungsi mengembalikan string kosong `""` sebagai tanda bahwa nilai teks yang lama tidak ingin diubah.

---

### 2.3. Input Integer dengan Validasi Non-Negatif (`input_int`)
```cpp
static int input_int(const string &msg)
{
  int val = 0;
  while (true)
  {
    cout << msg;
    cin >> val;

    if (val < 0)
    {
      cout << "Nilai tidak boleh negatif. Coba lagi.\n\n";
      continue;
    }

    return val;
  }
}
```
- **Cara Kerja**:
  - Menggunakan perulangan `while (true)`.
  - Membaca angka langsung dengan `cin >> val`.
  - **Validasi Logika**: Nilai harga barang dan stok barang tidak boleh bernilai negatif ($<0$). Jika negatif, program menampilkan peringatan dan meminta input ulang.

---

### 2.4. Input Integer Opsional (`input_int_opt`)
```cpp
static int input_int_opt(const string &msg)
{
  string val;
  cout << msg;
  std::getline(cin, val);

  if (val.empty())
  {
    return -1;
  }

  int num = std::stoi(val);
  if (num < 0)
  {
    return -1;
  }

  return num;
}
```
- **Cara Kerja**:
  - Membaca masukan sebagai string terlebih dahulu.
  - Jika kosong (`val.empty()`), fungsi mengembalikan `-1` sebagai penanda bahwa data lama dipertahankan.
  - Jika diisi angka, teks dikonversi ke integer dengan `std::stoi(val)` dan dikembalikan.
