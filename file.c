#include <stdio.h>
#include "file.h"

void simpanProduk(struct Produk produk[], int jumlahProduk) {
    FILE *fp = fopen("produk.dat", "wb");
    if (fp == NULL) { printf("Gagal membuka file produk.dat untuk menyimpan.\n"); return; }
    fwrite(&jumlahProduk, sizeof(int), 1, fp);
    if (jumlahProduk > 0) fwrite(produk, sizeof(struct Produk), jumlahProduk, fp);
    fclose(fp);
}

int bacaProduk(struct Produk produk[]) {
    FILE *fp = fopen("produk.dat", "rb");
    int jumlah = 0;
    if (fp == NULL) return 0;
    if (fread(&jumlah, sizeof(int), 1, fp) != 1 || jumlah < 0 || jumlah > MAX_PRODUK) {
        fclose(fp);
        return 0;
    }
    if (jumlah > 0 && fread(produk, sizeof(struct Produk), jumlah, fp) != (size_t)jumlah) jumlah = 0;
    fclose(fp);
    return jumlah;
}

void simpanTransaksi(struct Transaksi transaksi[], int jumlahTransaksi) {
    FILE *fp = fopen("transaksi.dat", "wb");
    if (fp == NULL) { printf("Gagal membuka file transaksi.dat untuk menyimpan.\n"); return; }
    fwrite(&jumlahTransaksi, sizeof(int), 1, fp);
    if (jumlahTransaksi > 0) fwrite(transaksi, sizeof(struct Transaksi), jumlahTransaksi, fp);
    fclose(fp);
}

int bacaTransaksi(struct Transaksi transaksi[]) {
    FILE *fp = fopen("transaksi.dat", "rb");
    int jumlah = 0;
    if (fp == NULL) return 0;
    if (fread(&jumlah, sizeof(int), 1, fp) != 1 || jumlah < 0 || jumlah > MAX_TRANSAKSI) {
        fclose(fp);
        return 0;
    }
    if (jumlah > 0 && fread(transaksi, sizeof(struct Transaksi), jumlah, fp) != (size_t)jumlah) jumlah = 0;
    fclose(fp);
    return jumlah;
}
