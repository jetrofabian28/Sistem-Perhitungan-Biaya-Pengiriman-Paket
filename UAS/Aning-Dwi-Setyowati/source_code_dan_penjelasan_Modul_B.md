
# Source Code dan Penjelasan Modul B

## 1. Class PengirimanManager

Class PengirimanManager berfungsi sebagai pengelola seluruh objek paket dalam aplikasi.

Tanggung jawab utamanya adalah:
- Menyimpan objek paket.
- Mengatur penambahan data.
- Menampilkan seluruh data.
- Melakukan pencarian berdasarkan nomor paket.
- Mengubah detail dan status paket.
- Menghasilkan rekapitulasi pengiriman.

## 2. Pengelolaan Array Objek

Data paket dikelola dalam satu kumpulan objek dengan kapasitas maksimal 50 paket sesuai ketentuan proyek.

Penggunaan kumpulan objek mempermudah proses pengelolaan data dibandingkan menyimpan setiap atribut paket dalam array terpisah.

## 3. Pencarian Linear

Pencarian dilakukan dengan memeriksa nomor paket satu per satu sampai data ditemukan atau seluruh data selesai diperiksa.

## 4. Perubahan Data

Pengguna dapat memilih paket berdasarkan nomor paket, kemudian mengubah informasi yang diperbolehkan oleh program.

Sebelum perubahan disimpan, sistem melakukan validasi agar data tetap sesuai ketentuan.

## 5. Rekapitulasi

Modul B mengolah seluruh data paket untuk mendapatkan:
- Jumlah paket berdasarkan zona.
- Jumlah paket berdasarkan layanan.
- Total berat paket.
- Total biaya asuransi.
- Total pendapatan pengiriman.
- Paket dengan biaya pengiriman tertinggi.

## 6. Integrasi dengan Class Paket

PengirimanManager bekerja bersama class Paket, PaketReguler, dan PaketPrioritas.

Perhitungan biaya dan informasi paket diperoleh melalui objek paket sesuai implementasi class yang digunakan dalam program utama.

## 7. Kesimpulan

Modul B membantu pengelolaan banyak data pengiriman secara terstruktur melalui konsep OOP, pencarian objek, validasi, dan rekapitulasi.
