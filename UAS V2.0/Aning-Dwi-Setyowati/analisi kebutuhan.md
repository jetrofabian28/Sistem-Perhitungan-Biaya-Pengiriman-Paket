
# Analisis Kebutuhan UAS
## Sistem Perhitungan Biaya Pengiriman Paket Versi 2.0

## 1. Fitur Lama (dari UTS) yang Dipertahankan

- Perhitungan berat volumetrik menggunakan rumus panjang × lebar × tinggi / 6000.
- Penentuan berat tagihan berdasarkan nilai terbesar antara berat aktual dan berat volumetrik, kemudian dibulatkan ke atas.
- Perhitungan biaya dasar berdasarkan berat tagihan dan zona tujuan:
  - Zona A: Rp8.000/kg.
  - Zona B: Rp12.000/kg.
  - Zona C: Rp18.000/kg.
- Perhitungan biaya tambahan layanan Prioritas sebesar 40% dari biaya dasar, sedangkan layanan Reguler tidak dikenakan biaya tambahan.
- Perhitungan biaya asuransi sebesar 1% dari nilai barang dengan biaya minimum Rp5.000 apabila asuransi digunakan.
- Perhitungan total biaya pengiriman dari biaya dasar, biaya tambahan layanan, dan biaya asuransi.
- Rekapitulasi jumlah paket berdasarkan zona dan jenis layanan, total berat aktual, total berat tagihan, jumlah paket volumetrik, total asuransi, dan total pendapatan.
- Penentuan paket dengan biaya pengiriman tertinggi.

## 2. Fitur Baru

- Mengubah program dari paradigma prosedural menjadi Object-Oriented Programming (OOP).
- Menggunakan class `Paket` sebagai parent class untuk menyimpan atribut dan proses perhitungan umum.
- Menggunakan dua class turunan, yaitu `PaketReguler` dan `PaketPrioritas`.
- Menerapkan inheritance dan polymorphism untuk membedakan perhitungan biaya tambahan berdasarkan jenis layanan.
- Menyimpan banyak objek paket menggunakan `vector<unique_ptr<Paket>>` selama program berjalan.
- Menambahkan menu utama yang berulang sehingga pengguna dapat memilih fitur tanpa menjalankan ulang program.
- Menambahkan validasi input agar kesalahan masukan tidak langsung menghentikan program dan pengguna dapat kembali ke menu.
- Menambahkan fitur pencarian paket berdasarkan nomor paket.
- Menambahkan validasi nomor paket unik untuk menolak nomor paket duplikat.
- Menambahkan fitur perubahan status pengiriman menjadi Diproses, Dikirim, Terkirim, atau Dibatalkan.
- Menambahkan fitur menampilkan paket berdasarkan status pengiriman.
- Menambahkan fitur menampilkan seluruh paket yang tersimpan.
- Menambahkan fitur menghitung ulang rekapitulasi berdasarkan seluruh data paket yang tersimpan.
- Menambahkan fitur menentukan paket dengan biaya pengiriman tertinggi.

## 3. Menu

| No | Menu | Method |
|---:|---|---|
| 1 | Menambahkan Paket | `tambahPaketBaru()` |
| 2 | Menghitung Berat Volumetrik dan Berat Tagihan | `menuHitungBerat()` |
| 3 | Menghitung Biaya Pengiriman | `menuHitungBiaya()` |
| 4 | Mencari Nomor Paket | `menuCariPaket()` |
| 5 | Mengubah Status Pengiriman | `menuUbahStatus()` |
| 6 | Menampilkan Paket Berdasarkan Status | `menuTampilkanBerdasarkanStatus()` |
| 7 | Menghitung Rekapitulasi Pengiriman | `menuRekapitulasi()` |
| 8 | Menentukan Biaya Tertinggi | `menuBiayaTertinggi()` |
| 9 | Menampilkan Semua Paket | `tampilkanSemua()` |
| 0 | Keluar | `jalankanMenu()` menghentikan perulangan menu |

## 4. Data dan Class

### A. Data yang Dikelola

| Data | Tipe | Keterangan |
|---|---|---|
| `nomorPaket` | `string` | Identitas unik setiap paket. |
| `nilaiBarang` | `double` | Nilai barang dalam rupiah sebagai dasar perhitungan asuransi. |
| `beratAktual` | `double` | Berat asli paket dalam kilogram dan harus lebih dari 0. |
| `panjang` | `double` | Panjang paket dalam sentimeter dan harus lebih dari 0. |
| `lebar` | `double` | Lebar paket dalam sentimeter dan harus lebih dari 0. |
| `tinggi` | `double` | Tinggi paket dalam sentimeter dan harus lebih dari 0. |
| `zona` | `char` | Zona tujuan pengiriman, yaitu A, B, atau C. |
| `pakaiAsuransi` | `bool` | Menentukan apakah paket menggunakan asuransi atau tidak. |
| `status` | `StatusPengiriman` | Status pengiriman paket. |
| `totalBiaya` | `double` | Total biaya pengiriman yang dihitung berdasarkan komponen biaya. |
| `daftarPaket` | `vector<unique_ptr<Paket>>` | Menyimpan seluruh objek paket selama program berjalan. |

