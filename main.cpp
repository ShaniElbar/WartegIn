#include <iostream>
#include <string>
#include <cstdlib> // Wajib untuk system("cls") dan system("pause")
using namespace std;

const string USERNAME_ADMIN = "admin";
const string PASSWORD_ADMIN = "password123";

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

Menu listMenu[] = {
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

int jumlahmenu = sizeof(listMenu) / sizeof(listMenu[0]);

Keranjang listKeranjang[100]; // Diberi kapasitas 100 agar tidak error compile

// fungsi tampilan awal program
void tampilkanmenu()
{
    system("cls"); // Bersihkan layar sebelum tampilkan menu

    cout << "\n";
    cout << "================================================\n";
    cout << "              DAFTAR MENU WARTEGIN\n";
    cout << "================================================\n";
    cout << "No\tNama Menu\t\tHarga\t\tStok\n";
    cout << "------------------------------------------------\n";

    for (int i = 0; i < jumlahmenu; i++)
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
    cout << "================================================\n";
}

// ------------- Khusus Kode customer --------------- //
void menuutama()
{
    int pilihan;

    do
    {
        system("cls"); // Bersihkan layar setiap tampilkan Menu Customer
        cout << "\n========================================\n";
        cout << "             MENU CUSTOMER\n";
        cout << "========================================\n";
        cout << "  1. Lihat Menu dan Mulai Pemesanan\n";
        cout << "  2. Kembali ke Menu Awal\n";
        cout << "----------------------------------------\n";
        cout << "  Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1)
        {
            tampilkanmenu();
            system("pause"); // Tahan layar agar daftar menu terbaca sebelum cls lagi
        }
        else if (pilihan == 2)
        {
            cout << "\nKembali ke menu awal.\n";
        }
        else
        {
            cout << "\nPilihan tidak valid!\n";
            system("pause");
        }

    } while (pilihan != 2);
}

// tampilan menu wartegin
void menuawal()
{
    int pilihan;

    do
    {
        system("cls"); // Bersihkan layar setiap tampilkan Menu Awal
        cout << "\n========================================\n";
        cout << "             WARTEG IN\n";
        cout << "        SISTEM PEMESANAN MAKANAN\n";
        cout << "========================================\n";
        cout << "  1. Customer (Pemesanan)\n";
        cout << "  2. Admin\n";
        cout << "  3. Keluar\n";
        cout << "----------------------------------------\n";
        cout << "  Pilih menu: ";
        cin >> pilihan;

        switch (pilihan)
        {
        case 1:
            menuutama();
            break;

        case 2:
            // yang tugas admin tolong fungsinya
            break;

        case 3:
            system("cls");
            cout << "\nTerima kasih telah menggunakan Warteg In.\n";
            break;

        default:
            cout << "\nPilihan tidak valid! Silakan pilih 1, 2, atau 3.\n";
            system("pause");
            break;
        }

    } while (pilihan != 3);
}

// Fitur no 3

void pilihLayanan()
{
    int pilihan;
    cout << "Pilih Layanan";
    cout << "1. Dine In";
    cout << "3. Take Away";
    cout << "Pilih : ";
    cin >> pilihan;

    while (true)
    {
        if (pilihan == 1)
        {
            rincian(pilihan);
        }

        if (pilihan == 2)
        {
            rincian(pilihan);
        }

        if (pilihan < 1 && pilihan > 2)
        {
            cout << "Pilihan Tidak Valid";
        }
    }
}

void rincian(int pilihan)
{
    if (pilihan == 1)
    {
        cout << "Makan Di Tempat";
        
    }
    if (pilihan == 2)
    {
        cout << "Makan Di Bungkus";

    }
}

// ------------- Akhir Khusus Kode Pelangan -------------- //

// JANGAN DI ISI DISINI!

// ----------------- Khusus Kode Admin -------------------- //
bool login(string username, string password)
{
    return (username == USERNAME_ADMIN && password == PASSWORD_ADMIN);
}

void ubahMenu(int id_menu)
{
    // input untuk nama menu, stok terbaru dan harga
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