
# MODUL B — PENGELOLAAN DAN REKAPITULASI DATA PENGIRIMAN PAKET

**Nama:** Aning Dwi Setyowati  
**NIM:** 322610002  
**Mata Kuliah:** Algoritma dan Pengantar Pemrograman  
**Proyek:** Sistem Perhitungan Biaya Pengiriman Paket Versi 2.0

---

## 1. Deskripsi Modul

Modul B merupakan bagian dari Sistem Perhitungan Biaya Pengiriman Paket Versi 2.0 yang bertanggung jawab untuk mengelola kumpulan data paket yang telah dimasukkan ke dalam program.

Pada versi sebelumnya, data paket diproses secara prosedural. Pada Versi 2.0, pengelolaan data dikembangkan menggunakan konsep Object-Oriented Programming (OOP), yaitu dengan memanfaatkan class, object, inheritance, encapsulation, dan polymorphism.

Pengelolaan kumpulan objek paket dilakukan melalui class `PengirimanManager` dengan kapasitas maksimum sebanyak 50 paket.

Modul ini terintegrasi dengan Modul A sehingga data paket yang dibuat dan dihitung melalui class `Paket`, `PaketReguler`, dan `PaketPrioritas` dapat dikelola dan direkapitulasi.

## 2. Tujuan Modul

Tujuan pengembangan Modul B adalah:

1. Mengelola kumpulan data paket secara terstruktur.
2. Mempermudah proses penambahan, pencarian, dan penghapusan data paket.
3. Memungkinkan pengguna menampilkan seluruh data pengiriman.
4. Mengelola perubahan data dan status pengiriman.
5. Menghasilkan rekapitulasi data pengiriman.
6. Menghitung total berat, biaya asuransi, dan pendapatan.
7. Menentukan paket dengan biaya pengiriman tertinggi.
8. Menerapkan konsep OOP dalam pengelolaan data paket.

## 3. Tugas dan Tanggung Jawab

Pengembangan Modul B meliputi:

- Membuat dan mengembangkan class `PengirimanManager`.
- Mengelola kumpulan objek paket dengan kapasitas maksimal 50 paket.
- Menambahkan objek paket ke dalam penyimpanan.
- Menampilkan seluruh data paket.
- Mencari paket berdasarkan nomor paket.
- Menghapus data paket berdasarkan nomor paket.
- Menampilkan status pengiriman.
- Memproses seluruh paket.
- Menghasilkan rekapitulasi data pengiriman.
- Menghitung total berat, asuransi, dan pendapatan.
- Menentukan paket dengan biaya pengiriman tertinggi.
- Mencegah penambahan data kosong, data duplikat, dan data ketika kapasitas penuh.

## 4. Struktur File Modul

File program Versi 2.0 terdiri atas sembilan file utama:

| No. | Nama File | Keterangan |
|---:|---|---|
| 1 | `main.cpp` | Program utama dan menu interaksi pengguna |
| 2 | `Paket.h` | Deklarasi class induk Paket |
| 3 | `Paket.cpp` | Implementasi atribut dan fungsi class Paket |
| 4 | `PaketReguler.h` | Deklarasi class turunan PaketReguler |
| 5 | `PaketReguler.cpp` | Implementasi layanan Reguler |
| 6 | `PaketPrioritas.h` | Deklarasi class turunan PaketPrioritas |
| 7 | `PaketPrioritas.cpp` | Implementasi layanan Prioritas |
| 8 | `PengirimanManager.h` | Deklarasi class pengelola data paket |
| 9 | `PengirimanManager.cpp` | Implementasi pengelolaan dan rekapitulasi paket |

## 5. Fitur Modul B

### 5.1 Menambahkan Data Paket

Fitur ini digunakan untuk menyimpan objek paket baru ke dalam pengelolaan data.

Sebelum paket ditambahkan, sistem melakukan pemeriksaan terhadap:
- Keberadaan objek paket.
- Kapasitas penyimpanan.
- Nomor paket yang sudah terdaftar.

Paket hanya dapat ditambahkan apabila memenuhi ketentuan tersebut.

