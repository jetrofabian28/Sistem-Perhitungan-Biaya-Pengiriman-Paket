
# HASIL PENGUJIAN SISTEM PERHITUNGAN BIAYA PENGIRIMAN PAKET VERSI 2.0

## 1. Tujuan Pengujian

Pengujian dilakukan untuk memastikan bahwa Sistem Perhitungan Biaya Pengiriman Paket Versi 2.0 berjalan sesuai dengan kebutuhan dan rancangan program.

Versi 2.0 menggunakan pendekatan Object-Oriented Programming (OOP), yaitu dengan membagi program menjadi beberapa class yang memiliki tanggung jawab masing-masing.

Pengujian difokuskan pada:

- Pembuatan objek paket reguler dan prioritas.
- Perhitungan berat aktual dan berat volumetrik.
- Perhitungan berat tagihan.
- Perhitungan tarif berdasarkan zona.
- Perhitungan tambahan biaya prioritas.
- Perhitungan biaya asuransi.
- Perhitungan total biaya pengiriman.
- Penerapan inheritance dan polymorphism.
- Validasi data paket.
- Pengubahan status dan detail paket.
- Pengelolaan objek menggunakan PengirimanManager.
- Penambahan, pencarian, dan penghapusan paket.
- Pemeriksaan kapasitas dan duplikasi nomor paket.
- Rekapitulasi seluruh data pengiriman.

## 2. Identitas Pengujian

| Keterangan | Informasi |
|---|---|
| Nama program | Sistem Perhitungan Biaya Pengiriman Paket |
| Versi | 2.0 |
| Bahasa pemrograman | C++17 |
| Metode pengujian | Unit Testing dan pengujian pengelolaan objek |
| File pengujian | `uji_layanan_pengiriman_paket.cpp` |
| File program | 9 file source code |
| Konsep program | OOP, inheritance, polymorphism, encapsulation, vector |
| Kapasitas data | Maksimal 50 objek paket |

## 3. Lingkungan dan Struktur Pengujian

Pengujian dilakukan terhadap komponen utama program berikut:

| No. | Komponen | Bagian yang Diuji |
|---|---|---|
| 1 | Paket | Validasi dan perhitungan biaya |
| 2 | PaketReguler | Identifikasi layanan reguler |
| 3 | PaketPrioritas | Tambahan biaya prioritas |
| 4 | PengirimanManager | Pengelolaan kumpulan objek paket |
| 5 | Vector dan unique_ptr | Penyimpanan dan pengelolaan objek |
| 6 | main.cpp | Alur menu dan interaksi pengguna |

File `main.cpp` tidak disertakan ketika mengompilasi file pengujian karena sudah memiliki fungsi `main()` sendiri.

## 4. Skenario Pengujian

### A. Pengujian Jenis Layanan dan OOP

| No. | Skenario Pengujian | Hasil yang Diharapkan |
|---|---|---|
| 1 | Membuat objek PaketReguler | Layanan dikenali sebagai Reguler |
| 2 | Membuat objek PaketPrioritas | Layanan dikenali sebagai Prioritas |
| 3 | Mengakses objek melalui pointer kelas Paket | Fungsi virtual berjalan sesuai jenis objek |
| 4 | Memeriksa status awal paket | Status awal adalah Diproses |

### B. Pengujian Perhitungan Berat

| No. | Skenario Pengujian | Hasil yang Diharapkan |
|---|---|---|
| 5 | Menghitung berat volumetrik | Menghasilkan nilai panjang × lebar × tinggi / 6000 |
| 6 | Berat aktual lebih besar dari volumetrik | Berat tagihan menggunakan berat aktual |
| 7 | Berat volumetrik lebih besar dari aktual | Berat tagihan menggunakan berat volumetrik |
| 8 | Berat hasil perhitungan berupa pecahan | Berat tagihan dibulatkan ke atas |

### C. Pengujian Tarif dan Biaya

| No. | Skenario Pengujian | Hasil yang Diharapkan |
|---|---|---|
| 9 | Pengiriman Zona A | Tarif Rp8.000/kg |
| 10 | Pengiriman Zona B | Tarif Rp12.000/kg |
| 11 | Pengiriman Zona C | Tarif Rp18.000/kg |
| 12 | Menggunakan layanan Prioritas | Tambahan biaya sebesar 40% dari biaya dasar |
| 13 | Menggunakan layanan Reguler | Tidak ada tambahan biaya prioritas |
| 14 | Menggunakan asuransi | Biaya 1% nilai barang dengan minimum Rp5.000 |
| 15 | Tidak menggunakan asuransi | Biaya asuransi Rp0 |
| 16 | Menghitung total biaya | Total sesuai penjumlahan seluruh komponen biaya |

