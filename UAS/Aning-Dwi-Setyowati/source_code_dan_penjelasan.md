
# SOURCE CODE DAN PENJELASAN PROGRAM
## Sistem Perhitungan Biaya Pengiriman Paket Versi 2.0

## 1. Deskripsi Program

Sistem Perhitungan Biaya Pengiriman Paket Versi 2.0 merupakan pengembangan dari program UTS yang sebelumnya menggunakan pendekatan prosedural menjadi program berbasis Object-Oriented Programming (OOP).

Program dibuat menggunakan bahasa C++17. Sistem digunakan untuk mengelola data pengiriman paket, menghitung biaya pengiriman, mengubah informasi paket, mencari data, menghapus data, serta menampilkan rekapitulasi seluruh pengiriman.

Pada versi 2.0, data paket disimpan sebagai kumpulan objek menggunakan `vector` dan `unique_ptr`. Program juga menggunakan menu berulang sehingga pengguna dapat menjalankan beberapa fitur tanpa harus memulai ulang aplikasi.

## 2. Struktur Source Code

Program terdiri dari sembilan file utama:

| No. | Nama File | Fungsi |
|---|---|---|
| 1 | `main.cpp` | Mengatur menu dan interaksi pengguna. |
| 2 | `Paket.h` | Mendefinisikan atribut dan fungsi dasar kelas Paket. |
| 3 | `Paket.cpp` | Mengimplementasikan perhitungan dan validasi paket. |
| 4 | `PaketReguler.h` | Mendefinisikan kelas turunan PaketReguler. |
| 5 | `PaketReguler.cpp` | Mengimplementasikan layanan reguler. |
| 6 | `PaketPrioritas.h` | Mendefinisikan kelas turunan PaketPrioritas. |
| 7 | `PaketPrioritas.cpp` | Mengimplementasikan layanan prioritas. |
| 8 | `PengirimanManager.h` | Mendefinisikan pengelola kumpulan data paket. |
| 9 | `PengirimanManager.cpp` | Mengimplementasikan pengelolaan dan rekapitulasi paket. |

## 3. Penjelasan Setiap Source Code

### 3.1. main.cpp

File `main.cpp` merupakan file utama yang mengatur jalannya aplikasi. File ini menampilkan menu utama, menerima input pengguna, dan memanggil fungsi sesuai pilihan menu.

Fitur utama:
1. Menambahkan data paket.
2. Menampilkan seluruh data paket.
3. Mencari paket berdasarkan nomor paket.
4. Mengubah detail dan status paket.
5. Memproses perhitungan biaya.
6. Menampilkan rekapitulasi.
7. Menampilkan informasi aplikasi.
8. Keluar dari program.

Contoh bagian kode menu utama:

```cpp
void tampilkanMenu() {
    std::cout << "\n===== SISTEM MANAJEMEN PENGIRIMAN PAKET V2.0 =====\n"
              << "1. Tambahkan Data\n"
              << "2. Tampilkan Seluruh Data\n"
              << "3. Cari Data\n"
              << "4. Ubah Data\n"
              << "5. Proses atau Hitung Data\n"
              << "6. Tampilkan Rekapitulasi\n"
              << "7. Informasi Aplikasi\n"
              << "8. Keluar\n";
}
```

Pada fungsi `main()`, program menggunakan perulangan `while (true)` agar menu tetap ditampilkan sampai pengguna memilih menu keluar.

```cpp
int main() {
    PengirimanManager manager;

    while (true) {
        tampilkanMenu();
        int pilih = pilihanInteger("Pilih menu: ");

        if (pilih == 1) tambahPaket(manager);
        else if (pilih == 2) manager.tampilkanSemua();
        else if (pilih == 3) cariPaket(manager);
        else if (pilih == 4) menuUbahData(manager);
        else if (pilih == 5) manager.prosesSemua();
        else if (pilih == 6) manager.rekap();
        else if (pilih == 7) tampilkanInformasi();
        else if (pilih == 8) {
            std::cout << "Terima kasih. Program selesai.\n";
            break;
        }
        else {
            std::cout << "Menu tidak tersedia.\n";
        }
    }

    return 0;
}
```

**Penjelasan:**

Perulangan digunakan agar pengguna dapat melakukan pengelolaan data secara berulang. Percabangan `if-else` menentukan fungsi yang dijalankan berdasarkan menu yang dipilih. Perintah `break` menghentikan perulangan ketika pengguna memilih menu keluar.

### 3.2. Paket.h

File `Paket.h` merupakan deklarasi kelas induk `Paket`. Kelas ini menjadi dasar bagi kelas `PaketReguler` dan `PaketPrioritas`.

