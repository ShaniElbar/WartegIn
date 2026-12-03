# WartegIn

Program pemesanan makanan mandiri dan pengelolaan operasional kasir warteg berbasis terminal (*Command Line Interface*). Proyek ini dikembangkan untuk memenuhi tugas **Project Based Learning (PBL)** mata kuliah **Algoritma dan Pemrograman**, Jurusan Teknik Informatika dan Komputer, **Politeknik Negeri Jakarta (2026)**.

## 👥 Anggota Kelompok 2 (TI 1A)

| No. | Nama Anggota | NIM | Inisial |
| :---: | :--- | :---: | :---: |
| 1 | Raditya Dwi Effendy | 2607411054 | `RE` |
| 2 | Dwiki Novaturrahman | 2607411079 | `DN` |
| 3 | Muhammad Fayaz Rizki | 2607411057 | `MFR` |
| 4 | Chaeza Ibnu Akbar | 2607411006 | `CIA` |
| 5 | Abid Rahmat Maulana | 2607411058 | `ARM` |
| 6 | Agung Yonisa Putra | 2607411086 | `AYP` |

## ⚙️ Fitur Utama

### 1. Pelanggan (Customer)
* **Daftar Menu & Harga:** Menampilkan daftar makanan/minuman beserta harga dan menyaring menu yang berstatus *Habis*.
* **Keranjang Pesanan:** Memilih menu, menentukan jumlah porsi, dan menghitung subtotal serta total pembayaran secara otomatis.
* **Jenis Layanan:** Opsi penyajian **Makan di tempat** atau **Dibawa pulang**.
* **Metode Pembayaran:** Mendukung pembayaran **Cash** (menunggu konfirmasi kasir) dan simulasi **QRIS** (otomatis lunas).
* **Nomor Antrean & Struk:** Membuat nomor pesanan otomatis dan mencetak bukti transaksi.

### 2. Admin (Pemilik / Kasir)
* **Autentikasi Login:** Akses khusus admin menggunakan username dan password.
* **Pengelolaan Menu:** Menambah dan menghapus daftar menu makanan/minuman beserta harganya.
* **Pengelolaan Ketersediaan:** Mengubah status stok menu menjadi **Siap** atau **Habis**.
* **Konfirmasi Pembayaran:** Memperbarui status pembayaran pesanan pelanggan berdasarkan nomor antrean.
* **Laporan Keuangan:** Mencatat pemasukan, pengeluaran, dan menampilkan rekap total keuangan.

## 💻 Cara Menjalankan Program

1. *Clone repository* ini:
   ```bash
   git clone [https://github.com/ShaniElbar/WartegIn.git](https://github.com/ShaniElbar/WartegIn.git)
   cd WartegIn
   ```
2. *Compile* file `main.cpp` menggunakan compiler C++ (`g++`):
   ```bash
   g++ main.cpp -o wartegin
   ```
3. Jalankan program:
   * **Windows:** `wartegin.exe`
   * **Linux/Mac:** `./wartegin`

## 🌿 Branch Repository

* `main` : Menyimpan versi program final yang sudah stabil dan siap demo.
* `develop` : Digunakan untuk proses integrasi, penggabungan, dan pengujian kode dari seluruh anggota kelompok.
* `feat/*` : *Branch* pengerjaan fitur masing-masing anggota yang dibuat dari `develop`.

## 📝 Format Commit

Setiap anggota diwajibkan menggunakan format pesan *commit* yang konsisten:

`INISIAL : DESKRIPSI PERUBAHAN`

Contoh:

```text
RE : Menambahkan fitur keranjang pesanan
DN : Membuat tampilan daftar menu
MFR : Menambahkan rekap laporan keuangan
CIA : Mengubah status ketersediaan menu
ARM : Menambahkan autentikasi login admin
AYP : Membuat cetak struk pembayaran
```

## 🔄 Alur Pengembangan

1. Setiap anggota menarik pembaruan terbaru dari *branch* `develop` dan berpindah ke *branch* `feat/*` masing-masing.
2. Setiap anggota mengerjakan fitur pada *branch* masing-masing tanpa mengubah struktur variabel global utama.
3. Setiap perubahan dicatat menggunakan *commit* sesuai format dan di-*push* ke *branch* masing-masing.
4. Perubahan digabungkan ke *branch* `develop` melalui **Pull Request** untuk diperiksa dan diuji bersama.
5. Setelah seluruh fitur terintegrasi dan berjalan tanpa *error*, *branch* `develop` digabungkan ke `main`.

## 🎓 Mata Kuliah

**Algoritma dan Pemrograman** — Jurusan Teknik Informatika dan Komputer, Politeknik Negeri Jakarta.
