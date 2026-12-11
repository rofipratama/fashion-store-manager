#ifndef TRANSAKSI_H
#define TRANSAKSI_H
#include "data.h"
void buatTransaksi(struct Produk produk[], int jumlahProduk,
                   struct Transaksi transaksi[], int *jumlahTransaksi);
int hitungSubtotal(int harga, int jumlah);
int hitungTotal(struct Transaksi *transaksi);
int hitungKembalian(int pembayaran, int total);
void tampilkanStruk(struct Transaksi *transaksi);
#endif
