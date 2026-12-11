# WartegIn

Program pemesanan makanan mandiri dan pengelolaan operasional kasir warteg berbasis terminal (*Command Line Interface*). Proyek ini dikembangkan untuk memenuhi tugas **Project Based Learning (PBL)** mata kuliah **Algoritma dan Pemrograman**, Jurusan Teknik Informatika dan Komputer, **Politeknik Negeri Jakarta (2026)**.

## 👥 Anggota Kelompok 2 (TI 1A)

| No. | Nama Anggota | NIM | Inisial |
| :---: | :--- | :---: | :---: |
| 1 | Raditya Dwi Effendy | 2607411054 | `RE` |
| 2 | Dwiki Novaturrahman | 2607411079 | `DN` |
| 3 | Muhammad Fayaz Rizki | 2607411057 | `MF` |
| 4 | Chaeza Ibnu Akbar | 2607411006 | `CI` |
| 5 | Abid Rahmat Maulana | 2607411058 | `AR` |
| 6 | Agung Yonisa Putra | 2607411086 | `AY` |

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
## Setup CMake & Run — WartegIn

**1. Install CMake**
Buka **PowerShell** di folder project `WartegIn`, lalu jalankan:
```powershell
winget install -e --id Kitware.CMake
```
⚠️ *Tutup dan buka ulang PowerShell setelah selesai install agar `cmake` terbaca.*

**2. Cek Compiler (`g++` & `mingw32-make`)**
Pastikan keduanya memunculkan versi tanpa error:
```powershell
g++ --version; mingw32-make --version
```

**3. Build & Run**
```powershell
Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
./build/WartegIn.exe
```

**🔄 Kalau habis edit kode, cukup jalankan:**
```powershell
cmake --build build; if ($?) { ./build/WartegIn.exe }
```
