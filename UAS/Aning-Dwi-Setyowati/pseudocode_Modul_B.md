
# Pseudocode Modul B – PengirimanManager

## A. Inisialisasi Data

MULAI

Buat objek PengirimanManager

Siapkan tempat penyimpanan objek paket
Atur kapasitas maksimal sesuai ketentuan program

## B. Menambahkan Data Paket

PROSEDUR tambahPaket

1. Periksa apakah kapasitas penyimpanan masih tersedia.
2. Jika penuh, tampilkan pesan bahwa data tidak dapat ditambahkan.
3. Jika tersedia, terima data paket.
4. Periksa kelengkapan dan validitas data.
5. Periksa apakah nomor paket sudah digunakan.
6. Jika duplikat, tampilkan pesan kesalahan.
7. Jika valid, simpan objek paket.
8. Tampilkan pesan berhasil.

SELESAI

## C. Menampilkan Seluruh Data

PROSEDUR tampilkanPaket

1. Periksa apakah data paket kosong.
2. Jika kosong, tampilkan pesan belum ada data.
3. Jika tidak kosong, lakukan perulangan.
4. Tampilkan informasi setiap objek paket.

SELESAI

## D. Mencari Paket

PROSEDUR cariPaket(nomorPaket)

1. Terima nomor paket yang dicari.
2. Lakukan pencarian linear pada kumpulan objek.
3. Bandingkan nomor paket setiap objek.
4. Jika ditemukan, tampilkan detail paket.
5. Jika tidak ditemukan, tampilkan pesan.

SELESAI

## E. Mengubah Data dan Status

PROSEDUR ubahPaket(nomorPaket)

1. Cari objek berdasarkan nomor paket.
2. Jika tidak ditemukan, tampilkan pesan.
3. Jika ditemukan, tampilkan data paket.
4. Terima perubahan data atau status.
5. Validasi perubahan.
6. Simpan perubahan.
7. Tampilkan pesan berhasil.

SELESAI

## F. Rekapitulasi

PROSEDUR rekapitulasi

1. Periksa apakah data paket tersedia.
2. Inisialisasi penghitung paket per zona.
3. Inisialisasi penghitung jenis layanan.
4. Inisialisasi total berat.
5. Inisialisasi total asuransi.
6. Inisialisasi total pendapatan.
7. Inisialisasi paket dengan biaya tertinggi.
8. Lakukan perulangan terhadap seluruh objek paket.
9. Ambil data zona, layanan, berat, asuransi, dan biaya.
10. Perbarui seluruh nilai rekapitulasi.
11. Tampilkan hasil rekapitulasi.

SELESAI

## G. Program Utama

ULANGI

Tampilkan menu aplikasi.
Terima pilihan pengguna.
Jalankan fungsi sesuai pilihan.

SAMPAI pengguna memilih keluar.

SELESAI
