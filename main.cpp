//dr lib C++ langsung
#include <iostream>
#include <string>
#include <cstdlib> // Wajib untuk system("clear") dan system("pause")

//Dr lib buatan sendiri 
#include "header/utils.h"

using namespace std;

// simpan struct disini

struct Menu {
    string nama_menu;
    int stok;
    int harga;
};

struct Keranjang {
    string nama_menu;
    int porsi;
    int harga_menu;
};

/// deklarasi fungsi di awal baris biar dikenali ges jadi kalau fungsinya mau di letakin dimanapun 
//mau itu di antartika atau depok biar gak error fungsi tidak di kenali gitu 
void tampilkanmenu();
void menuUtama();
void prosesPesan();
void menuawal();
void adminLoginPage();
bool loginValidasi(string username, string password);
bool ubahMenu(int id_menu, Menu data_baru);
void ubahMenuPage();
void tampilkanMenuUtama();
void adminMenuPage();
void tambahMenuPage();


/////////////////////////////


const string USERNAME_ADMIN = "admin";
const string PASSWORD_ADMIN = "password123";
const int MAX_MENU = 100;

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
    {"Es Teh Manis", 35, 3500}
};

int jumlah_menu = 13;

Keranjang listKeranjang[100]; // Diberi kapasitas 100 agar tidak error compile

// fungsi tampilan awal program
void tampilkanmenu() {
    clearScreen();

    // cout << "\n";
    garis('=', 53);
    cout << "                DAFTAR MENU WARTEGIN\n";
    garis('=', 53);
    cout << "No\tNama Menu\t\tHarga\t\tStok\n";
    garis('-', 53);

    for (int i = 0; i < jumlah_menu; i++) {
        cout << i + 1 << "\t"
             << listMenu[i].nama_menu << "\t\t"
             << "Rp" << listMenu[i].harga << "\t\t";

        if (listMenu[i].stok > 0) {
            cout << listMenu[i].stok << endl;
        }
        else {
            cout << "Habis" << endl;
        }
    }
    garis('=', 52);
}

// ------------- Khusus Kode customer --------------- //
void menuUtama() {
    int pilihan;

    do {
        clearScreen();
         // Bersihkan layar setiap tampilkan Menu Customer
        garis('=', 60); //====================================
        cout << "             MENU CUSTOMER\n";
        garis('=', 60); //====================================
        cout << "  1. Lihat Menu dan Mulai Pemesanan\n";
        cout << "  2. Kembali ke Menu Awal\n";
        garis('-', 60);  //------------------------------------
        cout << "  Pilih menu: ";
        cin >> pilihan;
        bersihkanEnterBuffer();

        if (pilihan == 1) {
            prosesPesan();
        }
        else if (pilihan == 2) {
            cout << "\nKembali ke menu awal.\n";
        }
        else {
            clearScreen();
            cout << "\nPilihan tidak valid!\n";
            pauseFunc();
        }

    } while (pilihan != 2);
}

void prosesPesan() {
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
}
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
        garis('=', 60); //------------------------------------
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

    return (username == USERNAME_ADMIN && password == PASSWORD_ADMIN);
}

void adminMenuPage(){
    int pilihan;

    do {
        clearScreen();

        garis('=', 60); //====================================
        cout << "             WARTEG IN\n";
        cout << "        Dashboard Admin\n";
        garis('=', 60); //====================================
        cout << "  1. Ubah Menu\n";
        cout << "  2. Tambah Menu\n";
        cout << "  3. Laporan Penjualan Hari Ini\n";
        cout << "  4. Keluar\n";
        garis('=', 60); //------------------------------------
        cout << "  Pilih menu: ";
        cin >> pilihan;
        bersihkanEnterBuffer();

        switch (pilihan) {
            case 1:
            ubahMenuPage();
                break;

            case 2:
            tambahMenuPage();
                break;

            case 3:
                break;

            case 4:
                clearScreen();
                cout << "\nBerhasil keluar dari dashboard admin.\n";
                break;

            default:
                cout << "\nPilihan tidak valid! Silakan pilih 1, 2, atau 3.\n";
                pauseFunc();
                break;
        }

    } while (pilihan != 4);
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

    if(ubahMenu(index, dataBaru)) {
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
            cout << "Kapasitas menu sudah penuh (Maksimal " << MAX_MENU << " menu)!\n";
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
            cout << "\nMenu '" << menuBaru.nama_menu << "' sudah ada di daftar!\n";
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

            if (mauLagi == 'y' || mauLagi == 'Y' || mauLagi == 'n' || mauLagi == 'N') {
                break; 
            }
            cout << "Pilihan tidak valid! Ketik Y untuk ya atau N untuk keluar.\n";
        }

        if (mauLagi == 'n' || mauLagi == 'N') {
            break; 
        }
    }
}


// ----------------- Akhir Khusus Kode Admin ----------------- //

void tampilkanMenuUtama() {
    
}

int main() {
    menuawal();
    return 0;
}


