#include "admin.h"
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "../customer/customer.h"
#include "../header/utils.h"

using namespace std;

// ----------------- Khusus Kode Admin -------------------- //
void adminLoginPage() {
    string username;
    string password;
    const int MAXPERCOBAAN = 5;
    int i = 1;

    while (i <= MAXPERCOBAAN) {
        clearScreen();
        garis('=', 52);
        cout << "\t\tAdmin Page Login" << endl;
        garis('=', 52);
        cout << "Masukan Username : ";
        cin >> username;
        bersihkanEnterBuffer();
        cout << "Masukan Password : ";
        password = inputPassword();
        cout << "\n";

        bool apakahBenarCredentialnya = loginValidasi(username, password);

        if (apakahBenarCredentialnya) {
            adminMenuPage();
            break;
        } else {
            cout << "Username atau password salah!" << endl;
            cout << "Percobaan tersisa: " << MAXPERCOBAAN - i << endl;
            pauseFunc();
            i++;
        }
    }
}

bool loginValidasi(string username, string password) {
    return (username == USERNAME_ADMIN && password == PASSWORD_ADMIN);
}

void adminMenuPage() {
    int pilihan;

    do {
        clearScreen();

        garis('=', 60); //====================================
        cout << "             WARTEG IN\n";
        cout << "        Dashboard Admin\n";
        garis('=', 60); //====================================
        cout << "  1. Lihat Menu \n";
        cout << "  2. Ubah Menu\n";
        cout << "  3. Tambah Menu\n";
        cout << "  4. Hapus Menu\n";
        cout << "  5. Atur Stok Menu\n";
        cout << "  6. Laporan Penjualan\n";
        cout << "  7. Keluar\n";
        garis('=', 60); //------------------------------------
        cout << "  Pilih menu: ";
        cin >> pilihan;
        bersihkanEnterBuffer();

        switch (pilihan) {
        case 1:
            tampilkanmenu();
            pauseFunc();
            break;

        case 2:
            ubahMenuPage();
            break;

        case 3:
            tambahMenuPage();
            break;

        case 4:
            hapusMenuPage();
            break;

        case 5:
            aturStokMenu();
            break;

        case 6:
            tampilkanLaporanPenjualan();
            break;

        case 7:
            clearScreen();
            cout << "\nBerhasil keluar dari dashboard admin.\n";
            break;

        default:
            cout << "\nPilihan tidak valid! Silakan pilih 1, 2, atau 3.\n";
            pauseFunc();
            break;
        }

    } while (pilihan != 7);
}

void ubahMenuPage() {
    int id_menu = -1;

    tampilkanmenu();

    cout << "\nPilih nomor menu yang ingin diubah: ";
    if (!(cin >> id_menu)) {
        cin.clear();
        bersihkanEnterBuffer();
        cout << "Input harus berupa angka!\n";
        return;
    }

    bersihkanEnterBuffer();

    int index = id_menu - 1;
    if (index < 0 || index >= jumlah_menu) {
        cout << "Nomor menu tidak valid!\n";
        return;
    }

    // Salin data saat ini sebagai nilai default
    Menu dataBaru = listMenu[index];
    string input;

    cout << "\n(Kosongkan / tekan Enter jika tidak ingin mengubah)\n";

    cout << "Nama menu [" << dataBaru.nama_menu << "] : ";
    getline(cin, input);
    if (!input.empty()) {
        dataBaru.nama_menu = input;
    }

    cout << "Stok [" << dataBaru.stok << "]           : ";
    getline(cin, input);
    if (!input.empty()) {
        try {
            dataBaru.stok = stoi(input);
        } catch (...) {
            cout << "Input stok tidak valid, tetap memakai nilai lama.\n";
        }
    }

    cout << "Harga [" << dataBaru.harga << "]        : ";
    getline(cin, input);
    if (!input.empty()) {
        try {
            dataBaru.harga = stoi(input);
        } catch (...) {
            cout << "Input harga tidak valid, tetap memakai nilai lama.\n";
        }
    }

    clearScreen();

    if (ubahMenu(index, dataBaru)) {
        cout << "\nMenu berhasil diperbarui!\n";
    } else {
        cout << "\nTerjadi kesalahan saat mengubah menu!\n";
    }
}

