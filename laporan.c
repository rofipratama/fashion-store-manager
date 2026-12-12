#include <stdio.h>
#include <string.h>
#include "laporan.h"

void tampilkanRiwayat(struct Transaksi transaksi[], int jumlahTransaksi) {
    int i, j;
    if (jumlahTransaksi == 0) { 
        printf("Belum ada riwayat transaksi.\n"); 
        return; 
    }
    for (i = 0; i < jumlahTransaksi; i++) {
        printf("\nID: %s | Total: Rp%d | Bayar: Rp%d | Kembali: Rp%d\n", transaksi[i].idTransaksi, transaksi[i].total,
               transaksi[i].pembayaran, transaksi[i].kembalian);
        for (j = 0; j < transaksi[i].jumlahItem; j++) {
            printf("  - %s (%s) x%d = Rp%d\n", transaksi[i].detail[j].namaProduk,
                transaksi[i].detail[j].ukuran, transaksi[i].detail[j].jumlah,
                   transaksi[i].detail[j].subtotal);
        }
    }
}

int hitungPendapatan(struct Transaksi transaksi[], int jumlahTransaksi) {
    int i, total = 0;
    for (i = 0; i < jumlahTransaksi; i++) total += transaksi[i].total;
    return total;
}

void tampilkanProdukTerlaris(struct Transaksi transaksi[], int jumlahTransaksi) {
    char kode[MAX_TRANSAKSI * MAX_DETAIL][10];
    char nama[MAX_TRANSAKSI * MAX_DETAIL][50];
    int totalTerjual[MAX_TRANSAKSI * MAX_DETAIL] = {0};
    int jumlahKode = 0, i, j, k, posisi, terbesar = 0;

    if (jumlahTransaksi == 0) { 
        printf("Belum ada data penjualan.\n"); 
        return; 
    }

    /* Nested loop: memeriksa setiap detail barang pada setiap transaksi. */
    for (i = 0; i < jumlahTransaksi; i++) {
        for (j = 0; j < transaksi[i].jumlahItem; j++) {
            posisi = -1;
            for (k = 0; k < jumlahKode; k++) {
                if (strcmp(kode[k], transaksi[i].detail[j].kodeProduk) == 0) posisi = k;
            }
            if (posisi == -1 && jumlahKode < MAX_TRANSAKSI * MAX_DETAIL) {
                posisi = jumlahKode++;
                strcpy(kode[posisi], transaksi[i].detail[j].kodeProduk);
                strcpy(nama[posisi], transaksi[i].detail[j].namaProduk);
            }
            if (posisi >= 0) totalTerjual[posisi] += transaksi[i].detail[j].jumlah;
        }
    }

    if (jumlahKode == 0) { 
        printf("Belum ada barang terjual.\n"); 
        return; 
    }
    for (i = 0; i < jumlahKode; i++) if (totalTerjual[i] > terbesar) terbesar = totalTerjual[i];
    printf("Produk terlaris (jumlah terjual terbanyak):\n");
    for (i = 0; i < jumlahKode; i++) {
        if (totalTerjual[i] == terbesar)
            printf("- %s [%s]: %d item\n", nama[i], kode[i], totalTerjual[i]);
    }
}
