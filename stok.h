#ifndef STOK_H
#define STOK_H
#include "data.h"
void tampilkanStok(struct Produk produk[], int jumlahProduk);
void tambahStok(struct Produk produk[], int jumlahProduk);
int kurangiStok(struct Produk *produk, int jumlah);
#endif