Atribut utama:
- Nomor paket.
- Nama penerima.
- Zona tujuan.
- Status pengiriman.
- Nilai barang.
- Berat aktual.
- Panjang, lebar, dan tinggi paket.
- Pilihan asuransi.

Contoh deklarasi kelas:

```cpp
class Paket {
protected:
    std::string nomor, penerima, zona, status{"Diproses"};
    double nilaiBarang{}, beratAktual{};
    double panjang{}, lebar{}, tinggi{};
    bool asuransi{};

public:
    Paket(std::string, std::string, std::string,
          double, double, double, double, double, bool);

    virtual ~Paket() = default;

    virtual std::string getLayanan() const = 0;

    double beratVolumetrik() const;
    double beratTagihan() const;
    double biayaDasar() const;
    virtual double biayaPrioritas() const;
    double biayaAsuransi() const;
    double totalBiaya() const;

    void tampilkan() const;
    void ubahData(const std::string&, const std::string&,
                  double, double, double, double, double, bool);
};
```

**Penjelasan:**

Kelas `Paket` menggunakan atribut `protected` agar dapat diakses oleh kelas turunannya. Fungsi `getLayanan()` merupakan fungsi virtual murni karena setiap jenis layanan memiliki nama yang berbeda.

Kelas ini menerapkan konsep enkapsulasi dan abstraksi dalam OOP.

### 3.3. Paket.cpp

File `Paket.cpp` berisi implementasi fungsi yang telah dideklarasikan pada `Paket.h`.

Bagian penting dalam file ini adalah validasi data dan perhitungan biaya pengiriman.

**a. Validasi data paket**

```cpp
if (nomor.empty() || penerima.empty())
    throw std::invalid_argument(
        "Nomor dan penerima wajib diisi."
    );

if (zona != "A" && zona != "B" && zona != "C")
    throw std::invalid_argument(
        "Zona harus A, B, atau C."
    );
```

Validasi memastikan nomor paket dan penerima tidak kosong serta zona tujuan harus sesuai pilihan.

**b. Perhitungan berat volumetrik**

```cpp
double Paket::beratVolumetrik() const {
    return panjang * lebar * tinggi / 6000.0;
}
```

Berat volumetrik dihitung berdasarkan dimensi paket dengan pembagi 6000.

**c. Perhitungan berat tagihan**

```cpp
double Paket::beratTagihan() const {
    return std::ceil(
        std::max(beratAktual, beratVolumetrik())
    );
}
```

Sistem mengambil nilai terbesar antara berat aktual dan berat volumetrik, kemudian membulatkannya ke atas.

**d. Tarif berdasarkan zona**

```cpp
double Paket::tarifZona() const {
    return zona == "A" ? 8000.0 :
           (zona == "B" ? 12000.0 : 18000.0);
}
```

Tarif pengiriman:
- Zona A: Rp8.000/kg.
- Zona B: Rp12.000/kg.
- Zona C: Rp18.000/kg.

**e. Perhitungan biaya dasar**

```cpp
double Paket::biayaDasar() const {
    return beratTagihan() * tarifZona();
}
```

Biaya dasar diperoleh dari berat tagihan dikalikan tarif zona tujuan.

**f. Perhitungan asuransi**

```cpp
double Paket::biayaAsuransi() const {
    return asuransi
        ? std::max(nilaiBarang * 0.01, 5000.0)
        : 0.0;
}
```

Jika pengguna memilih asuransi, biaya asuransi sebesar 1% dari nilai barang dengan biaya minimum Rp5.000.

**g. Perhitungan total biaya**

```cpp
double Paket::totalBiaya() const {
    return biayaDasar()
         + biayaPrioritas()
         + biayaAsuransi();
}
```

Total biaya merupakan penjumlahan biaya dasar, tambahan layanan prioritas, dan biaya asuransi.

### 3.4. PaketReguler.h

File ini mendefinisikan kelas `PaketReguler` sebagai turunan dari kelas induk `Paket`.

```cpp
#pragma once
#include "Paket.h"

class PaketReguler : public Paket {
public:
    using Paket::Paket;
    std::string getLayanan() const override;
};
```

**Penjelasan:**

Kelas `PaketReguler` mewarisi atribut dan fungsi dari kelas `Paket`. Penggunaan `using Paket::Paket` memungkinkan kelas turunan menggunakan konstruktor kelas induk.

### 3.5. PaketReguler.cpp

File ini mengimplementasikan fungsi layanan reguler.

```cpp
#include "PaketReguler.h"

std::string PaketReguler::getLayanan() const {
    return "Reguler";
}
```

**Penjelasan:**

Fungsi `getLayanan()` mengembalikan teks "Reguler". Fungsi ini menggunakan `override` untuk menggantikan implementasi fungsi virtual dari kelas induk.

