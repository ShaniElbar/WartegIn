# WartegIn

Program pemesanan makanan mandiri dan pengelolaan operasional kasir warteg berbasis terminal (*Command Line Interface*). Proyek ini dikembangkan untuk memenuhi tugas **Project Based Learning (PBL)** mata kuliah **Algoritma dan Pemrograman**, Jurusan Teknik Informatika dan Komputer, **Politeknik Negeri Jakarta (2026)**.

## Fitur Utama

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

## Cara Menjalankan Program

1. *Clone repository* ini:
   ```bash
   git clone [https://github.com/username-kalian/wartegin.git](https://github.com/username-kalian/wartegin.git)
   cd wartegin
