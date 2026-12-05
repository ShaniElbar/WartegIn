#include "customer.h"
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

#include "../header/utils.h"
#include "../admin/admin.h"

using namespace std;

// ------------- Khusus Kode Customer --------------- //

// Fitur no 3
string NoAntrean(int urutan)
{
    if (urutan < 10) {
        return "A-00" + to_string(urutan);
    } else if (urutan < 100) {
        return "A-0" + to_string(urutan);
    } else {
        return "A-" + to_string(urutan);
    }
}

void prosesBayar(
    vector<ItemPesanan> keranjang,
    int totalBayar,
    const string &jenisLayanan,
    vector<Transaksi> &daftarTransaksiAdmin,
    int &counterAntrean)
{
    Transaksi trx;
}

void rincian(Transaksi trx, int jumlahItem, int total, Keranjang listKeranjang[])
{
    clearScreen();
    garis('=', 40);
    cout << "           RINCIAN PESANAN\n";
    garis('=', 40);
    cout << "No Antrean: " << trx.no_antrean << '\n';
    cout << "Layanan: " << trx.jenisLayanan << '\n';
    cout << "Metode Bayar: " << trx.metodeBayar << '\n';
    cout << "Status: " << trx.statusBayar << '\n';
    garis('-', 40);

    for (int i = 0; i < jumlahItem; i++) {
        cout << left << setw(4) << to_string(i + 1) + "." << setw(20) << listKeranjang[i].nama_menu << right << setw(10) << listKeranjang[i].harga_menu << setw(8) << listKeranjang[i].porsi << endl;
    }

    garis('-', 40);

    cout << "Jumlah: " << trx.jumlahItem << '\n';
    cout << "Total Bayar : " << total << '\n';

    pauseFunc();
}

int pilihLayanan()
{
    int pilihan;
    do {
        clearScreen();
        garis('=', 40);
        cout << "             PILIH LAYANAN\n";
        garis('=', 40);
        cout << "  1. Dine In (Makan di Tempat)\n";
        cout << "  2. Take Away (Bungkus)\n";
        garis('-', 40);
        cout << "  Pilih (1/2): ";
        cin >> pilihan;
        bersihkanEnterBuffer();

        if (pilihan == 1) {
            cout << "\nLayanan dipilih: Makan Di Tempat (Dine In)\n";
            pauseFunc();
        } else if (pilihan == 2) {
            cout << "\nLayanan dipilih: Dibawa Pulang (Take Away)\n";
            pauseFunc();
        } else {
            cout << "\nPilihan Tidak Valid! Masukkan 1 atau 2.\n";
            pauseFunc();
        }
    } while (pilihan < 1 || pilihan > 2); // Mengulang hanya jika input salah

    return pilihan;
}

void detailPesanan(int jumlahItem, int totalHarga, int pilihan)
{
    int metode;
    Transaksi trx;
    urutanAntrean++;
    trx.no_antrean = NoAntrean(urutanAntrean);
    trx.jenisLayanan = pilihan == 1 ? DINE_IN : TAKE_AWAY;
    trx.jumlahItem = jumlahItem;
    trx.totalHarga = totalHarga;
    trx.totalBayar = totalHarga;

    do {
        clearScreen();
        garis('=', 50);
        cout << "            Menu Pembayaran\n";
        garis('=', 50);
        cout << "1. QRIS\n";
        cout << "2. Tunai\n";
        cout << "3. Batal\n";
        cout << "Pilih Metode :";
        cin >> metode;
        bersihkanEnterBuffer();

        if (metode == 1) {
            trx.metodeBayar = QRIS;
            trx.statusBayar = LUNAS;
        } else if (metode == 2)
        {
            trx.metodeBayar = TUNAI;
            trx.statusBayar = MENUNGGU_KONFIRMASI;
        } else if (metode == 3)
        {
            urutanAntrean--;
            cout << "Pesanan Dibatalkan";
            return;
        } else {
            cout << "Pilihan TIdak Valid! Masukan 1, 2 Atau 3 \n";
        }

    } while (metode == 3);

    daftarTransaksiAdmin.push_back(trx);
    rincian(trx, jumlahItem, totalHarga, listKeranjang);
}

void kurangiStok(int jumlahItem)
{
    for (int i = 0; i < jumlahItem; i++) {
        for (int j = 0; j < jumlah_menu; j++)
        {
        }
    }
}

void menuUtama()
{
    int pilihan;

    do {
        clearScreen(); // Bersihkan layar setiap tampilkan Menu Customer
        garis('=', 60);
        cout << "                       MENU CUSTOMER\n";
        garis('=', 60);
        cout << "  1. Lihat Menu dan Mulai Pemesanan\n";
        cout << "  2. Kembali ke Menu Awal\n";
        cout << "  3. Histori Pemesanan\n";
        garis('-', 60);
        cout << "  Pilih menu: ";
        cin >> pilihan;
        bersihkanEnterBuffer();

        if (pilihan == 1) {
            prosesPesan();
        } else if (pilihan == 2) {
            cout << "\nKembali ke menu awal.\n";
        } else if (pilihan == 3) {
            histori();
        } else {
            cout << "\nPilihan tidak valid!\n";
            pauseFunc();
        }

    } while (pilihan != 2);
}

