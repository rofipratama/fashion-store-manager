#include <stdio.h>
#include "stok.h"
#include "produk.h"

void tampilkanStok(struct Produk produk[], int jumlahProduk) {
    tampilkanProduk(produk, jumlahProduk);
}

void tambahStok(struct Produk produk[], int jumlahProduk) {
    char kode[10];
    int indeks, tambahan;
    printf("Masukkan kode produk: ");
    scanf("%9s", kode);
    indeks = cariProduk(produk, jumlahProduk, kode);
    if (indeks == -1) {
        printf("Produk tidak ditemukan.\n");
        return;
    }

    printf("\nProduk ditemukan!\n");
    printf("Nama Produk : %s\n", produk[indeks].nama);
    printf("Ukuran      : %s\n", produk[indeks].ukuran);
    printf("Stok saat ini: %d\n", produk[indeks].stok);
    printf("Jumlah stok yang ditambahkan: ");
    if (scanf("%d", &tambahan) != 1 || tambahan <= 0) {
        printf("Jumlah penambahan harus lebih dari 0.\n");
        while (getchar() != '\n');
        return;
    }
    produk[indeks].stok += tambahan;
    printf("Stok berhasil diperbarui. Stok sekarang: %d\n", produk[indeks].stok);
}

int kurangiStok(struct Produk *produk, int jumlah) {
    if (produk == NULL || jumlah <= 0 || produk->stok < jumlah) return 0;
    produk->stok -= jumlah;
    return 1;
}
