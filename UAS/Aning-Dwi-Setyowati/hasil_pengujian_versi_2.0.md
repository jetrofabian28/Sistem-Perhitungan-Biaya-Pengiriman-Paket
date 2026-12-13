
# HASIL PENGUJIAN SISTEM PERHITUNGAN BIAYA PENGIRIMAN PAKET UAS

## 1. Tujuan Pengujian

Pengujian dilakukan untuk memastikan bahwa implementasi class `Paket`, `PaketReguler`, dan `PaketPrioritas` dapat menjalankan proses perhitungan serta validasi data sesuai rancangan sistem.

Pengujian juga bertujuan memastikan penerapan konsep Object-Oriented Programming (OOP), seperti inheritance dan polymorphism, berjalan sesuai skenario yang dirancang.

## 2. Lingkungan Pengujian

| Komponen | Keterangan |
|---|---|
| Bahasa pemrograman | C++ |
| Standar bahasa | C++17 |
| File pengujian | `uji_layanan_pengiriman_paket.cpp` |
| Compiler | G++ |
| Metode pengujian | Unit testing menggunakan `assert` |
| Jumlah skenario | 31 pengujian |

## 3. Hasil Pengujian

Pengujian terdiri dari 31 skenario yang mencakup pembuatan objek, perhitungan berat, biaya pengiriman, asuransi, perubahan status, perubahan data, polymorphism, dan validasi input.

| No. | Skenario Pengujian | Hasil yang Diharapkan | Status |
|---:|---|---|---|
| 1 | Membuat objek Paket Reguler | Objek berhasil dibuat dan layanan dikenali sebagai Reguler. | Lulus* |
| 2 | Membuat objek Paket Prioritas | Objek berhasil dibuat dan layanan dikenali sebagai Prioritas. | Lulus* |
| 3 | Menghitung berat volumetrik | Berat volumetrik sebesar 1 kg. | Lulus* |
| 4 | Menghitung berat tagihan berdasarkan berat aktual | Berat tagihan sebesar 2 kg. | Lulus* |
| 5 | Menghitung berat tagihan berdasarkan volumetrik | Berat volumetrik dan tagihan sebesar 12 kg. | Lulus* |
| 6 | Menguji pembulatan berat | Berat 2,3 kg dibulatkan menjadi 3 kg. | Lulus* |
| 7 | Menghitung tarif Zona A | Tarif Rp8.000/kg dan biaya dasar Rp16.000. | Lulus* |
| 8 | Menghitung tarif Zona B | Tarif Rp12.000/kg dan biaya dasar Rp24.000. | Lulus* |
| 9 | Menghitung tarif Zona C | Tarif Rp18.000/kg dan biaya dasar Rp36.000. | Lulus* |
| 10 | Menghitung biaya layanan Prioritas | Tambahan biaya sebesar 40% dari biaya dasar, yaitu Rp6.400. | Lulus* |
| 11 | Menghitung biaya layanan Reguler | Tidak ada tambahan biaya Prioritas. | Lulus* |
| 12 | Menghitung biaya asuransi minimum | Biaya asuransi sebesar Rp5.000. | Lulus* |
| 13 | Menghitung paket tanpa asuransi | Biaya asuransi sebesar Rp0. | Lulus* |
| 14 | Menghitung total biaya Reguler | Total biaya sebesar Rp21.000. | Lulus* |
| 15 | Menghitung total biaya Prioritas | Total biaya sebesar Rp27.400. | Lulus* |
| 16 | Menghitung asuransi 1% dari nilai barang | Biaya asuransi sebesar Rp10.000. | Lulus* |
| 17 | Menguji polymorphism | Objek Reguler dan Prioritas menghasilkan layanan dan biaya sesuai jenisnya. | Lulus* |
| 18 | Memeriksa status awal paket | Status awal adalah Diproses. | Lulus* |
| 19 | Mengubah status paket | Status berubah menjadi Selesai. | Lulus* |
| 20 | Mengubah data paket | Data zona, berat, dan asuransi berhasil diperbarui. | Lulus* |
| 21 | Memasukkan nomor paket kosong | Sistem menolak data dengan `invalid_argument`. | Lulus* |
| 22 | Memasukkan nama penerima kosong | Sistem menolak data dengan `invalid_argument`. | Lulus* |
| 23 | Memasukkan zona tidak valid | Sistem menolak zona selain A, B, atau C. | Lulus* |
| 24 | Memasukkan berat nol | Sistem menolak berat yang bernilai nol. | Lulus* |
| 25 | Memasukkan berat negatif | Sistem menolak berat negatif. | Lulus* |
| 26 | Memasukkan nilai barang negatif | Sistem menolak nilai barang negatif. | Lulus* |
| 27 | Memasukkan dimensi nol | Sistem menolak dimensi yang bernilai nol. | Lulus* |
| 28 | Memasukkan berat tak hingga | Sistem menolak nilai infinity. | Lulus* |
| 29 | Memasukkan berat NaN | Sistem menolak nilai NaN. | Lulus* |
| 30 | Mengubah status menjadi kosong | Sistem menolak perubahan dan mempertahankan status awal. | Lulus* |
| 31 | Mengubah data dengan zona tidak valid | Sistem menolak perubahan dan mempertahankan data sebelumnya. | Lulus* |

