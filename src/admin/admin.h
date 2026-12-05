#pragma once

#include "../header/app_data.h"

void adminLoginPage();
bool loginValidasi(std::string username, std::string password);
bool ubahMenu(int id_menu, Menu data_baru);
void ubahMenuPage();
void tampilkanMenuUtama();
void adminMenuPage();
void tambahMenuPage();
void hapusMenuPage();
void aturStokMenu();
RingkasanPenjualan hitungLaporanPenjualan();
void tampilkanLaporanPenjualan();