### 3.6. PaketPrioritas.h

File ini mendefinisikan kelas turunan `PaketPrioritas`.

```cpp
#pragma once
#include "Paket.h"

class PaketPrioritas : public Paket {
public:
    using Paket::Paket;
    std::string getLayanan() const override;
    double biayaPrioritas() const override;
};
```

**Penjelasan:**

Kelas `PaketPrioritas` mewarisi fungsi dan atribut dari kelas `Paket`. Kelas ini memiliki fungsi tambahan untuk menghitung biaya layanan prioritas.

### 3.7. PaketPrioritas.cpp

File ini berisi implementasi layanan prioritas.

```cpp
#include "PaketPrioritas.h"

std::string PaketPrioritas::getLayanan() const {
    return "Prioritas";
}

double PaketPrioritas::biayaPrioritas() const {
    return biayaDasar() * 0.40;
}
```

**Penjelasan:**

Biaya tambahan layanan prioritas adalah 40% dari biaya dasar. Fungsi `biayaPrioritas()` menggunakan `override` sehingga perhitungan biaya dapat berbeda dari layanan reguler.

### 3.8. PengirimanManager.h

File ini mendefinisikan kelas `PengirimanManager` yang bertugas mengelola kumpulan objek paket.

```cpp
#pragma once
#include "Paket.h"
#include <memory>
#include <string>
#include <vector>

class PengirimanManager {
    static constexpr std::size_t KAPASITAS_MAKSIMAL = 50;

    std::vector<std::unique_ptr<Paket>> daftar;

public:
    bool tambah(std::unique_ptr<Paket> paket);
    Paket* cari(const std::string& nomor);
    bool hapus(const std::string& nomor);

    void tampilkanSemua() const;
    void tampilkanStatus(const std::string& status) const;
    void prosesSemua() const;
    void rekap() const;

    std::size_t jumlah() const;
    bool kosong() const;
    bool penuh() const;
};
```

**Penjelasan:**

Kelas ini menggunakan `vector` untuk menyimpan kumpulan objek paket. Setiap objek dikelola menggunakan `unique_ptr` agar kepemilikan memori lebih aman.

Kapasitas maksimum daftar adalah 50 objek paket.

### 3.9. PengirimanManager.cpp

File ini berisi implementasi pengelolaan data paket.

**a. Menambahkan paket**

```cpp
bool PengirimanManager::tambah(
    std::unique_ptr<Paket> paket
) {
    if (!paket || penuh() || cari(paket->getNomor()))
        return false;

    daftar.push_back(std::move(paket));
    return true;
}
```

Fungsi ini menolak penambahan apabila objek kosong, kapasitas penuh, atau nomor paket sudah digunakan.

**b. Mencari paket**

```cpp
Paket* PengirimanManager::cari(
    const std::string& nomor
) {
    for (auto& paket : daftar) {
        if (paket->getNomor() == nomor)
            return paket.get();
    }

    return nullptr;
}
```

Pencarian dilakukan dengan membandingkan nomor paket yang dimasukkan dengan nomor paket yang tersimpan.

**c. Menghapus paket**

```cpp
bool PengirimanManager::hapus(
    const std::string& nomor
) {
    for (auto it = daftar.begin(); it != daftar.end(); ++it) {
        if ((*it)->getNomor() == nomor) {
            daftar.erase(it);
            return true;
        }
    }

    return false;
}
```

Fungsi ini menghapus objek paket berdasarkan nomor paket. Jika data tidak ditemukan, fungsi mengembalikan nilai `false`.

**d. Menampilkan seluruh data**

```cpp
void PengirimanManager::tampilkanSemua() const {
    if (kosong()) {
        std::cout << "Belum ada data paket.\n";
        return;
    }

    for (const auto& paket : daftar)
        paket->tampilkan();
}
```

Fungsi menampilkan seluruh paket yang tersimpan. Jika belum ada data, sistem memberikan informasi bahwa daftar masih kosong.

**e. Rekapitulasi**

Fungsi `rekap()` mengolah seluruh objek yang tersimpan untuk menghasilkan informasi:
- Jumlah paket.
- Jumlah paket berdasarkan zona.
- Jumlah layanan reguler dan prioritas.
- Total berat aktual.
- Total berat tagihan.
- Jumlah paket dengan berat volumetrik lebih besar.
- Total biaya asuransi.
- Total pendapatan.
- Nomor paket dengan biaya tertinggi.

Rekapitulasi dihitung berdasarkan data objek yang tersimpan dalam `vector`.

## 4. Penerapan Konsep OOP

Program Versi 2.0 menerapkan beberapa konsep utama Object-Oriented Programming.

### 4.1. Encapsulation (Enkapsulasi)

