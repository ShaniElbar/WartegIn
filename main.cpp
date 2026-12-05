// dr lib C++ langsung
#include <iostream>
#include <iomanip>

// Dr lib buatan sendiri
#include "src/header/utils.h"
#include "src/header/app_data.h"
#include "src/customer/customer.h"
#include "src/admin/admin.h"

using namespace std;

/// deklarasi fungsi di awal baris biar dikenali ges jadi kalau fungsinya mau di letakin dimanapun
// mau itu di antartika atau depok biar gak error fungsi tidak di kenali gitu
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

// JANGAN DI ISI DISINI!

int main()
{
    menuawal();
    return 0;
}
