#include <stdio.h>
#include "data.h"
#include "produk.h"
#include "stok.h"
#include "transaksi.h"
#include "file.h"
#include "laporan.h"

void menuProduk(struct Produk produk[], int *jumlahProduk) {
    int pilihan;
    do {
        printf("\n--- MANAJEMEN PRODUK ---\n");
        printf("1. Tambah produk\n2. Tampilkan produk\n3. Cari produk\n0. Kembali\nPilihan: ");
        if (scanf("%d", &pilihan) != 1) { while (getchar() != '\n'); pilihan = -1; }
        if (pilihan == 1) {
            tambahProduk(produk, jumlahProduk);
            simpanProduk(produk, *jumlahProduk);
        } else if (pilihan == 2) {
            tampilkanProduk(produk, *jumlahProduk);
        } else if (pilihan == 3) {
            char kode[10];
            int indeks;
            printf("Masukkan kode produk: ");
            scanf("%9s", kode);
            indeks = cariProduk(produk, *jumlahProduk, kode);
            if (indeks == -1) printf("Produk tidak ditemukan.\n");
            else printf("Ditemukan: %s | %s | %s | Rp%d | Stok %d\n",
                         produk[indeks].nama, produk[indeks].kategori,
                         produk[indeks].ukuran, produk[indeks].harga, produk[indeks].stok);
        } else if (pilihan != 0) printf("Pilihan tidak tersedia.\n");
    } while (pilihan != 0);
}

void menuStok(struct Produk produk[], int jumlahProduk) {
    int pilihan;
    do {
        printf("\n--- MANAJEMEN STOK ---\n");
        printf("1. Tampilkan stok\n2. Tambah stok\n0. Kembali\nPilihan: ");
        if (scanf("%d", &pilihan) != 1) { while (getchar() != '\n'); pilihan = -1; }
        if (pilihan == 1) tampilkanStok(produk, jumlahProduk);
        else if (pilihan == 2) { tambahStok(produk, jumlahProduk); simpanProduk(produk, jumlahProduk); }
        else if (pilihan != 0) printf("Pilihan tidak tersedia.\n");
    } while (pilihan != 0);
}

void menuLaporan(struct Transaksi transaksi[], int jumlahTransaksi) {
    int pilihan;
    do {
        printf("\n--- RIWAYAT DAN LAPORAN ---\n");
        printf("1. Riwayat transaksi\n2. Total pendapatan\n3. Produk terlaris\n0. Kembali\nPilihan: ");
        if (scanf("%d", &pilihan) != 1) { while (getchar() != '\n'); pilihan = -1; }
        if (pilihan == 1) tampilkanRiwayat(transaksi, jumlahTransaksi);
        else if (pilihan == 2) printf("Total pendapatan: Rp%d\n", hitungPendapatan(transaksi, jumlahTransaksi));
        else if (pilihan == 3) tampilkanProdukTerlaris(transaksi, jumlahTransaksi);
        else if (pilihan != 0) printf("Pilihan tidak tersedia.\n");
    } while (pilihan != 0);
}

int main(void) {
    struct Produk daftarProduk[MAX_PRODUK];
    struct Transaksi daftarTransaksi[MAX_TRANSAKSI];
    int jumlahProduk = 0, jumlahTransaksi = 0, pilihan;

    jumlahProduk = bacaProduk(daftarProduk);
    if (jumlahProduk == 0) {
        inisialisasiProduk(daftarProduk, &jumlahProduk);
        simpanProduk(daftarProduk, jumlahProduk);
    }
    jumlahTransaksi = bacaTransaksi(daftarTransaksi);

    printf("====================================\n");
    printf("       FASHION STORE MANAGER\n");
    printf("====================================\n");
    printf("Data produk dimuat: %d\n", jumlahProduk);
    printf("Data transaksi dimuat: %d\n", jumlahTransaksi);

    do {
        printf("\n============= MENU UTAMA =============\n");
        printf("1. Manajemen produk\n");
        printf("2. Manajemen stok\n");
        printf("3. Transaksi penjualan\n");
        printf("4. Riwayat dan laporan penjualan\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");
        if (scanf("%d", &pilihan) != 1) { while (getchar() != '\n'); pilihan = -1; }

        switch (pilihan) {
            case 1: menuProduk(daftarProduk, &jumlahProduk); break;
            case 2: menuStok(daftarProduk, jumlahProduk); break;
            case 3: buatTransaksi(daftarProduk, jumlahProduk, daftarTransaksi, &jumlahTransaksi); break;
            case 4: menuLaporan(daftarTransaksi, jumlahTransaksi); break;
            case 0: printf("Terima kasih telah menggunakan Fashion Store.\n"); break;
            default: printf("Pilihan tidak valid. Silakan coba lagi.\n");
        }
    } while (pilihan != 0);

    simpanProduk(daftarProduk, jumlahProduk);
    simpanTransaksi(daftarTransaksi, jumlahTransaksi);
    return 0;
}
