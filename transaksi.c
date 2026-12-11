#include <stdio.h>
#include <string.h>
#include "transaksi.h"
#include "produk.h"
#include "stok.h"
#include "file.h"

int hitungSubtotal(int harga, int jumlah) { return harga * jumlah; }

int hitungTotal(struct Transaksi *transaksi) {
    int i, total = 0;
    for (i = 0; i < transaksi->jumlahItem; i++) total += transaksi->detail[i].subtotal;
    return total;
}

int hitungKembalian(int pembayaran, int total) { return pembayaran - total; }

void tampilkanStruk(struct Transaksi *transaksi) {
    int i;
    printf("\n========== STRUK FASHION STORE ==========\n");
    printf("ID Transaksi : %s\n", transaksi->idTransaksi);
    printf("-----------------------------------------\n");
    for (i = 0; i < transaksi->jumlahItem; i++) {
        printf("%s (%s) x%d = Rp%d\n", transaksi->detail[i].namaProduk,
               transaksi->detail[i].ukuran, transaksi->detail[i].jumlah,
               transaksi->detail[i].subtotal);
    }
    printf("-----------------------------------------\n");
    printf("Total       : Rp%d\n", transaksi->total);
    printf("Pembayaran  : Rp%d\n", transaksi->pembayaran);
    printf("Kembalian   : Rp%d\n", transaksi->kembalian);
    printf("=========================================\n");
}

void buatTransaksi(struct Produk produk[], int jumlahProduk,
                   struct Transaksi transaksi[], int *jumlahTransaksi) {
    struct Transaksi baru;
    int i, indeks, jumlah, pembayaran;
    char kode[10], lanjut;

    if (jumlahProduk == 0) { printf("Belum ada produk untuk dijual.\n"); return; }
    if (*jumlahTransaksi >= MAX_TRANSAKSI) { printf("Kapasitas transaksi penuh.\n"); return; }

    memset(&baru, 0, sizeof(baru));
    snprintf(baru.idTransaksi, sizeof(baru.idTransaksi), "TR%03d", (*jumlahTransaksi + 1) % 1000);
    printf("\nMembuat transaksi %s\n", baru.idTransaksi);
    tampilkanProduk(produk, jumlahProduk);

    do {
        if (baru.jumlahItem >= MAX_DETAIL) {
            printf("Batas maksimal %d jenis barang per transaksi tercapai.\n", MAX_DETAIL);
            break;
        }
        printf("Masukkan kode produk: ");
        scanf("%9s", kode);
        indeks = cariProduk(produk, jumlahProduk, kode);
        if (indeks == -1) {
            printf("Produk tidak ditemukan.\n");
        } else {
            printf("Jumlah beli: ");
            if (scanf("%d", &jumlah) != 1 || jumlah <= 0) {
                printf("Jumlah tidak valid.\n");
                while (getchar() != '\n');
                jumlah = 0;
            }
            if (jumlah > 0 && produk[indeks].stok < jumlah) {
                printf("Stok tidak mencukupi. Stok tersedia: %d\n", produk[indeks].stok);
            } else if (jumlah > 0) {
                /* Jika kode yang sama dimasukkan lagi, gabungkan ke baris yang sama. */
                int posisi = -1;
                for (i = 0; i < baru.jumlahItem; i++) {
                    if (strcmp(baru.detail[i].kodeProduk, produk[indeks].kode) == 0) posisi = i;
                }
                if (posisi >= 0) {
                    int totalDiminta = baru.detail[posisi].jumlah + jumlah;
                    if (produk[indeks].stok < totalDiminta) {
                        printf("Total jumlah melebihi stok yang tersedia.\n");
                    } else {
                        baru.detail[posisi].jumlah = totalDiminta;
                        baru.detail[posisi].subtotal = hitungSubtotal(produk[indeks].harga, totalDiminta);
                    }
                } else {
                    strcpy(baru.detail[baru.jumlahItem].kodeProduk, produk[indeks].kode);
                    strcpy(baru.detail[baru.jumlahItem].namaProduk, produk[indeks].nama);
                    strcpy(baru.detail[baru.jumlahItem].ukuran, produk[indeks].ukuran);
                    baru.detail[baru.jumlahItem].jumlah = jumlah;
                    baru.detail[baru.jumlahItem].subtotal = hitungSubtotal(produk[indeks].harga, jumlah);
                    baru.jumlahItem++;
                }
            }
        }
        printf("Tambah jenis barang lain? (y/n): ");
        scanf(" %c", &lanjut);
    } while (lanjut == 'y' || lanjut == 'Y');

    if (baru.jumlahItem == 0) { printf("Transaksi dibatalkan karena belum ada barang.\n"); return; }
    baru.total = hitungTotal(&baru);
    printf("Total belanja: Rp%d\n", baru.total);
    printf("Uang pembayaran: Rp");
    if (scanf("%d", &pembayaran) != 1) {
        printf("Input pembayaran tidak valid. Transaksi dibatalkan.\n");
        while (getchar() != '\n');
        return;
    }
    if (pembayaran < baru.total) {
        printf("Uang pembayaran kurang. Transaksi dibatalkan.\n");
        return;
    }
    baru.pembayaran = pembayaran;
    baru.kembalian = hitungKembalian(pembayaran, baru.total);

    /* Stok baru dikurangi setelah pembayaran dinyatakan cukup. */
    for (i = 0; i < baru.jumlahItem; i++) {
        indeks = cariProduk(produk, jumlahProduk, baru.detail[i].kodeProduk);
        if (indeks != -1) kurangiStok(&produk[indeks], baru.detail[i].jumlah);
    }
    transaksi[*jumlahTransaksi] = baru;
    (*jumlahTransaksi)++;
    simpanProduk(produk, jumlahProduk);
    simpanTransaksi(transaksi, *jumlahTransaksi);
    tampilkanStruk(&baru);
    printf("Transaksi berhasil disimpan.\n");
}