bool ubahMenu(int id_menu, Menu data_baru) {
    if (id_menu >= 0 && id_menu < jumlah_menu) {
        listMenu[id_menu] = data_baru;
        return true;
    }

    return false;
}

void tambahMenuPage() {
    char mauLagi;

    while (true) {
        clearScreen();
        garis('=', 60);
        cout << "                       TAMBAH MENU\n";
        garis('=', 60);

        if (jumlah_menu >= MAX_MENU) {
            cout << "Kapasitas menu sudah penuh (Maksimal " << MAX_MENU
                 << " menu)!\n";
            pauseFunc();
            break;
        }

        Menu menuBaru;
        string input;

        cout << "Masukkan Nama Menu : ";
        getline(cin, menuBaru.nama_menu);

        if (menuBaru.nama_menu.empty()) {
            cout << "\nNama menu tidak boleh kosong! Silakan ulangi.\n";
            pauseFunc();
            continue;
        }

        bool sudahAda = false;
        for (int i = 0; i < jumlah_menu; i++) {
            if (listMenu[i].nama_menu == menuBaru.nama_menu) {
                sudahAda = true;
                break;
            }
        }

        if (sudahAda) {
            cout << "\nMenu '" << menuBaru.nama_menu
                 << "' sudah ada di daftar!\n";
            pauseFunc();
            continue;
        }

        cout << "Masukkan Harga     : Rp";
        getline(cin, input);
        try {
            menuBaru.harga = stoi(input);
        } catch (...) {
            cout << "\nInput harga harus berupa angka! Silakan ulangi.\n";
            pauseFunc();
            continue;
        }

        cout << "Masukkan Stok      : ";
        getline(cin, input);
        try {
            menuBaru.stok = stoi(input);
        } catch (...) {
            cout << "\nInput stok harus berupa angka! Silakan ulangi.\n";
            pauseFunc();
            continue;
        }

        if (menuBaru.harga <= 0 || menuBaru.stok < 0) {
            cout << "\nHarga harus lebih dari 0 dan stok tidak boleh minus!\n";
            pauseFunc();
            continue;
        }

        listMenu[jumlah_menu] = menuBaru;
        jumlah_menu++;

        clearScreen();
        loadingSpinner(3);
        clearScreen();

        tampilkanmenu();
        cout << "\nMenu '" << menuBaru.nama_menu << "' berhasil ditambahkan!\n";

        while (true) {
            cout << "Ingin tambah kembali? (Y/N): ";
            cin >> mauLagi;
            bersihkanEnterBuffer();

            if (mauLagi == 'y' || mauLagi == 'Y' || mauLagi == 'n' ||
                mauLagi == 'N') {
                break;
            }
            cout << "Pilihan tidak valid! Ketik Y untuk ya atau N untuk "
                    "keluar.\n";
        }

        if (mauLagi == 'n' || mauLagi == 'N') {
            break;
        }
    }
}
// ----------------- Hapus menu admin ----------------- //
void hapusMenuPage() {
    int pilihan;
    char konfirmasi;

    tampilkanmenu();

    cout << "\nPilih nomor menu yang ingin dihapus: ";
    cin >> pilihan;
    bersihkanEnterBuffer();

    if (pilihan < 1 || pilihan > jumlah_menu) {
        cout << "\nNomor menu tidak valid!\n";
        pauseFunc();
        return;
    }

    cout << "\nHapus menu " << listMenu[pilihan - 1].nama_menu << "? (Y/N): ";
    cin >> konfirmasi;
    bersihkanEnterBuffer();

    if (konfirmasi == 'Y' || konfirmasi == 'y') {
        for (int i = pilihan - 1; i < jumlah_menu - 1; i++) {
            listMenu[i] = listMenu[i + 1];
        }

        jumlah_menu--;

        cout << "\nMenu berhasil dihapus!\n";
    } else {
        cout << "\nPenghapusan dibatalkan.\n";
    }

    pauseFunc();
}

