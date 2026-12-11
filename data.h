#ifndef DATA_H
#define DATA_H

#define MAX_PRODUK 100
#define MAX_TRANSAKSI 100
#define MAX_DETAIL 20

struct Produk {
    char kode[10];
    char nama[50];
    char kategori[30];
    char ukuran[5];
    int harga;
    int stok;
};

struct DetailTransaksi {
    char kodeProduk[10];
    char namaProduk[50];
    char ukuran[5];
    int jumlah;
    int subtotal;
};

struct Transaksi {
    char idTransaksi[10];
    int jumlahItem;
    struct DetailTransaksi detail[MAX_DETAIL];
    int total;
    int pembayaran;
    int kembalian;
};

#endif