Enkapsulasi diterapkan dengan mengelompokkan atribut dan fungsi ke dalam kelas. Atribut data paket ditempatkan pada bagian `protected`, sedangkan akses dan perubahan data dilakukan melalui fungsi yang disediakan.

### 4.2. Inheritance (Pewarisan)

Pewarisan diterapkan melalui kelas `PaketReguler` dan `PaketPrioritas` yang mewarisi kelas induk `Paket`.

### 4.3. Polymorphism (Polimorfisme)

Polimorfisme diterapkan melalui fungsi virtual seperti `getLayanan()` dan `biayaPrioritas()`. Setiap kelas turunan dapat memberikan implementasi yang berbeda.

### 4.4. Abstraction (Abstraksi)

Kelas `Paket` memiliki fungsi virtual murni `getLayanan()`. Dengan demikian, kelas turunan harus menyediakan implementasi fungsi tersebut.

### 4.5. Object dan Class

Class merupakan rancangan objek, sedangkan objek merupakan hasil pembentukan dari class. Contohnya, `PaketReguler` dan `PaketPrioritas` merupakan kelas yang dapat digunakan untuk membuat objek paket.

## 5. Aturan Perhitungan Biaya

| Komponen | Aturan |
|---|---|
| Zona A | Rp8.000/kg |
| Zona B | Rp12.000/kg |
| Zona C | Rp18.000/kg |
| Berat volumetrik | Panjang × Lebar × Tinggi / 6000 |
| Berat tagihan | Pembulatan ke atas dari berat terbesar |
| Layanan reguler | Tanpa tambahan prioritas |
| Layanan prioritas | 40% dari biaya dasar |
| Asuransi | 1% nilai barang, minimum Rp5.000 |

Rumus total biaya:

**Total Biaya = Biaya Dasar + Biaya Prioritas + Biaya Asuransi**

## 6. Alur Kerja Program

1. Program dijalankan melalui `main.cpp`.
2. Sistem menampilkan menu utama.
3. Pengguna memilih menu yang tersedia.
4. Jika menambahkan paket, sistem menerima data dan melakukan validasi.
5. Data valid dibuat menjadi objek `PaketReguler` atau `PaketPrioritas`.
6. Objek disimpan melalui `PengirimanManager`.
7. Pengguna dapat menampilkan, mencari, mengubah, atau menghapus data.
8. Sistem dapat menghitung biaya dan menampilkan rekapitulasi.
9. Program berakhir ketika pengguna memilih menu keluar.

## 7. Validasi dan Penanganan Kesalahan

Program memiliki beberapa mekanisme validasi, antara lain:

- Nomor paket dan nama penerima tidak boleh kosong.
- Zona tujuan hanya menerima A, B, atau C.
- Nilai barang tidak boleh negatif.
- Berat dan dimensi paket harus lebih besar dari nol.
- Input angka yang tidak valid akan diminta kembali.
- Nomor paket yang sama tidak dapat ditambahkan.
- Data tidak dapat ditambahkan jika kapasitas mencapai 50 objek.
- Perubahan data yang tidak valid akan ditolak.
- Penghapusan data yang tidak ditemukan akan memberikan pesan.

Penanganan kesalahan menggunakan `try-catch` dan `std::invalid_argument` agar program dapat memberikan pesan kepada pengguna tanpa langsung menghentikan aplikasi.

## 8. Cara Kompilasi dan Menjalankan Program

Pastikan seluruh file `.h` dan `.cpp` berada di folder `src/uas`.

Gunakan perintah berikut untuk mengompilasi program:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
src/uas/main.cpp \
src/uas/Paket.cpp \
src/uas/PaketReguler.cpp \
src/uas/PaketPrioritas.cpp \
src/uas/PengirimanManager.cpp \
-o pengiriman
```

Untuk menjalankan program pada Linux atau macOS:

```bash
./pengiriman
```

Untuk Windows:

```bash
.\pengiriman.exe
```

Pastikan nama file dan lokasi folder sesuai dengan struktur repository.

## 9. Kesimpulan

Pengembangan Sistem Perhitungan Biaya Pengiriman Paket Versi 2.0 menunjukkan perubahan dari pendekatan prosedural menjadi pendekatan berorientasi objek.

Dengan penerapan class, object, inheritance, polymorphism, encapsulation, dan vector, pengelolaan data paket menjadi lebih terstruktur. Program juga memiliki fitur yang lebih lengkap, seperti penambahan data, pencarian, perubahan data, penghapusan, pengelolaan status, perhitungan biaya, dan rekapitulasi.

Versi 2.0 diharapkan dapat menjadi program pengelolaan pengiriman paket yang lebih terorganisasi, mudah dikembangkan, dan lebih mudah dipelihara.
