#include <iostream>
using namespace std;

const string USERNAME_ADMIN = "admin";
const string PASSWORD_ADMIN = "password123";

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
    {"Perkedel Kentang", 25, 2500},
    {"Usus Goreng", 20, 3000},
    {"Kerupuk Putih", 40, 2000},
    {"Es Teh Manis", 35, 3500},
    {"Es Jeruk", 25, 5000}
};

Keranjang listKeranjang[] = {};

// ------------- Khusus Kode Pelangan --------------- //




// ------------- Akhir Khusus Kode Pelangan -------------- //

// JANGAN DI ISI DISINI!

// ----------------- Khusus Kode Admin -------------------- //

bool login(string username, string password) {
    if (username != USERNAME_ADMIN && password != PASSWORD_ADMIN) return false;

    return true;
}

void ubahMenu(int id_menu) {
    // input untuk nama menu, stok terbaru dan harga
}




// ----------------- Akhir Khusus Kode Admin ----------------- //

void tampilkanMenuUtama() {
    
}


int main() {
    return 1;
}