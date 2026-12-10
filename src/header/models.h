#pragma once

#include <string>

struct Menu {
    std::string nama_menu;
    int stok;
    int harga;
};

struct Keranjang {
    std::string nama_menu_keranjang;
    int porsi;
    int harga_menu;
    std::string atasNama;
};

struct ItemPesanan {
    int idMenu;
    std::string namaMenu;
    int hargaSatuan;
    int porsi;
    int subtotal;
};

struct Transaksi {
    std::string no_antrean;
    std::string atasNama;   
    std::string jenisLayanan;
    int jumlahItem;
    int totalHarga;
    int totalBayar;
    std::string metodeBayar;
    std::string statusBayar;
};

struct RingkasanPenjualan {
    int jumlahTransaksi = 0;
    int totalNilaiTransaksi = 0;
    int omzetLunas = 0;
    int nilaiMenungguKonfirmasi = 0;
    int transaksiLunas = 0;
    int transaksiMenungguKonfirmasi = 0;
    int dineIn = 0;
    int takeAway = 0;
    int pembayaranQRIS = 0;
    int pembayaranTunai = 0;
};
