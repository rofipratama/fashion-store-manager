#ifndef LAPORAN_H
#define LAPORAN_H
#include "data.h"
void tampilkanRiwayat(struct Transaksi transaksi[], int jumlahTransaksi);
int hitungPendapatan(struct Transaksi transaksi[], int jumlahTransaksi);
void tampilkanProdukTerlaris(struct Transaksi transaksi[], int jumlahTransaksi);
#endif
