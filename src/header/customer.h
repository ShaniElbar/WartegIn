#pragma once

#include "app_data.h"
#include "string"

void tampilkanmenu();
void detailPesanan(int jumlahItem, int totalHarga, int pilihan, std::string atasNama);
void menuUtama();
void prosesPesan();
void menuawal();
int pilihLayanan();
void rincian(Transaksi trx, int jumlahItem, int total, Keranjang listKeranjang[]);
