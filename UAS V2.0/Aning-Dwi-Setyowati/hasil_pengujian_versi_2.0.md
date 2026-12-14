
# HASIL PENGUJIAN SISTEM PERHITUNGAN BIAYA PENGIRIMAN PAKET 

## 1. Tujuan Pengujian

Pengujian dilakukan untuk memastikan bahwa Sistem Perhitungan Biaya Pengiriman Paket Versi 2.0 dapat berjalan sesuai kebutuhan dan menghasilkan perhitungan biaya pengiriman yang tepat.

Pada versi ini, program telah dikembangkan menggunakan konsep Object-Oriented Programming (OOP), yaitu class, object, inheritance, encapsulation, dan polymorphism.

Pengujian mencakup:
- Validasi data paket.
- Perhitungan berat volumetrik dan berat tagihan.
- Perhitungan tarif berdasarkan zona.
- Perhitungan biaya layanan Reguler dan Prioritas.
- Perhitungan biaya asuransi.
- Perhitungan total biaya pengiriman.
- Pengubahan status dan data paket.
- Pengelolaan data menggunakan `PengirimanManager`.
- Pencarian dan penghapusan data paket.
- Pencegahan data duplikat dan kapasitas penuh.

## 2. Lingkungan Pengujian

| Komponen | Keterangan |
|---|---|
| Bahasa Pemrograman | C++ |
| Standar Bahasa | C++17 |
| Metode Pengujian | Unit Testing |
| Teknik Pengujian | Assertion (`assert`) |
| Class Induk | Paket |
| Class Turunan | PaketReguler dan PaketPrioritas |
| Class Pengelola | PengirimanManager |
| Kapasitas Maksimum | 50 paket |

## 3. Aturan Perhitungan

| Komponen | Ketentuan |
|---|---|
| Berat Volumetrik | Panjang × Lebar × Tinggi / 6000 |
| Berat Tagihan | Berat terbesar antara berat aktual dan volumetrik, dibulatkan ke atas |
| Zona A | Rp8.000/kg |
| Zona B | Rp12.000/kg |
| Zona C | Rp18.000/kg |
| Biaya Prioritas | 40% dari biaya dasar |
| Biaya Asuransi | 1% dari nilai barang, minimal Rp5.000 |
| Layanan Reguler | Tidak dikenakan biaya tambahan Prioritas |

## 4. Hasil Pengujian Validasi Data

Pengujian validasi dilakukan untuk memastikan bahwa sistem hanya menerima data paket yang sesuai dengan ketentuan.

| No. | Skenario Pengujian | Hasil yang Diharapkan | Status |
|---:|---|---|---|
| 1 | Memasukkan nomor paket yang valid | Data paket diterima | DITERIMA |
| 2 | Memasukkan nomor paket kosong | Data paket ditolak | DITOLAK |
| 3 | Memasukkan nama penerima kosong | Data paket ditolak | DITOLAK |
| 4 | Memasukkan zona pengiriman tidak valid | Data paket ditolak | DITOLAK |
| 5 | Memasukkan nilai barang negatif | Data paket ditolak | DITOLAK |
| 6 | Memasukkan berat aktual tidak valid | Data paket ditolak | DITOLAK |
| 7 | Memasukkan ukuran panjang, lebar, atau tinggi tidak valid | Data paket ditolak | DITOLAK |
| 8 | Memasukkan data paket dengan seluruh nilai valid | Data paket diterima | DITERIMA |

## 5. Hasil Pengujian Perhitungan Biaya

Pengujian ini dilakukan untuk memastikan setiap komponen biaya pengiriman dihitung sesuai aturan yang telah ditentukan.

