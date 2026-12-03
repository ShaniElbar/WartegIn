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


Menu listMenu[100] = {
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

 int jumlahmenu = sizeof(listMenu) / sizeof(listMenu[0]);

Keranjang listKeranjang[] = {};

//fungsi tampilan awal program
void menuawal() {
    int pilihan;

    do {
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

        switch (pilihan) {
            case 1:
                menuutama();
                break;

            case 2:
                // yang tugas admin tolong fungsinya

                break;

            case 3:
                cout << "\nTerima kasih telah menggunakan Warteg In.\n";
                break;
        }

        if (pilihan != 1 && pilihan != 2 && pilihan != 3) {
            cout << "\nPilihan tidak valid! Silakan pilih 1, 2, atau 3.\n";
        }

    } while (pilihan != 3);
}

// ------------- Khusus Kode customer --------------- //
//menu awal cstomer
void menuutama() {
    int pilihan;

    do {
        cout << "\n========================================\n";
        cout << "             MENU CUSTOMER\n";
        cout << "========================================\n";
        cout << "  1. Lihat Menu dan Mulai Pemesanan\n";
        cout << "  2. Kembali ke Menu Awal\n";
        cout << "----------------------------------------\n";
        cout << "  Pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            tampilkanmenu()
        }
        else if (pilihan == 2) {
            // kembali ke fungsi menuawal setelah menuutama selesai
            cout << "\nKembali ke menu awal.\n";
        }
        else {
            cout << "\nPilihan tidak valid!\n";
        }

    } while (pilihan != 2);
}

//tampilan menu wartegin
void tampilkanmenu() {
    int jumlahmenu = sizeof(listMenu) / sizeof(listMenu[0]);

    cout << "\n";
    cout << "================================================\n";
    cout << "              DAFTAR MENU WARTEGIN\n";
    cout << "================================================\n";
    cout << "No\tNama Menu\t\tHarga\t\tStok\n";
    cout << "------------------------------------------------\n";

    for (int i = 0; i < jumlahmenu; i++) {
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
    cout << "================================================\n";
}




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