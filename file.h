#ifndef FILE_H
#define FILE_H
#include "data.h"
void simpanProduk(struct Produk produk[], int jumlahProduk);
int bacaProduk(struct Produk produk[]);
void simpanTransaksi(struct Transaksi transaksi[], int jumlahTransaksi);
int bacaTransaksi(struct Transaksi transaksi[]);
#endif
