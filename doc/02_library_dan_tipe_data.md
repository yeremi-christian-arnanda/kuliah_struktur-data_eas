# DOKUMENTASI 02: LIBRARY BAWAAN DAN TIPE DATA C++

Dokumen ini membedah semua library bawaan (Standard Template Library) dan tipe data yang digunakan pada kode program.

---

## 1. Library Standar C++

Program ini ditulis menggunakan C++ modern tanpa dependensi pihak ketiga (*third-party*). Library yang digunakan antara lain:

### 1.1. `<iostream>`
- **Fungsi Utama**: Menyediakan aliran data input dan output standar.
- **Komponen yang Dipakai**:
  - `std::cout`: Menampilkan string, angka, dan hasil format ke layar terminal.
  - `std::cin`: Mengambil input dari keyboard pengguna.
  - `std::ws`: Manipulator *whitespace* yang digunakan untuk membersihkan karakter spasi atau enter (`\n`) yang tertinggal di buffer input sebelum perintah pembacaan string dieksekusi.

### 1.2. `<string>`
- **Fungsi Utama**: Mengelola teks dinamis.
- **Komponen yang Dipakai**:
  - `std::string`: Tipe data objek teks yang kapasitas memorinya fleksibel.
  - `std::getline(cin, str)`: Membaca satu baris kalimat utuh sampai pengguna menekan Enter, termasuk karakter spasi di dalam kalimat (misalnya `"Intel Core i5-13400F"`).
  - `std::stoi(str)`: Singkatan dari *String to Integer*. Mengubah teks angka menjadi nilai bilangan bulat bertipe `int`.

### 1.3. `<iomanip>`
- **Fungsi Utama**: Mengatur format dan estetika tampilan output konsol (*I/O Manipulators*).
- **Komponen yang Dipakai**:
  - `std::setw(int n)`: Mengatur lebar kolom sebesar $n$ karakter untuk mencetak data tabel agar lurus rapi.
  - `std::left`: Mengatur perataan teks menjadi rata kiri di dalam kolom yang ditentukan oleh `std::setw`.

### 1.4. `<stdexcept>`
- **Fungsi Utama**: Mendukung mekanisme penanganan kesalahan runtime (*Exception Handling*).
- **Komponen yang Dipakai**:
  - `std::runtime_error`: Kelas dasar untuk merepresentasikan error saat program berjalan. Digunakan saat mendeteksi adanya upaya input kode barang yang duplikat.

---

## 2. Tipe Data yang Digunakan

1. **`int`**: Tipe data bilangan bulat (32-bit). Digunakan untuk menyimpan `id`, harga barang (`price`), stok (`stock`), dan tinggi simpul (`height`).
2. **`bool`**: Tipe data logika yang bernilai `true` atau `false`. Digunakan sebagai nilai kembalian pada fungsi update untuk mengetahui apakah proses berhasil atau gagal.
3. **`string`**: Tipe data teks untuk kode barang (`code`), nama barang (`name`), dan kategori (`category`).
4. **`size_t`**: Tipe integer positif yang digunakan saat melakukan perulangan mengukur panjang string (`a.length()`).
