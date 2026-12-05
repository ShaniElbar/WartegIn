// dr lib C++ langsung
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <cstdlib> // Wajib untuk system("clear") dan system("pause")

// Dr lib buatan sendiri
#include "header/utils.h"

using namespace std;

// simpan struct disini

struct Menu
{
    string nama_menu;
    int stok;
    int harga;
};

struct Keranjang
{
    string nama_menu;
    int porsi;
    int harga_menu;
};

struct ItemPesanan
{
    int idMenu;
    string namaMenu;
    int hargaSatuan;
    int porsi;
    int subtotal;
};

struct Transaksi
{
    string no_antrean;
    string jenisLayanan;
    int jumlahItem;
    int totalHarga;
    int totalBayar;
    string metodeBayar;
    string statusBayar;
};

struct RingkasanPenjualan
{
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

/// deklarasi fungsi di awal baris biar dikenali ges jadi kalau fungsinya mau di letakin dimanapun
// mau itu di antartika atau depok biar gak error fungsi tidak di kenali gitu
void tampilkanmenu();
void detailPesanan(int jumlahItem, int totalHarga, int pilihan);
void menuUtama();
void prosesPesan();
void menuawal();
int pilihLayanan();
void adminLoginPage();
bool loginValidasi(string username, string password);
bool ubahMenu(int id_menu, Menu data_baru);
void ubahMenuPage();
void tampilkanMenuUtama();
void adminMenuPage();
void tambahMenuPage();
void hapusMenuPage();
void aturStokMenu();
void histori();
void rincian(Transaksi trx, int jumlahItem, int total, Keranjang listKeranjang[]);
RingkasanPenjualan hitungLaporanPenjualan();
void tampilkanLaporanPenjualan();

/////////////////////////////

const string USERNAME_ADMIN = "admin";
const string PASSWORD_ADMIN = "password123";
const int MAX_MENU = 100;

// payment available
const string QRIS = "QRIS";
const string TUNAI = "Tunai";

// status transaksi
const string LUNAS = "Lunas";
const string MENUNGGU_KONFIRMASI = "Menunggu Konfirmasi"; // Pending

// jenis layanan
const string DINE_IN = "Dine In"; // makan di tempat
const string TAKE_AWAY = "Take Away";

vector<Transaksi> daftarTransaksiAdmin;
int urutanAntrean = 0;

Menu listMenu[MAX_MENU] = {
    {"Nasi Putih", 50, 4000},
    {"Ayam Goreng", 15, 10000},
    {"Ayam Bakar", 12, 11000},
    {"Lele Goreng", 15, 9000},
    {"Tongkol Balado", 20, 7000},
    {"Telor Dadar", 25, 5000},
    {"Telor Balado", 20, 5000},
    {"Orek Tempe", 30, 3000},
    {"Sayur Asem", 20, 4000},
    {"Sayur Sop", 20, 4000},
    {"Usus Goreng", 20, 3000},
    {"Kerupuk Putih", 40, 2000},
    {"Es Teh Manis", 35, 3500}};

int jumlah_menu = 13;

Keranjang listKeranjang[100]; // Diberi kapasitas 100 agar tidak error compile

// Fungsi tampilan daftar menu
void tampilkanmenu()
{
    clearScreen(); // Menggunakan clearScreen() agar konsisten dengan utils.h

    garis('=', 53);
    cout << "                DAFTAR MENU WARTEGIN\n";
    garis('=', 53);
    cout << "No\tNama Menu\t\tHarga\t\tStok\n";
    garis('-', 53);

    for (int i = 0; i < jumlah_menu; i++)
    {
        cout << i + 1 << "\t"
             << listMenu[i].nama_menu << "\t\t"
             << "Rp" << listMenu[i].harga << "\t\t";

        if (listMenu[i].stok > 0)
        {
            cout << listMenu[i].stok << endl;
        }
        else
        {
            cout << "Habis" << endl;
        }
    }
    garis('=', 53);
}

// ------------- Khusus Kode Customer --------------- //

// Fitur no 3
/////////// fucking bitch ass up

string NoAntrean(int urutan)
{
    if (urutan < 10)
    {
        return "A-00" + to_string(urutan);
    }
    else if (urutan < 100)
    {
        return "A-0" + to_string(urutan);
    }
    else
    {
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

    for (int i = 0; i < jumlahItem; i++)
    {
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
    do
    {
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

        if (pilihan == 1)
        {
            cout << "\nLayanan dipilih: Makan Di Tempat (Dine In)\n";
            pauseFunc();
        }
        else if (pilihan == 2)
        {
            cout << "\nLayanan dipilih: Dibawa Pulang (Take Away)\n";
            pauseFunc();
        }
        else
        {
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

    do
    {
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

        if (metode == 1)
        {
            trx.metodeBayar = QRIS;
            trx.statusBayar = LUNAS;
        }
        else if (metode == 2)
        {
            trx.metodeBayar = TUNAI;
            trx.statusBayar = MENUNGGU_KONFIRMASI;
        }
        else if (metode == 3)
        {
            urutanAntrean--;
            cout << "Pesanan Dibatalkan";
            return;
        }
        else
        {
            cout << "Pilihan TIdak Valid! Masukan 1, 2 Atau 3 \n";
        }

    } while (metode == 3);

    daftarTransaksiAdmin.push_back(trx);
    rincian(trx, jumlahItem, totalHarga, listKeranjang);
}

RingkasanPenjualan hitungLaporanPenjualan()
{
    RingkasanPenjualan ringkasan;

    for (const auto &trx : daftarTransaksiAdmin)
    {
        ringkasan.jumlahTransaksi++;
        ringkasan.totalNilaiTransaksi += trx.totalBayar;

        if (trx.statusBayar == LUNAS)
        {
            ringkasan.transaksiLunas++;
            ringkasan.omzetLunas += trx.totalBayar;
        }
        else if (trx.statusBayar == MENUNGGU_KONFIRMASI)
        {
            ringkasan.transaksiMenungguKonfirmasi++;
            ringkasan.nilaiMenungguKonfirmasi += trx.totalBayar;
        }

        if (trx.jenisLayanan == "Dine In")
        {
            ringkasan.dineIn++;
        }
        else if (trx.jenisLayanan == "Take Away")
        {
            ringkasan.takeAway++;
        }

        if (trx.metodeBayar == QRIS)
        {
            ringkasan.pembayaranQRIS++;
        }
        else if (trx.metodeBayar == TUNAI)
        {
            ringkasan.pembayaranTunai++;
        }
    }

    return ringkasan;
}

void tampilkanLaporanPenjualan()
{
    clearScreen();
    garis('=', 52);
    cout << "             LAPORAN PENJUALAN\n";
    cout << "                Sesi Berjalan\n";
    garis('=', 52);

    const RingkasanPenjualan ringkasan = hitungLaporanPenjualan();
    if (ringkasan.jumlahTransaksi == 0)
    {
        cout << "Belum ada transaksi.\n";
        garis('=', 52);
        pauseFunc();
        return;
    }

    cout << "Jumlah transaksi             : " << ringkasan.jumlahTransaksi << '\n';
    cout << "Total nilai transaksi        : Rp" << ringkasan.totalNilaiTransaksi << '\n';
    cout << "Rata-rata per transaksi      : Rp"
         << ringkasan.totalNilaiTransaksi / ringkasan.jumlahTransaksi << '\n';
    cout << "Omzet transaksi lunas        : Rp" << ringkasan.omzetLunas
         << " (" << ringkasan.transaksiLunas << " transaksi)\n";
    cout << "Nilai menunggu konfirmasi    : Rp" << ringkasan.nilaiMenungguKonfirmasi
         << " (" << ringkasan.transaksiMenungguKonfirmasi << " transaksi)\n";
    garis('-', 52);
    cout << "Dine In                      : " << ringkasan.dineIn << " transaksi\n";
    cout << "Take Away                    : " << ringkasan.takeAway << " transaksi\n";
    cout << "Pembayaran QRIS              : " << ringkasan.pembayaranQRIS << " transaksi\n";
    cout << "Pembayaran Tunai             : " << ringkasan.pembayaranTunai << " transaksi\n";
    garis('=', 52);
    pauseFunc();
}

// fuckinnn hellll kurangi stokkk

void kurangiStok(int jumlahItem)
{
    for (int i = 0; i < jumlahItem; i++)
    {
        for (int j = 0; j < jumlah_menu; j++)
        {
        }
    }
}
// fuckinnn hellll kurangi stokkk
/////////// fucking bitch ass up

void menuUtama()
{
    int pilihan;

    do
    {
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

        if (pilihan == 1)
        {
            prosesPesan();
        }
        else if (pilihan == 2)
        {
            cout << "\nKembali ke menu awal.\n";
        }
        else if (pilihan == 3)
        {
            histori();
        }
        else
        {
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

    if (daftarTransaksiAdmin.empty())
    {
        cout << "Tidak Ada Data Transaksi\n";
    }
    else
    {
        for (const auto &trx : daftarTransaksiAdmin)
        {
            cout << nomer++ << ". ";
            cout << trx.no_antrean << endl;
        }

        cout << "Pilih No: ";
        cin >> pilihan;
        bersihkanEnterBuffer();

        if (pilihan >= 1 && pilihan <= daftarTransaksiAdmin.size())
        {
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

    do
    {
        tampilkanmenu();

        cout << "\nPilih nomor menu: ";
        cin >> pilihanMenu;
        bersihkanEnterBuffer();

        // Validasi nomor menu
        if (pilihanMenu < 1 || pilihanMenu > jumlah_menu)
        {
            cout << "Nomor menu tidak valid!\n";
            pauseFunc();
            continue;
        }

        // Cek stok
        if (listMenu[pilihanMenu - 1].stok <= 0)
        {
            cout << "Menu sedang habis!\n";
            pauseFunc();
            continue;
        }

        cout << "Masukkan jumlah porsi: ";
        cin >> porsi;
        bersihkanEnterBuffer();

        // Validasi porsi
        if (porsi < 1)
        {
            cout << "Jumlah porsi minimal 1!\n";
            pauseFunc();
            continue;
        }

        if (porsi > listMenu[pilihanMenu - 1].stok)
        {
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
    if (jumlahItem == 0)
    {
        cout << "Keranjang kosong!\n";
        pauseFunc();
        return;
    }

    // Ringkasan pesanan
    clearScreen();

    garis('=', 52);
    cout << "             RINGKASAN PESANAN\n";
    garis('=', 52);

    for (int i = 0; i < jumlahItem; i++)
    {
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

    do
    {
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

        switch (pilihan)
        {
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

// JANGAN DI ISI DISINI!

// ----------------- Khusus Kode Admin -------------------- //
void adminLoginPage()
{
    string username;
    string password;
    const int MAXPERCOBAAN = 5;
    int i = 1;

    while (i <= MAXPERCOBAAN)
    {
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

        if (apakahBenarCredentialnya)
        {
            adminMenuPage();
            break;
        }
        else
        {
            cout << "Username atau password salah!" << endl;
            cout << "Percobaan tersisa: " << MAXPERCOBAAN - i << endl;
            pauseFunc();
            i++;
        }
    }
}

bool loginValidasi(string username, string password)
{
    return (username == USERNAME_ADMIN && password == PASSWORD_ADMIN);
}

void adminMenuPage()
{
    int pilihan;

    do
    {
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

        switch (pilihan)
        {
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

void ubahMenuPage()
{
    int id_menu = -1;

    tampilkanmenu();

    cout << "\nPilih nomor menu yang ingin diubah: ";
    if (!(cin >> id_menu))
    {
        cin.clear();
        bersihkanEnterBuffer();
        cout << "Input harus berupa angka!\n";
        return;
    }
    bersihkanEnterBuffer();

    int index = id_menu - 1;
    if (index < 0 || index >= jumlah_menu)
    {
        cout << "Nomor menu tidak valid!\n";
        return;
    }

    // Salin data saat ini sebagai nilai default
    Menu dataBaru = listMenu[index];
    string input;

    cout << "\n(Kosongkan / tekan Enter jika tidak ingin mengubah)\n";

    cout << "Nama menu [" << dataBaru.nama_menu << "] : ";
    getline(cin, input);
    if (!input.empty())
    {
        dataBaru.nama_menu = input;
    }

    cout << "Stok [" << dataBaru.stok << "]           : ";
    getline(cin, input);
    if (!input.empty())
    {
        try
        {
            dataBaru.stok = stoi(input);
        }
        catch (...)
        {
            cout << "Input stok tidak valid, tetap memakai nilai lama.\n";
        }
    }

    cout << "Harga [" << dataBaru.harga << "]        : ";
    getline(cin, input);
    if (!input.empty())
    {
        try
        {
            dataBaru.harga = stoi(input);
        }
        catch (...)
        {
            cout << "Input harga tidak valid, tetap memakai nilai lama.\n";
        }
    }

    clearScreen();

    if (ubahMenu(index, dataBaru))
    {
        cout << "\nMenu berhasil diperbarui!\n";
    }
    else
    {
        cout << "\nTerjadi kesalahan saat mengubah menu!\n";
    }
}

bool ubahMenu(int id_menu, Menu data_baru)
{
    if (id_menu >= 0 && id_menu < jumlah_menu)
    {
        listMenu[id_menu] = data_baru;
        return true;
    }

    return false;
}

void tambahMenuPage()
{
    char mauLagi;

    while (true)
    {
        clearScreen();
        garis('=', 60);
        cout << "                       TAMBAH MENU\n";
        garis('=', 60);

        if (jumlah_menu >= MAX_MENU)
        {
            cout << "Kapasitas menu sudah penuh (Maksimal " << MAX_MENU << " menu)!\n";
            pauseFunc();
            break;
        }

        Menu menuBaru;
        string input;

        cout << "Masukkan Nama Menu : ";
        getline(cin, menuBaru.nama_menu);

        if (menuBaru.nama_menu.empty())
        {
            cout << "\nNama menu tidak boleh kosong! Silakan ulangi.\n";
            pauseFunc();
            continue;
        }

        bool sudahAda = false;
        for (int i = 0; i < jumlah_menu; i++)
        {
            if (listMenu[i].nama_menu == menuBaru.nama_menu)
            {
                sudahAda = true;
                break;
            }
        }
        if (sudahAda)
        {
            cout << "\nMenu '" << menuBaru.nama_menu << "' sudah ada di daftar!\n";
            pauseFunc();
            continue;
        }

        cout << "Masukkan Harga     : Rp";
        getline(cin, input);
        try
        {
            menuBaru.harga = stoi(input);
        }
        catch (...)
        {
            cout << "\nInput harga harus berupa angka! Silakan ulangi.\n";
            pauseFunc();
            continue;
        }

        cout << "Masukkan Stok      : ";
        getline(cin, input);
        try
        {
            menuBaru.stok = stoi(input);
        }
        catch (...)
        {
            cout << "\nInput stok harus berupa angka! Silakan ulangi.\n";
            pauseFunc();
            continue;
        }

        if (menuBaru.harga <= 0 || menuBaru.stok < 0)
        {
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

        while (true)
        {
            cout << "Ingin tambah kembali? (Y/N): ";
            cin >> mauLagi;
            bersihkanEnterBuffer();

            if (mauLagi == 'y' || mauLagi == 'Y' || mauLagi == 'n' || mauLagi == 'N')
            {
                break;
            }
            cout << "Pilihan tidak valid! Ketik Y untuk ya atau N untuk keluar.\n";
        }

        if (mauLagi == 'n' || mauLagi == 'N')
        {
            break;
        }
    }
}
// ----------------- Hapus menu admin ----------------- //
void hapusMenuPage()
{
    int pilihan;
    char konfirmasi;

    tampilkanmenu();

    cout << "\nPilih nomor menu yang ingin dihapus: ";
    cin >> pilihan;
    bersihkanEnterBuffer();

    if (pilihan < 1 || pilihan > jumlah_menu)
    {
        cout << "\nNomor menu tidak valid!\n";
        pauseFunc();
        return;
    }

    cout << "\nHapus menu "
         << listMenu[pilihan - 1].nama_menu << "? (Y/N): ";
    cin >> konfirmasi;
    bersihkanEnterBuffer();

    if (konfirmasi == 'Y' || konfirmasi == 'y')
    {
        for (int i = pilihan - 1; i < jumlah_menu - 1; i++)
        {
            listMenu[i] = listMenu[i + 1];
        }

        jumlah_menu--;

        cout << "\nMenu berhasil dihapus!\n";
    }
    else
    {
        cout << "\nPenghapusan dibatalkan.\n";
    }

    pauseFunc();
}

void aturStokMenu()
{
    int pilihMenu;
    int stokBaru;
    char isAgain;
    while (true)
    {
        tampilkanmenu();
        cout << "Pilih Menu Yang Stoknya Ingin Di Ubah : ";
        cin >> pilihMenu;
        bersihkanEnterBuffer();

        if (pilihMenu < 1 || pilihMenu > jumlah_menu)
        {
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

        while (true)
        {
            cout << "Ingin tambah kembali? (Y/N): ";
            cin >> isAgain;
            bersihkanEnterBuffer();

            if (isAgain == 'y' || isAgain == 'Y' || isAgain == 'n' || isAgain == 'N')
            {
                break;
            }
            cout << "Pilihan tidak valid! Ketik Y untuk ya atau N untuk keluar.\n";
        }

        if (isAgain == 'n' || isAgain == 'N')
        {
            break;
        }
    }
}

// ----------------- Akhir Khusus Kode Admin ----------------- //

void tampilkanMenuUtama()
{
}

int main()
{
    menuawal();
    return 0;
}