### D. Pengujian Validasi dan Perubahan Data

| No. | Skenario Pengujian | Hasil yang Diharapkan |
|---|---|---|
| 17 | Nomor paket kosong | Data ditolak |
| 18 | Nama penerima kosong | Data ditolak |
| 19 | Zona selain A, B, atau C | Data ditolak |
| 20 | Nilai barang negatif | Data ditolak |
| 21 | Berat nol atau negatif | Data ditolak |
| 22 | Dimensi nol atau negatif | Data ditolak |
| 23 | Berat bernilai Infinity atau NaN | Data ditolak |
| 24 | Mengubah status menjadi kosong | Perubahan ditolak |
| 25 | Mengubah detail dengan data tidak valid | Data lama tetap dipertahankan |
| 26 | Mengubah detail dengan data valid | Data baru berhasil disimpan |

### E. Pengujian PengirimanManager

| No. | Skenario Pengujian | Hasil yang Diharapkan |
|---|---|---|
| 27 | Menambahkan objek paket valid | Paket berhasil disimpan |
| 28 | Menambahkan objek kosong (nullptr) | Penambahan ditolak |
| 29 | Menambahkan nomor paket duplikat | Penambahan ditolak |
| 30 | Mencari nomor paket yang tersedia | Objek paket ditemukan |
| 31 | Mencari nomor paket yang tidak tersedia | Menghasilkan nullptr |
| 32 | Menghapus paket yang tersedia | Paket berhasil dihapus |
| 33 | Menghapus paket yang tidak tersedia | Penghapusan gagal |
| 34 | Menambahkan paket sampai kapasitas 50 | Daftar dinyatakan penuh |
| 35 | Menambahkan paket ketika kapasitas penuh | Penambahan ditolak |
| 36 | Memeriksa daftar kosong | Fungsi kosong() menghasilkan true |
| 37 | Memeriksa jumlah paket | Jumlah sesuai data yang tersimpan |

### F. Pengujian Tampilan dan Rekapitulasi

| No. | Skenario Pengujian | Hasil yang Diharapkan |
|---|---|---|
| 38 | Menampilkan seluruh paket | Semua objek yang tersimpan ditampilkan |
| 39 | Menampilkan data berdasarkan status | Hanya paket dengan status sesuai yang ditampilkan |
| 40 | Memproses seluruh paket | Rincian biaya seluruh paket ditampilkan |
| 41 | Membuat rekapitulasi ketika daftar kosong | Sistem memberikan pesan bahwa data belum tersedia |
| 42 | Membuat rekapitulasi ketika terdapat data | Jumlah paket, zona, layanan, berat, asuransi, dan pendapatan dihitung |
| 43 | Menentukan paket dengan biaya tertinggi | Nomor paket dengan total biaya terbesar ditampilkan |

## 5. Data Perhitungan Pengujian

Contoh data yang digunakan untuk memeriksa ketepatan perhitungan biaya:

**Data paket:**

- Nomor paket: REG001
- Nama penerima: Aning
- Zona tujuan: A
- Nilai barang: Rp100.000
- Berat aktual: 2 kg
- Panjang: 30 cm
- Lebar: 20 cm
- Tinggi: 10 cm
- Jenis layanan: Reguler
- Asuransi: Ya

### 5.1. Perhitungan Berat Volumetrik

Rumus:

Berat volumetrik = (Panjang × Lebar × Tinggi) / 6000

= (30 × 20 × 10) / 6000

= 1 kg

### 5.2. Perhitungan Berat Tagihan

Berat tagihan = Pembulatan ke atas dari nilai terbesar antara berat aktual dan volumetrik.

= maksimum (2 kg, 1 kg)

= 2 kg

### 5.3. Perhitungan Biaya Dasar

Zona A = Rp8.000/kg

Biaya dasar = 2 × Rp8.000

= Rp16.000

### 5.4. Perhitungan Biaya Asuransi

Biaya asuransi = maksimum (1% × nilai barang, Rp5.000)

= maksimum (1% × Rp100.000, Rp5.000)

= Rp5.000

### 5.5. Total Biaya Reguler

Total biaya = Biaya dasar + Biaya asuransi

= Rp16.000 + Rp5.000

= **Rp21.000**

### 5.6. Total Biaya Prioritas

Tambahan prioritas = 40% × Rp16.000

= Rp6.400

Total biaya = Rp16.000 + Rp6.400 + Rp5.000

