#include "../header/app_data.h"

const std::string USERNAME_ADMIN = "admin";
const std::string PASSWORD_ADMIN = "password123";
const int MAX_MENU = 100;

const std::string QRIS = "QRIS";
const std::string TUNAI = "Tunai";
const std::string LUNAS = "Lunas";
const std::string MENUNGGU_KONFIRMASI = "Menunggu Konfirmasi";
const std::string DINE_IN = "Dine In";
const std::string TAKE_AWAY = "Take Away";

std::vector<Transaksi> daftarTransaksiAdmin;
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
    {"Es Teh Manis", 35, 3500}
};

int jumlah_menu = 13;
Keranjang listKeranjang[100];
