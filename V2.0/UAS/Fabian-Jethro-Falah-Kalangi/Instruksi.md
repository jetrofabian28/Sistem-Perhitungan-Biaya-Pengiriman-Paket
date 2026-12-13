1. Tentang Program

Program konsol (C++) untuk mencatat paket, menghitung berat volumetrik, berat tagihan, dan biaya pengiriman, serta melacak status dan rekap pengiriman.

2. Cara Kompilasi dan Menjalankan

Butuh compiler C++ (misalnya g++) dengan standar C++11 atau lebih baru.

bash
g++ -std=c++11 -o pengiriman Sistem_perhitungan_biaya_pengiriman_paket_V2_0.cpp
./pengiriman          # Linux/macOS
pengiriman.exe        # Windows

Menu utama langsung tampil begitu program dijalankan.

3. Aturan Perhitungan
Komponen	Aturan
Berat volumetrik	(Panjang × Lebar × Tinggi) ÷ 6000
Berat tagihan	Nilai terbesar antara berat aktual dan berat volumetrik, dibulatkan ke atas ke kg bulat
Tarif per kg	Zona A: Rp 8.000, Zona B: Rp 12.000, Zona C: Rp 18.000
Biaya dasar	Berat tagihan × tarif per kg
Layanan Reguler	Tanpa biaya tambahan
Layanan Prioritas	Tambahan 40% dari biaya dasar
Asuransi (opsional)	1% dari nilai barang, minimal Rp 5.000
Total biaya	Biaya dasar + biaya layanan + biaya asuransi
4. Menu Utama
Menu	Fungsi
1	Menambahkan paket baru
2	Menampilkan berat volumetrik dan berat tagihan suatu paket
3	Menampilkan rincian biaya suatu paket
4	Mencari paket berdasarkan nomor paket
5	Mengubah status pengiriman
6	Menampilkan daftar paket berdasarkan status
7	Rekapitulasi: jumlah per zona, total berat, dan pendapatan
8	Menentukan paket dengan biaya tertinggi
9	Menampilkan semua paket dalam bentuk tabel
0	Keluar dari program

Ketik angka menu lalu tekan Enter.

5. Langkah Penggunaan
Menu 1: Menambahkan Paket

Isi data berikut secara berurutan (tekan Enter setelah tiap isian):

Nomor Paket: tanpa spasi (contoh: PKT001) dan harus unik.
Nilai Barang (Rp): angka ≥ 0.
Berat Aktual (kg): angka > 0.
Panjang, Lebar, Tinggi (cm): masing-masing angka > 0.
Zona Tujuan: A, B, atau C (huruf kecil diterima).
Jenis Pelayanan: 1 = Reguler, 2 = Prioritas.
Asuransi: Y (ya) atau N (tidak).

Setelah sukses, tampil pesan "Paket ... berhasil ditambahkan." Status awal paket otomatis Diproses.

Menu 2, 3, 4: Melihat Data Satu Paket

Masukkan nomor paket yang sudah terdaftar. Menu 2 menampilkan berat dan dasar penagihan (aktual atau volumetrik). Menu 3 menampilkan rincian biaya. Menu 4 menampilkan detail ringkas (layanan, status, zona, berat, total).

Menu 5: Mengubah Status

Masukkan nomor paket, lalu pilih status baru:
1 Diproses, 2 Dikirim, 3 Terkirim, 4 Dibatalkan.

Menu 6: Filter Berdasarkan Status

Pilih angka 1–4 untuk menampilkan paket dengan status tersebut.

Menu 7: Rekapitulasi

Menampilkan jumlah paket per zona dan per layanan, total berat aktual dan berat tagihan, jumlah paket yang ditagih dengan berat volumetrik, total asuransi, dan total pendapatan.

Menu 8: Biaya Tertinggi

Menampilkan nomor paket dengan total biaya terbesar.

Menu 9: Semua Paket

Menampilkan tabel semua paket: nomor, layanan, zona, status, dan total biaya.

6. Contoh Penggunaan

Input paket baru:

Nomor Paket      : PKT001
Nilai Barang     : 1000000
Berat Aktual     : 2
Panjang/Lebar/Tinggi : 40 / 30 / 20
Zona             : B
Jenis Pelayanan  : 2 (Prioritas)
Asuransi         : Y

Perhitungannya:

Berat volumetrik = (40 × 30 × 20) ÷ 6000 = 4 kg, lebih besar dari berat aktual (2 kg), jadi berat tagihan = 4 kg
Biaya dasar = 4 × 12.000 = Rp 48.000
Biaya prioritas = 40% × 48.000 = Rp 19.200
Asuransi = 1% × 1.000.000 = Rp 10.000
Total = Rp 77.200
7. Catatan Penting
Data tidak disimpan permanen. Semua paket hanya ada di memori dan hilang saat program ditutup (menu 0).
Gunakan titik (.) sebagai pemisah desimal, misalnya 2.5, bukan koma.
Nomor paket tidak boleh mengandung spasi dan bersifat sensitif huruf besar/kecil (pkt001 berbeda dari PKT001).
Jika ada input yang tidak valid (huruf pada kolom angka, nilai negatif, nol pada berat/dimensi, zona selain A/B/C), program menampilkan pesan kesalahan dan kembali ke menu utama. Pengisian harus diulang dari awal.
Angka ditampilkan dengan 2 angka desimal.
Status bisa diubah ke status apa pun tanpa urutan tertentu (termasuk kembali dari "Terkirim" ke "Diproses").
Rekapitulasi (menu 7) menghitung semua paket, termasuk yang berstatus "Dibatalkan".
Bila ada beberapa paket dengan biaya tertinggi yang sama, menu 8 hanya menampilkan yang pertama kali diinput