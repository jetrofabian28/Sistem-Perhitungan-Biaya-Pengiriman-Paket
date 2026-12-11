
# HASIL PENGUJIAN SISTEM PENGIRIMAN PAKET VERSI 2.0

## 1. Tujuan Pengujian

Pengujian dilakukan untuk memastikan bahwa sistem perhitungan biaya pengiriman paket versi 2.0 berjalan sesuai dengan rancangan dan kebutuhan program.

Pengujian berfokus pada:
- Identifikasi layanan Reguler dan Prioritas.
- Perhitungan berat aktual dan berat volumetrik.
- Perhitungan berat tagihan dan pembulatan.
- Perhitungan tarif berdasarkan zona pengiriman.
- Perhitungan biaya tambahan layanan Prioritas.
- Perhitungan biaya asuransi.
- Perhitungan total biaya pengiriman.
- Penerapan konsep Object-Oriented Programming (OOP).
- Validasi input dan perubahan data paket.

## 2. Identitas Pengujian

| Keterangan | Informasi |
|---|---|
| Nama program | Sistem Perhitungan Biaya Pengiriman Paket |
| Versi | 2.0 |
| Bahasa pemrograman | C++ |
| Metode pengujian | Unit Testing |
| File pengujian | `uji_layanan.cpp` |
| Anggota | Aning Dwi Setyowati dan Fabian Jethro |

## 3. Skenario Pengujian

### A. Pengujian Jenis Layanan

| No. | Skenario | Hasil yang Diharapkan |
|---|---|---|
| 1 | Membuat paket layanan Reguler | Layanan dikenali sebagai Reguler |
| 2 | Membuat paket layanan Prioritas | Layanan dikenali sebagai Prioritas |

### B. Pengujian Berat Paket

| No. | Skenario | Hasil yang Diharapkan |
|---|---|---|
| 3 | Menghitung berat volumetrik | Hasil perhitungan 1 kg |
| 4 | Berat aktual lebih besar dari volumetrik | Berat tagihan menggunakan berat aktual |
| 5 | Berat aktual 2,3 kg | Dibulatkan menjadi 3 kg |
| 6 | Berat volumetrik lebih besar dari aktual | Berat tagihan menggunakan berat volumetrik |

### C. Pengujian Tarif Zona

| No. | Skenario | Hasil yang Diharapkan |
|---|---|---|
| 7 | Pengiriman Zona A | Tarif Rp8.000/kg |
| 8 | Pengiriman Zona B | Tarif Rp12.000/kg |
| 9 | Pengiriman Zona C | Tarif Rp18.000/kg |

### D. Pengujian Biaya Layanan

| No. | Skenario | Hasil yang Diharapkan |
|---|---|---|
| 10 | Menggunakan layanan Prioritas | Tambahan biaya 40% dari biaya dasar |
| 11 | Menggunakan layanan Reguler | Tidak ada tambahan biaya Prioritas |
| 12 | Menggunakan asuransi dengan nilai barang Rp100.000 | Biaya asuransi minimum Rp5.000 |
| 13 | Tidak menggunakan asuransi | Biaya asuransi Rp0 |
| 16 | Asuransi dengan nilai barang Rp1.000.000 | Biaya asuransi Rp10.000 |

### E. Pengujian Total Biaya

| No. | Skenario | Hasil yang Diharapkan |
|---|---|---|
| 14 | Paket Reguler, Zona A, 2 kg, menggunakan asuransi | Total Rp21.000 |
| 15 | Paket Prioritas, Zona A, 2 kg, menggunakan asuransi | Total Rp27.400 |

### F. Pengujian OOP dan Pengelolaan Data

| No. | Skenario | Hasil yang Diharapkan |
|---|---|---|
| 17 | Mengakses objek melalui pointer parent `Paket` | Layanan Reguler dan Prioritas dapat dikenali melalui polymorphism |
| 18 | Membuat paket baru | Status awal paket adalah Diproses |
| 19 | Mengubah status paket | Status berhasil diperbarui |
| 20 | Mengubah data penerima dan pengiriman | Data baru berhasil disimpan |