= **Rp27.400**

## 6. Hasil Pengujian

Pengujian menggunakan pernyataan `assert` untuk memeriksa apakah hasil aktual sesuai dengan nilai yang diharapkan.

Untuk pengujian validasi, digunakan mekanisme penanganan exception `std::invalid_argument`. Sementara itu, pengujian pengelolaan data memeriksa nilai kembalian fungsi dan kondisi kumpulan objek.

| No. | Aspek Pengujian | Indikator Keberhasilan |
|---|---|---|
| 1 | Jenis layanan | Reguler dan Prioritas dapat dikenali |
| 2 | Berat paket | Perhitungan berat sesuai rumus |
| 3 | Tarif zona | Tarif A, B, dan C sesuai ketentuan |
| 4 | Biaya layanan | Tambahan prioritas sebesar 40% |
| 5 | Asuransi | Biaya sesuai persentase dan minimum |
| 6 | Total biaya | Hasil penjumlahan sesuai |
| 7 | OOP | Inheritance dan polymorphism berjalan |
| 8 | Validasi | Data tidak valid ditolak |
| 9 | Pengubahan data | Data valid tersimpan dan data tidak valid ditolak |
| 10 | Pengelolaan objek | Tambah, cari, dan hapus berjalan sesuai kondisi |
| 11 | Kapasitas | Maksimal 50 objek |
| 12 | Rekapitulasi | Data pengiriman dihitung sesuai objek tersimpan |

**Catatan status pengujian:**

Tabel skenario di atas merupakan daftar pengujian yang harus dijalankan terhadap source code terbaru. Status lulus atau gagal dan jumlah pengujian yang berhasil harus diisi berdasarkan hasil eksekusi aktual file `uji_layanan_pengiriman_paket.cpp`.

Jangan menyatakan seluruh pengujian berhasil sebelum program benar-benar dikompilasi dan dijalankan tanpa kegagalan `assert`.

## 7. Perintah Kompilasi Pengujian

Pastikan file pengujian dan seluruh file implementasi berada pada folder yang sesuai.

Gunakan perintah berikut:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
uji_layanan_pengiriman_paket.cpp \
Paket.cpp \
PaketReguler.cpp \
PaketPrioritas.cpp \
PengirimanManager.cpp \
-o uji_layanan
```

Perintah untuk menjalankan:

**Windows:**

```bash
uji_layanan.exe
```

**Linux atau macOS:**

```bash
./uji_layanan
```

Catatan:
- Jangan memasukkan `main.cpp` ke perintah kompilasi pengujian.
- Pastikan file header berada pada folder yang sama atau telah ditambahkan ke include path.
- Pastikan seluruh file `.cpp` implementasi disertakan.

## 8. Analisis Hasil Pengujian

Berdasarkan rancangan pengujian, terdapat beberapa aspek penting yang perlu diperhatikan.

1. **Ketepatan perhitungan:** Sistem harus menghasilkan berat tagihan dan biaya sesuai rumus yang ditetapkan.
2. **Validasi data:** Input yang tidak memenuhi ketentuan harus ditolak agar tidak merusak data.
3. **Pengelolaan objek:** Setiap paket harus dapat ditambahkan, dicari, dan dihapus melalui `PengirimanManager`.
4. **Konsistensi data:** Perubahan yang gagal tidak boleh menyebabkan sebagian atribut berubah.
5. **Penerapan OOP:** Kelas turunan harus memberikan perilaku layanan sesuai jenis paket.
6. **Rekapitulasi:** Informasi keseluruhan harus dihitung dari objek paket yang benar-benar tersimpan.

Pengujian juga perlu memperhatikan kondisi batas, terutama saat daftar mencapai kapasitas maksimum 50 objek dan ketika daftar belum memiliki data.

## 9. Kesimpulan

Pengujian Sistem Perhitungan Biaya Pengiriman Paket Versi 2.0 dirancang untuk memeriksa fungsi perhitungan, validasi, penerapan konsep OOP, dan pengelolaan data menggunakan `PengirimanManager`.

Dibandingkan versi sebelumnya, pengujian pada versi ini mencakup pengelolaan objek paket menggunakan `vector` dan `unique_ptr`, pemeriksaan nomor paket duplikat, kapasitas maksimum, pencarian, penghapusan, serta rekapitulasi.

Hasil akhir pengujian harus ditetapkan berdasarkan eksekusi aktual. Jika seluruh pengujian berhasil, sistem dapat dinyatakan memenuhi skenario pengujian yang telah dirancang.
