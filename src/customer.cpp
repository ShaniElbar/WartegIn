#include "header/customer.h"
#include "header/admin.h"
#include "header/app_data.h"
#include "header/utils.h"
#include <iomanip>
#include <iostream>
#include <list>
#include <string>
#include <vector>

using namespace std;

// ------------- Khusus Kode Customer --------------- //


string NoAntrean(int urutan) {
    if (urutan < 10) {
        return "A-00" + to_string(urutan);
    } else if (urutan < 100) {
        return "A-0" + to_string(urutan);
    } else {
        return "A-" + to_string(urutan);
    }
}

void rincian(Transaksi trx, int jumlahItem, int total,
             Keranjang listKeranjang[]) {
    clearScreen();
    garis('=', 40);
    cout << "           RINCIAN PESANAN\n";
    garis('=', 40);
    cout << "No Antrean  : " << trx.no_antrean << '\n';
    cout << "Atas Nama   : " << trx.atasNama << '\n';
    cout << "Layanan     : " << trx.jenisLayanan << '\n';
    cout << "Metode Bayar: " << trx.metodeBayar << '\n';
    cout << "Status      : " << trx.statusBayar << '\n';
    garis('-', 40);

    for (int i = 0; i < jumlahItem; i++) {
        cout << left << setw(4) << to_string(i + 1) + "." << setw(20)
        << listKeranjang[i].nama_menu_keranjang << right << setw(10)
        << listKeranjang[i].harga_menu << setw(8) << listKeranjang[i].porsi
        << endl;
    }

    garis('-', 40);

    cout << "Jumlah: " << trx.jumlahItem << '\n';
    cout << "Total Bayar : " << total << '\n';
    garis('=', 40);

    pauseFunc();
}

int pilihLayanan() {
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

void detailPesanan(int jumlahItem, int totalHarga, int pilihan, string atasNama) {
    int metode;
    Transaksi trx;
    urutanAntrean++;
    trx.no_antrean = NoAntrean(urutanAntrean);
    trx.jenisLayanan = pilihan == 1 ? DINE_IN : TAKE_AWAY;
    trx.jumlahItem = jumlahItem;
    trx.totalBayar = totalHarga;
    trx.atasNama = atasNama;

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
        } else if (metode == 2) {
            trx.metodeBayar = TUNAI;
            trx.statusBayar = MENUNGGU_KONFIRMASI;
        } else if (metode == 3) {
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

void menuUtama() {
    int pilihan;

    do {
        clearScreen(); // Bersihkan layar setiap tampilkan Menu Customer
        garis('=', 60);
        cout << "                       MENU CUSTOMER\n";
        garis('=', 60);
        cout << "  1. Lihat Menu dan Mulai Pemesanan\n";
        cout << "  2. Kembali ke Menu Awal\n";
        garis('-', 60);
        cout << "  Pilih menu: ";
        cin >> pilihan;
        bersihkanEnterBuffer();

        if (pilihan == 1) {
            prosesPesan();
        } else if (pilihan == 2) {
            menuawal();
        } else {
            cout << "\nPilihan tidak valid!\n";
            pauseFunc();
        }

    } while (pilihan != 2);
}

// Fungsi tampilan daftar menu
void tampilkanmenu() {
    clearScreen(); // Menggunakan clearScreen() agar konsisten dengan utils.h

    garis('=', 53);
    cout << "                DAFTAR MENU WARTEGIN\n";
    garis('=', 53);
    cout << "No\tNama Menu\t\tHarga\t\tStok\n";
    garis('-', 53);

    for (int i = 0; i < jumlah_menu; i++) {
        cout << i + 1 << "\t" << listMenu[i].nama_menu << "\t\t"
             << "Rp" << listMenu[i].harga << "\t\t";

        if (listMenu[i].stok > 0) {
            cout << listMenu[i].stok << endl;
        } else {
            cout << "Habis" << endl;
        }
    }
    garis('=', 53);
}

void prosesPesan() {
    int pilihanMenu, porsi;
    int jumlahItem = 0;
    int totalHarga = 0;
    string atasNama;
    char tambah = 'Y';

    // Masukan Nama
    while (true) {
        clearScreen();
        cout << "Ketik nama lalu Enter, atau ketik 0 untuk keluar\n";
        cout << "Atas Nama Pesanan : ";
        getline(cin, atasNama);

        if (atasNama == "0") {
            clearScreen();
            menuUtama();
        }

        if (atasNama.empty()) {
            cout << "\nNama tidak boleh kosong! Tekan Enter untuk ulang...";
            cin.get();
            continue;
        }

        clearScreen();
        cout << "Lanjutkan sebagai " << atasNama << "?\n";
        cout << "(y = Ya / n = Ulang / 0 = Keluar) : ";

        string pilihan;
        getline(cin, pilihan);

        if (pilihan == "0") {
            clearScreen();
            return;
        }
        if (pilihan == "y" || pilihan == "Y") {
            clearScreen();
            break;
        }
        
    }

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

        int duplikatMenu = checkIsItemAvailableInCart(listMenu[pilihanMenu - 1].nama_menu);

        if (duplikatMenu >= 0) {
            listKeranjang[duplikatMenu].porsi += porsi;
        } else {
            listKeranjang[jumlahItem].nama_menu_keranjang = listMenu[pilihanMenu - 1].nama_menu;
            listKeranjang[jumlahItem].porsi = porsi;
            listMenu[pilihanMenu - 1].stok -= porsi;
            listKeranjang[jumlahItem].harga_menu = listMenu[pilihanMenu - 1].harga;
            jumlahItem++;
        }

        int subtotal = porsi * listMenu[pilihanMenu - 1].harga;
        totalHarga += subtotal;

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
    cout << "Nama Pemesan : " << atasNama << endl;
    garis('-', 52);
    for (int i = 0; i < jumlahItem; i++) {
        int subtotal = listKeranjang[i].porsi * listKeranjang[i].harga_menu;

        cout << i + 1 << ". " << listKeranjang[i].nama_menu_keranjang << " x"
             << listKeranjang[i].porsi << " = Rp" << subtotal << endl;
    }

    garis('-', 52);
    cout << "TOTAL BAYAR: Rp" << totalHarga << endl;
    garis('=', 52);

    pauseFunc();
    detailPesanan(jumlahItem, totalHarga, pilihLayanan(), atasNama);
}

int checkIsItemAvailableInCart(string nama_menu) {
    int legthKeranjang = sizeof(listKeranjang) / sizeof(listKeranjang[0]);

    for (int i = 0; i < legthKeranjang; i++) {
        if (listKeranjang[i].nama_menu_keranjang == nama_menu) return i;
    }

    return -1;
}

// Fungsi tampilan daftar menu
// void tampilkanmenu() {
//     clearScreen(); // Menggunakan clearScreen() agar konsisten dengan utils.h
//
//     garis('=', 53);
//     cout << "                DAFTAR MENU WARTEGIN\n";
//     garis('=', 53);
//     cout << "No\tNama Menu\t\tHarga\t\tStok\n";
//     garis('-', 53);
//
//     for (int i = 0; i < jumlah_menu; i++) {
//         cout << i + 1 << "\t" << listMenu[i].nama_menu << "\t\t"
//              << "Rp" << listMenu[i].harga << "\t\t";
//
//         if (listMenu[i].stok > 0) {
//             cout << listMenu[i].stok << endl;
//         } else {
//             cout << "Habis" << endl;
//         }
//     }
//     garis('=', 53);
// }

// tampilan menu wartegin
void menuawal() {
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