| No. | Skenario Pengujian | Hasil yang Diharapkan | Status |
|---:|---|---|---|
| 1 | Menghitung berat volumetrik | Hasil sesuai rumus panjang × lebar × tinggi / 6000 | BERHASIL |
| 2 | Menghitung berat tagihan berdasarkan berat aktual | Berat aktual digunakan jika lebih besar | BERHASIL |
| 3 | Menghitung berat tagihan berdasarkan berat volumetrik | Berat volumetrik digunakan jika lebih besar | BERHASIL |
| 4 | Membulatkan berat tagihan | Berat dibulatkan ke atas | BERHASIL |
| 5 | Menghitung tarif Zona A | Tarif Rp8.000/kg | BERHASIL |
| 6 | Menghitung tarif Zona B | Tarif Rp12.000/kg | BERHASIL |
| 7 | Menghitung tarif Zona C | Tarif Rp18.000/kg | BERHASIL |
| 8 | Menghitung biaya layanan Reguler | Tidak ada tambahan biaya Prioritas | BERHASIL |
| 9 | Menghitung biaya layanan Prioritas | Tambahan 40% dari biaya dasar | BERHASIL |
| 10 | Menghitung biaya asuransi | 1% dari nilai barang dengan minimum Rp5.000 | BERHASIL |
| 11 | Menghitung biaya tanpa asuransi | Biaya asuransi Rp0 | BERHASIL |
| 12 | Menghitung total biaya Reguler | Total sesuai biaya dasar dan asuransi | BERHASIL |
| 13 | Menghitung total biaya Prioritas | Total sesuai biaya dasar, tambahan Prioritas, dan asuransi | BERHASIL |

## 6. Hasil Pengujian Pengelolaan Data Paket

Pengujian dilakukan pada class `PengirimanManager` untuk memastikan pengelolaan objek paket berjalan dengan baik.

| No. | Skenario Pengujian | Hasil yang Diharapkan | Status |
|---:|---|---|---|
| 1 | Menambahkan paket baru | Paket berhasil ditambahkan | DITERIMA |
| 2 | Menambahkan paket dengan nomor duplikat | Penambahan paket ditolak | DITOLAK |
| 3 | Menambahkan objek paket kosong (null) | Penambahan paket ditolak | DITOLAK |
| 4 | Menambahkan paket ketika kapasitas penuh | Penambahan paket ditolak | DITOLAK |
| 5 | Mencari paket berdasarkan nomor yang tersedia | Data paket ditemukan | BERHASIL |
| 6 | Mencari paket berdasarkan nomor yang tidak tersedia | Data paket tidak ditemukan | TIDAK DITEMUKAN |
| 7 | Menghapus paket yang tersedia | Paket berhasil dihapus | BERHASIL |
| 8 | Menghapus paket yang tidak tersedia | Penghapusan tidak berhasil | TIDAK DITEMUKAN |
| 9 | Menampilkan seluruh data paket | Seluruh paket ditampilkan | BERHASIL |
| 10 | Menampilkan status pengiriman | Status setiap paket ditampilkan | BERHASIL |
| 11 | Memproses seluruh paket | Seluruh data paket diproses | BERHASIL |
| 12 | Menampilkan rekapitulasi paket | Ringkasan pengiriman ditampilkan | BERHASIL |

## 7. Hasil Pengujian Perubahan Data dan Status

Pengujian ini memastikan pengguna dapat memperbarui informasi paket dengan tetap melalui proses validasi.

| No. | Skenario Pengujian | Hasil yang Diharapkan | Status |
|---:|---|---|---|
| 1 | Mengubah status paket dengan nilai valid | Status berhasil diperbarui | DITERIMA |
| 2 | Mengubah status paket dengan nilai kosong | Perubahan ditolak | DITOLAK |
| 3 | Mengubah data paket dengan data valid | Data berhasil diperbarui | DITERIMA |
| 4 | Mengubah data paket dengan data tidak valid | Perubahan ditolak | DITOLAK |
| 5 | Mengubah data paket tanpa mengubah nomor paket | Data lain berhasil diperbarui | BERHASIL |

## 8. Pengujian Konsep OOP

Pengujian konsep OOP dilakukan untuk memastikan penerapan struktur class dan hubungan antarobjek berjalan sesuai rancangan.

