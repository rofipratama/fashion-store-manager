#ifndef PRODUK_H
#define PRODUK_H
#include "data.h"
void inisialisasiProduk(struct Produk produk[], int *jumlahProduk);
void tambahProduk(struct Produk produk[], int *jumlahProduk);
void tampilkanProduk(struct Produk produk[], int jumlahProduk);
int cariProduk(struct Produk produk[], int jumlahProduk, char kode[]);
#endif