### B. Class yang Digunakan

| Class | Peran | Atribut atau Tanggung Jawab Utama |
|---|---|---|
| `Paket` | Parent class (abstract) | Menyimpan nomor paket, nilai barang, berat aktual, dimensi, zona, asuransi, status, serta method perhitungan biaya. |
| `PaketReguler` | Child class | Mewarisi class `Paket` dan memberikan biaya tambahan sebesar Rp0. |
| `PaketPrioritas` | Child class | Mewarisi class `Paket` dan memberikan biaya tambahan sebesar 40% dari biaya dasar. |
| `PengirimanManager` | Class pengelola | Mengelola daftar paket, penambahan, pencarian, perubahan status, penampilan data, dan rekapitulasi pengiriman. |
| `RekapPengiriman` | Struct rekapitulasi | Menyimpan jumlah paket per zona dan layanan, total berat, total asuransi, total pendapatan, serta data biaya tertinggi. |
| `StatusPengiriman` | Enum class | Menentukan status paket: Diproses, Dikirim, Terkirim, dan Dibatalkan. |

## 5. Batasan

- Program dijalankan melalui terminal atau console menggunakan bahasa pemrograman C++.
- Program menerapkan konsep OOP, meliputi class, object, inheritance, encapsulation, dan polymorphism.
- Penyimpanan objek paket menggunakan `vector<unique_ptr<Paket>>` sebagai array dinamis.
- Data paket hanya disimpan sementara di dalam memori selama program berjalan.
- Data akan hilang ketika program ditutup karena belum menggunakan database atau penyimpanan permanen ke file.
- Nomor paket harus unik. Nomor paket yang sudah terdaftar tidak dapat digunakan kembali untuk paket baru.
- Nilai barang tidak boleh negatif.
- Berat aktual, panjang, lebar, dan tinggi harus lebih besar dari nol.
- Zona pengiriman hanya terdiri dari A, B, dan C.
- Jenis layanan hanya terdiri dari Reguler dan Prioritas.
- Biaya tambahan layanan Prioritas adalah 40% dari biaya dasar.
- Biaya asuransi sebesar 1% dari nilai barang dengan biaya minimum Rp5.000 apabila asuransi dipilih.
- Berat tagihan menggunakan nilai terbesar antara berat aktual dan berat volumetrik, kemudian dibulatkan ke atas.
- Paket dengan status Dibatalkan tetap termasuk dalam perhitungan rekapitulasi.
- Sistem menyediakan perubahan status pengiriman, tetapi belum menerapkan aturan urutan perubahan status.
- Sistem belum menyediakan fitur menghapus paket.
- Sistem belum menyediakan fitur mengubah seluruh data paket; perubahan yang tersedia melalui menu adalah perubahan status pengiriman.
- Tidak terdapat batas kapasitas maksimum paket yang ditetapkan secara khusus karena penyimpanan menggunakan `vector`.

## 6. Kebutuhan Nonfungsional

- **Kemudahan penggunaan:** Menu dibuat berulang agar pengguna dapat memilih fitur dengan mudah tanpa menjalankan ulang program.
- **Keakuratan:** Perhitungan berat, tarif zona, layanan, asuransi, dan total biaya harus mengikuti rumus yang telah ditentukan.
- **Validasi:** Sistem harus memberikan pesan kesalahan ketika pengguna memasukkan data yang tidak sesuai ketentuan.
- **Keteraturan program:** Pemisahan fungsi ke dalam beberapa class membuat kode lebih terstruktur dan mudah dipelihara.
- **Pengelolaan memori:** Penggunaan `unique_ptr` membantu mengelola objek paket secara otomatis.
- **Konsistensi data:** Rekapitulasi dihitung berdasarkan seluruh objek paket yang masih tersimpan di dalam `vector`.

## 7. Kesimpulan

Pengembangan Sistem Perhitungan Biaya Pengiriman Paket Versi 2.0 bertujuan meningkatkan program Versi 1 yang sebelumnya menggunakan pendekatan prosedural menjadi aplikasi berbasis menu dengan konsep Object-Oriented Programming (OOP).

Pengembangan ini mempertahankan rumus utama perhitungan biaya pengiriman dari UTS, tetapi menambahkan pengelolaan objek paket, penyimpanan data menggunakan vector, pencarian paket, perubahan status, penampilan data berdasarkan status, dan rekapitulasi yang dapat dihitung kembali.

Dengan adanya pengembangan tersebut, sistem menjadi lebih terstruktur, interaktif, dan mudah dikembangkan untuk kebutuhan pengelolaan data pengiriman paket.