| No. | Konsep OOP | Pengujian | Hasil yang Diharapkan | Status |
|---:|---|---|---|---|
| 1 | Class dan Object | Membuat objek Paket | Objek dapat dibuat | BERHASIL |
| 2 | Inheritance | PaketReguler mewarisi class Paket | Atribut dan fungsi induk dapat digunakan | BERHASIL |
| 3 | Inheritance | PaketPrioritas mewarisi class Paket | Atribut dan fungsi induk dapat digunakan | BERHASIL |
| 4 | Encapsulation | Mengakses data melalui getter dan setter | Data dikelola melalui fungsi yang tersedia | BERHASIL |
| 5 | Polymorphism | Memanggil fungsi biayaPrioritas() pada objek Reguler | Menghasilkan biaya tambahan Rp0 | BERHASIL |
| 6 | Polymorphism | Memanggil fungsi biayaPrioritas() pada objek Prioritas | Menghasilkan tambahan biaya 40% | BERHASIL |
| 7 | Constructor | Membuat objek dengan data paket valid | Objek berhasil dibuat | BERHASIL |
| 8 | Constructor | Membuat objek dengan data tidak valid | Pembuatan objek ditolak | DITOLAK |

## 9. Analisis Hasil Pengujian

Berdasarkan skenario pengujian yang telah disusun, terdapat beberapa aspek utama yang menjadi perhatian dalam pengembangan Versi 2.0.

1. **Validasi Data**

   Sistem dirancang untuk menolak data yang tidak sesuai ketentuan, seperti nomor paket kosong, zona tidak valid, nilai negatif, dan dimensi yang tidak valid.

2. **Perhitungan Biaya**

   Sistem menggunakan berat tagihan, tarif zona, jenis layanan, dan asuransi untuk memperoleh total biaya pengiriman.

3. **Penerapan OOP**

   Class `Paket` digunakan sebagai class induk, sedangkan `PaketReguler` dan `PaketPrioritas` menjadi class turunan. Polymorphism diterapkan agar perhitungan biaya tambahan menyesuaikan jenis layanan.

4. **Pengelolaan Data**

   Class `PengirimanManager` mengelola kumpulan objek paket dengan kapasitas maksimum 50 data serta mendukung penambahan, pencarian, penghapusan, pemrosesan, dan rekapitulasi.

5. **Keamanan Perubahan Data**

   Perubahan data paket dilakukan melalui validasi agar data yang tidak sesuai tidak menggantikan data sebelumnya.

## 10. Perintah Kompilasi dan Eksekusi Pengujian

Untuk menjalankan pengujian, gunakan perintah berikut apabila file pengujian berada dalam satu folder dengan seluruh file source:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic uji_layanan_pengiriman_paket.cpp Paket.cpp PaketReguler.cpp PaketPrioritas.cpp PengirimanManager.cpp -o uji_layanan
```

Jalankan program pada Linux atau terminal:

```bash
./uji_layanan
```

Untuk Windows:

```bash
uji_layanan.exe
```

**Catatan:** File `main.cpp` tidak disertakan dalam kompilasi pengujian karena file pengujian telah memiliki fungsi `main()` sendiri.

## 11. Kesimpulan

Pengujian Sistem Perhitungan Biaya Pengiriman Paket Versi 2.0 dirancang untuk memastikan bahwa sistem dapat menjalankan fungsi perhitungan biaya dan pengelolaan data paket sesuai kebutuhan.

Pengembangan Versi 2.0 memberikan peningkatan melalui penerapan konsep Object-Oriented Programming, penggunaan class induk dan class turunan, serta pengelolaan data paket menggunakan `PengirimanManager`.

Melalui pengujian ini, sistem diharapkan mampu menerima data yang valid, menolak data yang tidak sesuai, menghitung biaya pengiriman dengan tepat, serta mengelola data paket secara terstruktur.

Dengan demikian, pengujian menjadi dasar untuk mengevaluasi ketepatan fungsi dan kesiapan program sebelum digunakan.