### G. Pengujian Validasi Input

| No. | Skenario | Hasil yang Diharapkan |
|---|---|---|
| 21 | Nomor paket kosong | Input ditolak |
| 22 | Nama penerima kosong | Input ditolak |
| 23 | Zona pengiriman tidak valid | Input ditolak |
| 24 | Berat paket nol | Input ditolak |
| 25 | Berat paket negatif | Input ditolak |
| 26 | Nilai barang negatif | Input ditolak |
| 27 | Dimensi paket nol | Input ditolak |
| 28 | Berat tidak hingga (Infinity) | Input ditolak |
| 29 | Berat NaN | Input ditolak |
| 30 | Status paket kosong | Perubahan ditolak dan status lama dipertahankan |
| 31 | Perubahan data dengan zona tidak valid | Perubahan ditolak dan data lama tetap konsisten |

## 4. Data Perhitungan Pengujian

Contoh perhitungan paket yang digunakan dalam pengujian:

**Data paket:**
- Nomor paket: REG001 / PRI001
- Nama penerima: Aning / Fabian Jethro
- Zona tujuan: A
- Nilai barang: Rp100.000
- Berat aktual: 2 kg
- Dimensi: 30 × 20 × 10 cm
- Asuransi: Ya

**Perhitungan berat volumetrik:**

Berat volumetrik = (Panjang × Lebar × Tinggi) / 6.000

= (30 × 20 × 10) / 6.000

= 1 kg

Berat tagihan = maksimum berat aktual dan berat volumetrik

= maksimum (2 kg, 1 kg)

= 2 kg

**Perhitungan biaya layanan Reguler:**

Biaya dasar = 2 × Rp8.000

= Rp16.000

Biaya asuransi = maksimum (1% × Rp100.000, Rp5.000)

= Rp5.000

Total biaya Reguler = Rp16.000 + Rp5.000

= **Rp21.000**

**Perhitungan biaya layanan Prioritas:**

Tambahan Prioritas = 40% × Rp16.000

= Rp6.400

Total biaya Prioritas = Rp16.000 + Rp6.400 + Rp5.000

= **Rp27.400**

## 5. Hasil Pengujian

Berdasarkan 31 skenario pada file `uji_layanan.cpp`, program menggunakan perintah `assert` untuk memeriksa kesesuaian hasil aktual dengan hasil yang diharapkan.

| Aspek | Indikator Keberhasilan |
|---|---|
| Jenis layanan | Reguler dan Prioritas teridentifikasi |
| Berat paket | Berat aktual dan volumetrik dihitung dengan benar |
| Tarif zona | Tarif A, B, dan C sesuai ketentuan |
| Biaya layanan | Tambahan Prioritas dihitung sesuai aturan |
| Asuransi | Biaya minimum dan persentase dihitung sesuai aturan |
| Total biaya | Total biaya sesuai hasil perhitungan |
| OOP | Polymorphism dapat digunakan |
| Validasi | Input tidak valid ditolak |
| Konsistensi data | Data lama tidak berubah ketika perubahan gagal |

**Catatan:** Hasil akhir pengujian harus diisi berdasarkan eksekusi aktual `uji_layanan.cpp`. Jika semua pernyataan `assert` berhasil dilewati, program akan menampilkan pesan `Semua pengujian class berhasil.`

## 6. Kesimpulan

Pengujian dirancang untuk memastikan fungsi utama perhitungan pengiriman paket versi 2.0, mulai dari pengenalan jenis layanan, perhitungan biaya, penerapan OOP, hingga validasi input.

Pengujian juga memastikan bahwa kesalahan input tidak menyebabkan perubahan data yang tidak sesuai.

Dengan adanya pengujian ini, sistem diharapkan lebih akurat, terstruktur, dan dapat digunakan untuk mengelola data pengiriman paket.

