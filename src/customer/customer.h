#pragma once

#include "../header/app_data.h"

void tampilkanmenu();
void detailPesanan(int jumlahItem, int totalHarga, int pilihan);
void menuUtama();
void prosesPesan();
void menuawal();
int pilihLayanan();
void histori();
void rincian(Transaksi trx, int jumlahItem, int total, Keranjang listKeranjang[]);
