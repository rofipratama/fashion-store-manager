
# FASHION STORE MANAGER

## 1. Judul Program dan Anggota Kelompok

**Judul Program:** Fashion Store Manager – Program Manajemen Toko Pakaian Berbasis Bahasa C

**Anggota Kelompok:**

| No. | Nama | NIM |
|---|---|---|
| 1 | Rofi Adinata Pratama | 261402129 |
| 2 | Anugrah Aurellio Sitohang | 261402139 |
| 3 | Sashy Kirana | 261402053 |
| 4 | Muhammad Farel | 261402044 |
| 5 | Gita Marsya Silaban | 261402145 |
| 6 | Bebi Nazwa Ramadhania | 261402020 |

## 2. Deskripsi dan Skenario Program

Fashion Store Manager merupakan program berbasis bahasa C yang dibuat untuk membantu pengelolaan toko pakaian. Program ini memiliki fitur manajemen produk, manajemen stok, transaksi penjualan, serta riwayat dan laporan penjualan.

Program ini dibuat untuk membantu mengatasi masalah pencatatan produk, stok barang, dan transaksi yang masih dilakukan secara manual.

**Skenario Program:**

Ketika program dijalankan, sistem akan membaca data produk dan transaksi yang telah tersimpan. Pengguna dapat memilih menu sesuai kebutuhan, seperti menambahkan produk, mencari produk, menambah stok, melakukan transaksi penjualan, dan melihat laporan penjualan.

Pada saat transaksi, program akan memeriksa ketersediaan stok, menghitung total pembayaran, menghitung kembalian, dan menyimpan transaksi yang berhasil dilakukan.

## 3. Alur Program

Berikut alur kerja program Fashion Store Manager:

1. Program dimulai melalui fungsi `main()`.
2. Program membaca data produk dan transaksi dari file.
3. Jika data produk belum tersedia, program akan menginisialisasi 10 produk awal.
4. Program menampilkan menu utama.
5. Pengguna memilih menu yang tersedia.
6. Program menjalankan fitur sesuai pilihan pengguna.
7. Setelah fitur selesai, pengguna kembali ke menu utama.
8. Jika pengguna memilih angka 0, program menyimpan data produk dan transaksi.
9. Program selesai.

**Flowchart Sederhana:**

```text
        MULAI
          |
     Membaca Data
          |
     Menu Utama
          |
    Pilihan Pengguna
          |
   +------+------+------+
   |      |      |      |
 Produk  Stok Transaksi Laporan
   |      |      |      |
   +------+------+------+
          |
    Kembali ke Menu
          |
   Pilih 0 (Keluar)?
       /       \
     Tidak      Ya
       |         |
   Menu Ulang  Simpan Data
                 |
               SELESAI
```

## 4. Struktur Data dan Variabel Utama

Struktur data program terdapat pada file `data.h`.

### A. Struct Produk

Digunakan untuk menyimpan informasi produk pakaian.

Atribut:
- `kode`: kode produk.
- `nama`: nama produk.
- `kategori`: kategori pakaian.
- `ukuran`: ukuran produk.
- `harga`: harga produk.
- `stok`: jumlah stok produk.

### B. Struct DetailTransaksi

Digunakan untuk menyimpan rincian barang dalam transaksi.

Atribut:
- `kodeProduk`: kode produk.
- `namaProduk`: nama produk.
- `ukuran`: ukuran produk.
- `jumlah`: jumlah barang yang dibeli.
- `subtotal`: total harga barang.

### C. Struct Transaksi

Digunakan untuk menyimpan informasi transaksi penjualan.

Atribut:
- `idTransaksi`: nomor identitas transaksi.
- `jumlahItem`: jumlah jenis barang.
- `detail`: kumpulan rincian barang.
- `total`: total pembayaran.
- `pembayaran`: jumlah uang yang dibayarkan.
- `kembalian`: uang kembalian pelanggan.

### D. Konstanta Program

Konstanta terdapat pada `data.h`:

- `MAX_PRODUK = 100`: kapasitas maksimal produk.
- `MAX_TRANSAKSI = 100`: kapasitas maksimal transaksi.
- `MAX_DETAIL = 20`: kapasitas maksimal jenis barang dalam satu transaksi.

## 5. Daftar Fungsi dan Prosedur

Program dibagi menjadi beberapa file agar setiap fitur memiliki tugas masing-masing.

### A. File main.c

- `menuProduk(produk[], jumlahProduk*)`: menampilkan menu manajemen produk.
- `menuStok(produk[], jumlahProduk)`: menampilkan menu pengelolaan stok.
- `menuLaporan(transaksi[], jumlahTransaksi)`: menampilkan menu laporan.
- `main()`: fungsi utama untuk menjalankan dan menghubungkan seluruh fitur program.