### 5.2 Menampilkan Seluruh Data Paket

Fitur ini digunakan untuk menampilkan seluruh data paket yang telah tersimpan.

Informasi paket berasal dari objek class `Paket` atau class turunannya.

### 5.3 Mencari Data Paket

Pencarian dilakukan berdasarkan nomor paket menggunakan fungsi `cari()`.

Hasil pencarian berupa objek paket apabila nomor ditemukan, atau `nullptr` apabila data tidak ditemukan.

### 5.4 Menghapus Data Paket

Fitur penghapusan digunakan untuk menghapus paket berdasarkan nomor paket melalui fungsi `hapus()`.

Apabila nomor paket ditemukan, data akan dihapus dari pengelolaan penyimpanan.

### 5.5 Menampilkan Status Pengiriman

Fitur ini digunakan untuk melihat status pengiriman setiap paket melalui fungsi `tampilkanStatus()`.

Status awal setiap paket adalah `Diproses` dan dapat diperbarui melalui fungsi perubahan status yang tersedia.

### 5.6 Memproses Seluruh Paket

Fungsi `prosesSemua()` digunakan untuk menjalankan proses terhadap seluruh objek paket yang tersimpan.

### 5.7 Rekapitulasi Pengiriman

Fungsi `rekap()` digunakan untuk menghasilkan ringkasan data pengiriman, seperti:
- Jumlah paket berdasarkan zona.
- Jumlah paket berdasarkan jenis layanan.
- Total berat pengiriman.
- Total biaya asuransi.
- Total pendapatan pengiriman.
- Jumlah paket dengan berat volumetrik.
- Paket dengan biaya pengiriman tertinggi.

## 6. Penerapan Konsep OOP

Pengembangan Modul B menggunakan beberapa konsep utama OOP.

### 6.1 Class dan Object

Class digunakan sebagai cetak biru untuk membentuk objek paket.

Class yang digunakan:
- `Paket`
- `PaketReguler`
- `PaketPrioritas`
- `PengirimanManager`

Setiap objek paket memiliki data dan perilaku sesuai class masing-masing.

### 6.2 Inheritance

Inheritance diterapkan melalui class `PaketReguler` dan `PaketPrioritas` yang mewarisi class induk `Paket`.

Dengan demikian, kedua class turunan dapat menggunakan atribut dan fungsi dasar yang telah didefinisikan pada class induk.

### 6.3 Encapsulation

Encapsulation diterapkan dengan mengatur akses terhadap atribut objek melalui bagian `private` dan menyediakan fungsi getter serta setter untuk mengelola data.

### 6.4 Polymorphism

Polymorphism diterapkan melalui fungsi virtual, seperti `getLayanan()` dan `biayaPrioritas()`.

Perilaku perhitungan biaya dapat berbeda berdasarkan objek yang digunakan:
- Paket Reguler tidak memiliki tambahan biaya Prioritas.
- Paket Prioritas memiliki tambahan biaya sebesar 40% dari biaya dasar.

### 6.5 Pengelolaan Objek

Class `PengirimanManager` menggunakan kumpulan objek paket dengan pengelolaan `unique_ptr<Paket>`.

Penggunaan pointer tersebut memungkinkan objek dari class turunan dikelola melalui class induk `Paket`.

## 7. Aturan Perhitungan Biaya

Perhitungan biaya pengiriman mengikuti ketentuan berikut:

| Komponen | Aturan |
|---|---|
| Berat Volumetrik | Panjang × Lebar × Tinggi / 6000 |
| Berat Tagihan | Berat terbesar antara berat aktual dan volumetrik, dibulatkan ke atas |
| Zona A | Rp8.000/kg |
| Zona B | Rp12.000/kg |
| Zona C | Rp18.000/kg |
| Biaya Prioritas | 40% dari biaya dasar |
| Biaya Asuransi | 1% dari nilai barang, minimal Rp5.000 |
| Layanan Reguler | Tidak dikenakan tambahan biaya Prioritas |

Total biaya dihitung berdasarkan biaya dasar, biaya tambahan Prioritas apabila digunakan, dan biaya asuransi apabila dipilih.

