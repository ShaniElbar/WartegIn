//dr lib C++ langsung
#include <iostream>
#include <string>
#include <cstdlib> // Wajib untuk system("clear") dan system("pause")

//Dr lib buatan sendiri 
#include "header/utils.h"

using namespace std;



/// deklarasi fungsi di awal baris biar dikenali ges jadi kalau fungsinya mau di letakin dimanapun 
//mau itu di antartika atau depok biar gak error fungsi tidak di kenali gitu 
void tampilkanmenu();
void menuUtama();
void menuawal();
void adminLoginPage();
bool loginValidasi(string username, string password);
void ubahMenu(int id_menu);
void tampilkanMenuUtama();
void adminMenuPage();


/////////////////////////////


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
void tampilkanmenu() {
    clearScreen();
void tampilkanmenu()
{
    system("cls"); // Bersihkan layar sebelum tampilkan menu

    // cout << "\n";
    garis('=', 53);
    cout << "                DAFTAR MENU WARTEGIN\n";
    garis('=', 53);
    cout << "No\tNama Menu\t\tHarga\t\tStok\n";
    garis('-', 53);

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
    garis('=', 52);
}

// ------------- Khusus Kode customer --------------- //
void menuUtama() {
void menuutama()
{
    int pilihan;

    do {
        clearScreen();
         // Bersihkan layar setiap tampilkan Menu Customer
        garis('=', 60); //====================================
    do
    {
        system("cls"); // Bersihkan layar setiap tampilkan Menu Customer
        cout << "\n========================================\n";
        cout << "             MENU CUSTOMER\n";
        garis('=', 60); //====================================
        cout << "  1. Lihat Menu dan Mulai Pemesanan\n";
        cout << "  2. Kembali ke Menu Awal\n";
        garis('-', 60);  //------------------------------------
        cout << "  Pilih menu: ";
        cin >> pilihan;
        bersihkanEnterBuffer();

        if (pilihan == 1)
        {
            tampilkanmenu();
            pauseFunc();
        }
        else if (pilihan == 2)
        {
            cout << "\nKembali ke menu awal.\n";
        }
        else {
            clearScreen();
        else
        {
            cout << "\nPilihan tidak valid!\n";
            pauseFunc();
        }

    } while (pilihan != 2);
}

// tampilan menu wartegin
void menuawal()
{
    int pilihan;

    do {
    clearScreen();

        garis('=', 60); //====================================
    do
    {
        system("cls"); // Bersihkan layar setiap tampilkan Menu Awal
        cout << "\n========================================\n";
        cout << "             WARTEG IN\n";
        cout << "        SISTEM PEMESANAN MAKANAN\n";
        garis('=', 60); //====================================
        cout << "  1. Customer (Pemesanan)\n";
        cout << "  2. Admin\n";
        cout << "  3. Keluar\n";
        garis('=', 60); //------------------------------------
        cout << "  Pilih menu: ";
        cin >> pilihan;
        bersihkanEnterBuffer();

        switch (pilihan) {
            case 1:
                menuUtama();
                break;
        switch (pilihan)
        {
        case 1:
            menuutama();
            break;

            case 2:
                adminLoginPage();
                break;
        case 2:
            // yang tugas admin tolong fungsinya
            break;

            case 3:
                clearScreen();
                cout << "\nTerima kasih telah menggunakan Warteg In.\n";
                break;
        case 3:
            system("cls");
            cout << "\nTerima kasih telah menggunakan Warteg In.\n";
            break;

            default:
                cout << "\nPilihan tidak valid! Silakan pilih 1, 2, atau 3.\n";
                pauseFunc();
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
void adminLoginPage(){

    string username;
    string password;
    const int MAXPERCOBAAN = 5;
    int i = 1;

    while(i <= MAXPERCOBAAN){
        clearScreen();
        garis('=', 52);
        cout << "\tAdmin Page Login" << endl;
        garis('=', 52);
        cout << "Masukan Username : "; cin >> username; bersihkanEnterBuffer();
        cout << "Masukan Password : "; password = inputPassword(); cout << "\n";
    
        bool apakahBenarCredentialnya = loginValidasi(username, password);

        if(apakahBenarCredentialnya){
            adminMenuPage();
            break;
        } else{
            cout << "Username Atau password Salah" << endl;
            cout << "percobaan tersisa " << MAXPERCOBAAN - i << endl;
            pauseFunc();
            i++;
        }


    }

    


}


bool loginValidasi(string username, string password) {

bool login(string username, string password)
{
    return (username == USERNAME_ADMIN && password == PASSWORD_ADMIN);
}

void adminMenuPage(){
    clearScreen();
    cout << "SELAMAT DATANG DI MENU ADMIN" << endl;
    pauseFunc();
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