### B. File produk.c dan produk.h

- `inisialisasiProduk(produk[], jumlahProduk*)`: mengisi data 10 produk awal.
- `tambahProduk(produk[], jumlahProduk*)`: menambahkan produk baru.
- `tampilkanProduk(produk[], jumlahProduk)`: menampilkan daftar produk.
- `cariProduk(produk[], jumlahProduk, kode[])`: mencari produk berdasarkan kode.

### C. File stok.c dan stok.h

- `tampilkanStok(produk[], jumlahProduk)`: menampilkan stok produk.
- `tambahStok(produk[], jumlahProduk)`: menambahkan jumlah stok.
- `kurangiStok(produk*, jumlah)`: mengurangi stok setelah transaksi berhasil.

### D. File transaksi.c dan transaksi.h

- `buatTransaksi(produk[], jumlahProduk, transaksi[], jumlahTransaksi*)`: menjalankan proses transaksi penjualan.
- `hitungSubtotal(harga, jumlah)`: menghitung subtotal harga barang.
- `hitungTotal(transaksi*)`: menghitung total transaksi.
- `hitungKembalian(pembayaran, total)`: menghitung uang kembalian.
- `tampilkanStruk(transaksi*)`: menampilkan struk pembelian.

### E. File file.c dan file.h

- `simpanProduk(produk[], jumlahProduk)`: menyimpan data produk ke file.
- `bacaProduk(produk[])`: membaca data produk dari file.
- `simpanTransaksi(transaksi[], jumlahTransaksi)`: menyimpan data transaksi.
- `bacaTransaksi(transaksi[])`: membaca data transaksi.

### F. File laporan.c dan laporan.h

- `tampilkanRiwayat(transaksi[], jumlahTransaksi)`: menampilkan riwayat transaksi.
- `hitungPendapatan(transaksi[], jumlahTransaksi)`: menghitung total pendapatan.
- `tampilkanProdukTerlaris(transaksi[], jumlahTransaksi)`: menampilkan produk dengan jumlah penjualan terbanyak.

## 6. Implementasi Teknis Tambahan

### A. File Handling

File Handling digunakan untuk menyimpan dan membaca data produk serta transaksi agar data tidak hilang ketika program ditutup.

Penerapannya terdapat pada file `file.c`, menggunakan:
- `fopen()` untuk membuka file.
- `fwrite()` untuk menyimpan data.
- `fread()` untuk membaca data.
- `fclose()` untuk menutup file.

File penyimpanan yang digunakan:
- `produk.dat`
- `transaksi.dat`

### B. Pointer

Pointer digunakan untuk mengakses dan mengubah nilai variabel melalui alamat memorinya.

Contoh penerapan terdapat pada:
- `menuProduk()` menggunakan `int *jumlahProduk`.
- `tambahProduk()` menggunakan pointer jumlah produk.
- `kurangiStok()` menggunakan `struct Produk *produk`.
- `buatTransaksi()` menggunakan `int *jumlahTransaksi`.

Pointer membantu fungsi mengubah data asli tanpa harus mengembalikan seluruh data melalui nilai return.

### C. Nested Loop

Nested Loop merupakan perulangan di dalam perulangan lainnya.

Penerapannya terdapat pada file `laporan.c`, khususnya fungsi `tampilkanProdukTerlaris()`.

Perulangan digunakan untuk memeriksa setiap transaksi dan setiap detail barang di dalam transaksi tersebut, kemudian menghitung jumlah produk yang terjual.

## 7. Cara Menjalankan Program

Program dibuat menggunakan bahasa C dan dapat dikompilasi menggunakan GCC.

**Langkah-langkah menjalankan program:**

1. Pastikan GCC sudah terinstal.
2. Buka terminal atau Command Prompt.
3. Masuk ke folder tempat file program disimpan.
4. Jalankan perintah kompilasi berikut:

```bash
gcc main.c produk.c stok.c transaksi.c file.c laporan.c -o fashion_store
```

5. Setelah proses kompilasi berhasil, jalankan program.

```bash
.\fashion_store.exe
```

## PENUTUP

Fashion Store Manager dibuat untuk membantu proses pengelolaan toko pakaian melalui sistem berbasis bahasa C. Dengan adanya fitur manajemen produk, stok, transaksi, dan laporan penjualan, proses pengelolaan toko dapat dilakukan dengan lebih terstruktur dan mudah.


## Catatan input
Untuk memudahkan input awal, nama produk dan kategori dimasukkan tanpa spasi (contoh: `Kaos_Basic` atau `Kaos`). Setiap variasi ukuran disimpan sebagai produk dengan kode unik.