## 8. Validasi dan Batasan Sistem

Sistem menerapkan validasi untuk menjaga agar data yang disimpan tetap sesuai dengan ketentuan.

| No. | Kondisi | Tindakan Sistem |
|---:|---|---|
| 1 | Nomor paket kosong | Data ditolak |
| 2 | Nama penerima kosong | Data ditolak |
| 3 | Zona pengiriman tidak valid | Data ditolak |
| 4 | Nilai barang tidak valid | Data ditolak |
| 5 | Berat atau dimensi tidak valid | Data ditolak |
| 6 | Nomor paket duplikat | Penambahan ditolak |
| 7 | Objek paket kosong (`nullptr`) | Penambahan ditolak |
| 8 | Kapasitas penyimpanan penuh | Penambahan ditolak |
| 9 | Status pengiriman kosong | Perubahan status ditolak |
| 10 | Data perubahan tidak valid | Perubahan data ditolak |

**Batasan sistem:**
- Kapasitas maksimum penyimpanan adalah 50 paket.
- Nomor paket harus unik.
- Data paket harus memenuhi validasi sebelum disimpan.
- Perubahan data harus melewati proses validasi.

## 9. Pengujian Modul B

Pengujian dilakukan untuk memastikan fungsi pengelolaan data paket dapat berjalan sesuai rancangan.

Skenario pengujian meliputi:

1. Menambahkan paket baru.
2. Menambahkan paket dengan nomor duplikat.
3. Menambahkan objek paket kosong.
4. Menambahkan paket ketika kapasitas penuh.
5. Mencari paket berdasarkan nomor.
6. Mencari paket yang tidak tersedia.
7. Menghapus paket yang tersedia.
8. Menghapus paket yang tidak tersedia.
9. Menampilkan seluruh data paket.
10. Menampilkan status pengiriman.
11. Memproses seluruh paket.
12. Menampilkan rekapitulasi pengiriman.
13. Mengubah data paket dengan data valid.
14. Mengubah data paket dengan data tidak valid.
15. Mengubah status pengiriman.

Dokumentasi hasil pengujian dapat dilihat pada file `hasil_pengujian_versi_2.0.md`.

## 10. Cara Kompilasi dan Menjalankan Program

Pastikan seluruh file source berada dalam satu folder yang sesuai.

Untuk mengompilasi program utama, gunakan perintah:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Paket.cpp PaketReguler.cpp PaketPrioritas.cpp PengirimanManager.cpp -o pengiriman
```

Jalankan program:

**Linux / macOS:**
```bash
./pengiriman
```

**Windows:**
```bash
pengiriman.exe
```

## 11. Kesimpulan

Modul B Versi 2.0 dikembangkan untuk meningkatkan pengelolaan data pengiriman paket melalui penerapan konsep Object-Oriented Programming.

Penggunaan class `PengirimanManager` membuat pengelolaan objek paket menjadi lebih terstruktur dan memudahkan proses penambahan, pencarian, penghapusan, penampilan data, pemrosesan, serta rekapitulasi.

Integrasi dengan class `Paket`, `PaketReguler`, dan `PaketPrioritas` memungkinkan sistem mengelola berbagai jenis layanan pengiriman dalam satu mekanisme pengelolaan objek.

Dengan pengembangan ini, Modul B diharapkan dapat mendukung proses pengiriman paket secara lebih terorganisasi, mudah dikembangkan, dan sesuai dengan kebutuhan sistem Versi 2.0.

## 12. Kontribusi

Aning Dwi Setyowati bertanggung jawab dalam pengembangan Modul B, khususnya:

- Mengembangkan class `PengirimanManager`.
- Mengelola kumpulan objek paket.
- Mengembangkan fungsi penambahan, pencarian, dan penghapusan data.
- Mengembangkan proses penampilan dan rekapitulasi data.
- Mengintegrasikan pengelolaan data dengan class paket.
- Melakukan pengujian dan perbaikan program.
- Menyusun dokumentasi pengembangan Modul B.