void histori()
{
    clearScreen();
    int nomer = 1;
    int pilihan;
    garis('=', 40);
    cout << "           MENU HISTORI\n";
    garis('-', 40);

    if (daftarTransaksiAdmin.empty()) {
        cout << "Tidak Ada Data Transaksi\n";
    } else {
        for (const auto &trx : daftarTransaksiAdmin) {
            cout << nomer++ << ". ";
            cout << trx.no_antrean << endl;
        }

        cout << "Pilih No: ";
        cin >> pilihan;
        bersihkanEnterBuffer();

        if (pilihan >= 1 && pilihan <= daftarTransaksiAdmin.size()) {
            clearScreen();
            const auto &d = daftarTransaksiAdmin[pilihan - 1];
            garis('=', 50);
            cout << "               " << "No Antrean :" << d.no_antrean << endl;
            garis('=', 50);
            cout << left << setw(10) << "Layanan: " << d.jenisLayanan << endl;
            cout << left << setw(10) << "Status: " << d.statusBayar << endl;
            cout << left << setw(10) << "Jumlah: " << d.jumlahItem << endl;
            cout << left << setw(10) << "Total: " << d.totalBayar << endl;
            garis('=', 50);
            pauseFunc();
        }
    }

    garis('-', 40);

    pauseFunc();
}

void prosesPesan()
{
    int pilihanMenu, porsi;
    int jumlahItem = 0;
    int totalHarga = 0;
    char tambah = 'Y';

    do {
        tampilkanmenu();

        cout << "\nPilih nomor menu: ";
        cin >> pilihanMenu;
        bersihkanEnterBuffer();

        // Validasi nomor menu
        if (pilihanMenu < 1 || pilihanMenu > jumlah_menu) {
            cout << "Nomor menu tidak valid!\n";
            pauseFunc();
            continue;
        }

        // Cek stok
        if (listMenu[pilihanMenu - 1].stok <= 0) {
            cout << "Menu sedang habis!\n";
            pauseFunc();
            continue;
        }

        cout << "Masukkan jumlah porsi: ";
        cin >> porsi;
        bersihkanEnterBuffer();

        // Validasi porsi
        if (porsi < 1) {
            cout << "Jumlah porsi minimal 1!\n";
            pauseFunc();
            continue;
        }

        if (porsi > listMenu[pilihanMenu - 1].stok) {
            cout << "Stok tidak mencukupi!\n";
            pauseFunc();
            continue;
        }

        // Simpan pesanan
        listKeranjang[jumlahItem].nama_menu =
            listMenu[pilihanMenu - 1].nama_menu;

        listKeranjang[jumlahItem].porsi = porsi;

        listKeranjang[jumlahItem].harga_menu =
            listMenu[pilihanMenu - 1].harga;

        int subtotal = porsi * listMenu[pilihanMenu - 1].harga;
        totalHarga += subtotal;
        jumlahItem++;

        cout << "\nPesanan berhasil ditambahkan!\n";
        cout << "Subtotal: Rp" << subtotal << endl;

        cout << "\nTambah menu lain? (Y/N): ";
        cin >> tambah;
        bersihkanEnterBuffer();

    } while (tambah == 'Y' || tambah == 'y');

    // Cek keranjang kosong
    if (jumlahItem == 0) {
        cout << "Keranjang kosong!\n";
        pauseFunc();
        return;
    }

    // Ringkasan pesanan
    clearScreen();

    garis('=', 52);
    cout << "             RINGKASAN PESANAN\n";
    garis('=', 52);

    for (int i = 0; i < jumlahItem; i++) {
        int subtotal = listKeranjang[i].porsi *
                       listKeranjang[i].harga_menu;

        cout << i + 1 << ". "
             << listKeranjang[i].nama_menu
             << " x" << listKeranjang[i].porsi
             << " = Rp" << subtotal << endl;
    }

    garis('-', 52);
    cout << "TOTAL BAYAR: Rp" << totalHarga << endl;
    garis('=', 52);

    pauseFunc();
    detailPesanan(jumlahItem, totalHarga, pilihLayanan());
}
// tampilan menu wartegin
void menuawal()
{
    int pilihan;

    do {
        clearScreen();

        garis('=', 60); //====================================
        cout << "             WARTEG IN\n";
        cout << "        SISTEM PEMESANAN MAKANAN\n";
        garis('=', 60); //====================================
        cout << "  1. Customer (Pemesanan)\n";
        cout << "  2. Admin\n";
        cout << "  3. Keluar\n";
        garis('=', 60);
        cout << "  Pilih menu: ";
        cin >> pilihan;
        bersihkanEnterBuffer();

        switch (pilihan) {
        case 1:
            menuUtama();
            break;

        case 2:
            adminLoginPage();
            break;

        case 3:
            clearScreen();
            cout << "\nTerima kasih telah menggunakan Warteg In.\n";
            break;

        default:
            cout << "\nPilihan tidak valid! Silakan pilih 1, 2, atau 3.\n";
            pauseFunc();
            break;
        }

    } while (pilihan != 3);
}

// ------------- Akhir Khusus Kode Pelanggan -------------- //