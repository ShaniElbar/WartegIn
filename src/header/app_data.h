#pragma once

#include "models.h"
#include <string>
#include <vector>

extern const std::string USERNAME_ADMIN;
extern const std::string PASSWORD_ADMIN;
extern const int MAX_MENU;

extern const std::string QRIS;
extern const std::string TUNAI;
extern const std::string LUNAS;
extern const std::string MENUNGGU_KONFIRMASI;
extern const std::string DINE_IN;
extern const std::string TAKE_AWAY;

extern std::vector<Transaksi> daftarTransaksiAdmin;
extern int urutanAntrean;
extern Menu listMenu[100];
extern int jumlah_menu;
extern Keranjang listKeranjang[100];