void aturStokMenu() {
    int pilihMenu;
    int stokBaru;
    char isAgain;
    while (true) {
        tampilkanmenu();
        cout << "Pilih Menu Yang Stoknya Ingin Di Ubah : ";
        cin >> pilihMenu;
        bersihkanEnterBuffer();

        if (pilihMenu < 1 || pilihMenu > jumlah_menu) {
            cout << "\nNomor menu tidak valid!\n";
            pauseFunc();
            continue;
        }

        cout << "Masukan Stok baru : ";
        cin >> stokBaru;
        bersihkanEnterBuffer();

        pilihMenu--;
        listMenu[pilihMenu].stok = stokBaru;

        loadingSpinner(2);

        clearScreen();
        tampilkanmenu();

        while (true) {
            cout << "Ingin tambah kembali? (Y/N): ";
            cin >> isAgain;
            bersihkanEnterBuffer();

            if (isAgain == 'y' || isAgain == 'Y' || isAgain == 'n' ||
                isAgain == 'N') {
                break;
            }

            cout << "Pilihan tidak valid! Ketik Y untuk ya atau N untuk "
                    "keluar.\n";
        }

        if (isAgain == 'n' || isAgain == 'N') {
            break;
        }
    }
}

RingkasanPenjualan hitungLaporanPenjualan() {
    RingkasanPenjualan ringkasan;

    for (const auto &trx : daftarTransaksiAdmin) {
        ringkasan.jumlahTransaksi++;
        ringkasan.totalNilaiTransaksi += trx.totalBayar;

        if (trx.statusBayar == LUNAS) {
            ringkasan.transaksiLunas++;
            ringkasan.omzetLunas += trx.totalBayar;
        } else if (trx.statusBayar == MENUNGGU_KONFIRMASI) {
            ringkasan.transaksiMenungguKonfirmasi++;
            ringkasan.nilaiMenungguKonfirmasi += trx.totalBayar;
        }

        if (trx.jenisLayanan == "Dine In") {
            ringkasan.dineIn++;
        } else if (trx.jenisLayanan == "Take Away") {
            ringkasan.takeAway++;
        }

        if (trx.metodeBayar == QRIS) {
            ringkasan.pembayaranQRIS++;
        } else if (trx.metodeBayar == TUNAI) {
            ringkasan.pembayaranTunai++;
        }
    }

    return ringkasan;
}

void tampilkanLaporanPenjualan() {
    clearScreen();
    garis('=', 52);
    cout << "             LAPORAN PENJUALAN\n";
    cout << "                Sesi Berjalan\n";
    garis('=', 52);

    const RingkasanPenjualan ringkasan = hitungLaporanPenjualan();
    if (ringkasan.jumlahTransaksi == 0) {
        cout << "Belum ada transaksi.\n";
        garis('=', 52);
        pauseFunc();
        return;
    }

    cout << "Jumlah transaksi             : " << ringkasan.jumlahTransaksi
         << '\n';
    cout << "Total nilai transaksi        : Rp" << ringkasan.totalNilaiTransaksi
         << '\n';
    cout << "Rata-rata per transaksi      : Rp"
         << ringkasan.totalNilaiTransaksi / ringkasan.jumlahTransaksi << '\n';
    cout << "Omzet transaksi lunas        : Rp" << ringkasan.omzetLunas << " ("
         << ringkasan.transaksiLunas << " transaksi)\n";
    cout << "Nilai menunggu konfirmasi    : Rp"
         << ringkasan.nilaiMenungguKonfirmasi << " ("
         << ringkasan.transaksiMenungguKonfirmasi << " transaksi)\n";
    garis('-', 52);
    cout << "Dine In                      : " << ringkasan.dineIn
         << " transaksi\n";
    cout << "Take Away                    : " << ringkasan.takeAway
         << " transaksi\n";
    cout << "Pembayaran QRIS              : " << ringkasan.pembayaranQRIS
         << " transaksi\n";
    cout << "Pembayaran Tunai             : " << ringkasan.pembayaranTunai
         << " transaksi\n";
    garis('=', 52);
    pauseFunc();
}

// ----------------- Akhir Khusus Kode Admin ----------------- //