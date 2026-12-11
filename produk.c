#include <stdio.h>
#include <string.h>
#include "produk.h"

// Daftar 10 produk awal (array of struct).
void inisialisasiProduk(struct Produk produk[], int *jumlahProduk) {
    struct Produk barangAwal[] = {
        {"K001", "Kaos Polos", "Kaos", "M", 50000, 20},
        {"K002", "Kaos Oversize", "Kaos", "L", 75000, 15},
        {"KM001", "Kemeja Putih", "Kemeja", "M", 120000, 10},
        {"KM002", "Kemeja Flanel", "Kemeja", "XL", 150000, 15},
        {"C001", "Celana Jeans", "Celana", "L", 150000, 20},
        {"C002", "Celana Cargo", "Celana", "XL", 180000, 10},
        {"H001", "Hoodie Hitam", "Hoodie", "L", 175000, 15},
        {"H002", "Hoodie Putih", "Hoodie", "XXL", 175000, 10},
        {"J001", "Jaket Denim", "Jaket", "M", 200000, 15},
        {"J002", "Jaket Bomber", "Jaket", "XL", 220000, 10}
    };

    *jumlahProduk = sizeof(barangAwal) / sizeof(barangAwal[0]);
    for (int i = 0; i < *jumlahProduk; i++) {
        produk[i] = barangAwal[i];
    }
}

int cariProduk(struct Produk produk[], int jumlahProduk, char kode[]) {
    int i;
    for (i = 0; i < jumlahProduk; i++) {
        if (strcmp(produk[i].kode, kode) == 0) return i;
    }
    return -1;
}

void tambahProduk(struct Produk produk[], int *jumlahProduk) {
    struct Produk baru;
    if (*jumlahProduk >= MAX_PRODUK) {
        printf("Kapasitas produk sudah penuh.\n");
        return;
    }

    printf("Kode produk: ");
    scanf("%9s", baru.kode);
    if (cariProduk(produk, *jumlahProduk, baru.kode) != -1) {
        printf("Kode produk sudah digunakan.\n");
        return;
    }

    printf("Nama produk (tanpa spasi): ");
    scanf("%49s", baru.nama);
    printf("Kategori (Kaos/Kemeja/Celana/Hoodie/Jaket): ");
    scanf("%29s", baru.kategori);
    printf("Ukuran (S/M/L/XL/XXL): ");
    scanf("%4s", baru.ukuran);
    printf("Harga: Rp");
    if (scanf("%d", &baru.harga) != 1 || baru.harga <= 0) {
        printf("Harga tidak valid.\n");
        while (getchar() != '\n');
        return;
    }
    printf("Stok awal: ");
    if (scanf("%d", &baru.stok) != 1 || baru.stok < 0) {
        printf("Stok tidak valid.\n");
        while (getchar() != '\n');
        return;
    }

    produk[*jumlahProduk] = baru;
    (*jumlahProduk)++;
    printf("Produk berhasil ditambahkan.\n");
}

void tampilkanProduk(struct Produk produk[], int jumlahProduk) {
    int i;
    if (jumlahProduk == 0) {
        printf("Belum ada data produk.\n");
        return;
    }
    printf("\n%-8s %-20s %-12s %-6s %-12s %-6s\n", "KODE", "NAMA", "KATEGORI", "UKURAN", "HARGA", "STOK");
    printf("--------------------------------------------------------------------------\n");
    for (i = 0; i < jumlahProduk; i++) {
        printf("%-8s %-20s %-12s %-6s Rp%-10d %-6d\n",
               produk[i].kode, produk[i].nama, produk[i].kategori,
               produk[i].ukuran, produk[i].harga, produk[i].stok);
    }
}