*Keterangan: Status Lulus menunjukkan hasil yang diharapkan apabila program berhasil dikompilasi dan seluruh perintah `assert` dilewati tanpa kegagalan. Status ini perlu dikonfirmasi melalui eksekusi program.*

## 4. Rincian Hasil Perhitungan

### A. Perhitungan Berat Volumetrik

Rumus:

```text
Berat Volumetrik = (Panjang × Lebar × Tinggi) / 6000
```

Contoh:

- Panjang = 30 cm
- Lebar = 20 cm
- Tinggi = 10 cm

Hasil:

```text
(30 × 20 × 10) / 6000 = 1 kg
```

### B. Perhitungan Biaya Dasar

Tarif pengiriman berdasarkan zona:

| Zona | Tarif per Kg |
|---|---:|
| A | Rp8.000 |
| B | Rp12.000 |
| C | Rp18.000 |

Contoh paket dengan berat tagihan 2 kg dan tujuan Zona A:

```text
2 × Rp8.000 = Rp16.000
```

### C. Perhitungan Layanan Prioritas

Tambahan biaya Prioritas sebesar 40% dari biaya dasar.

Contoh:

```text
40% × Rp16.000 = Rp6.400
```

### D. Perhitungan Asuransi

Biaya asuransi sebesar 1% dari nilai barang dengan biaya minimum Rp5.000.

Contoh:

- Nilai barang = Rp100.000
- Asuransi = 1% × Rp100.000 = Rp1.000
- Biaya minimum = Rp5.000

Maka biaya asuransi yang digunakan adalah Rp5.000.

### E. Total Biaya Pengiriman

Contoh paket Prioritas:

| Komponen | Biaya |
|---|---:|
| Biaya dasar | Rp16.000 |
| Tambahan Prioritas | Rp6.400 |
| Asuransi | Rp5.000 |
| **Total biaya** | **Rp27.400** |

## 5. Pengujian Validasi Data

Pengujian validasi dilakukan untuk memastikan sistem tidak menerima data yang tidak sesuai ketentuan.

Data yang diuji meliputi:

1. Nomor paket tidak boleh kosong.
2. Nama penerima tidak boleh kosong.
3. Zona tujuan hanya menerima A, B, atau C.
4. Berat paket harus lebih besar dari nol.
5. Nilai barang tidak boleh negatif.
6. Panjang, lebar, dan tinggi harus lebih besar dari nol.
7. Nilai numerik tidak boleh berupa NaN atau infinity.
8. Status paket tidak boleh kosong.
9. Perubahan data yang tidak valid tidak boleh merusak data sebelumnya.

## 6. Pengujian Konsep OOP

Selain perhitungan dan validasi, pengujian juga mencakup penerapan konsep OOP.

| Konsep OOP | Penerapan dalam Program | Hasil yang Diharapkan |
|---|---|---|
| Class | Class `Paket`, `PaketReguler`, dan `PaketPrioritas`. | Class dapat digunakan untuk membentuk objek. |
| Object | Objek paket dibuat menggunakan constructor. | Objek menyimpan data paket. |
| Inheritance | `PaketReguler` dan `PaketPrioritas` mewarisi `Paket`. | Class turunan memperoleh anggota class induk. |
| Encapsulation | Data paket disimpan sebagai atribut `protected`. | Atribut dikelola melalui method. |
| Polymorphism | Method virtual `getLayanan()` dan `biayaPrioritas()`. | Perilaku objek berbeda sesuai jenis layanan. |
| Constructor | Constructor digunakan untuk menginisialisasi data paket. | Objek memiliki data awal yang valid. |

## 7. Kesimpulan

Berdasarkan rancangan 31 skenario pengujian, program telah mencakup pengujian pembuatan objek paket, perhitungan berat, biaya pengiriman, asuransi, perubahan status, perubahan data, penerapan konsep OOP, serta validasi input.

Pengujian menggunakan `assert` dirancang agar program dapat menghentikan proses apabila hasil aktual tidak sesuai dengan hasil yang diharapkan. Apabila seluruh pengujian berhasil dilewati, program akan menampilkan pesan bahwa pengujian telah selesai.

Dengan demikian, pengujian ini dapat digunakan sebagai dasar evaluasi terhadap fungsi-fungsi utama pada implementasi class pengiriman paket Versi 2.0.

**Catatan:** Dokumen ini merupakan hasil pengujian untuk file `uji_layanan_pengiriman_paket.cpp` mandiri. Hasilnya belum dapat dijadikan bukti bahwa seluruh fitur pada aplikasi utama Versi 2.0 telah teruji secara langsung.
