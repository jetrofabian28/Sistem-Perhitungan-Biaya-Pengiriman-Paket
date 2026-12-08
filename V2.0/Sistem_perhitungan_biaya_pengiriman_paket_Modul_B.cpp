#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <limits>
#include <memory>
#include <vector>
 
using namespace std;


struct RekapPengiriman {
    int zonaA = 0;
    int zonaB = 0;
    int zonaC = 0;
    int reguler = 0;
    int prioritas = 0;
    int menggunakanBeratVolumetrik = 0;
    double totalBeratAktual = 0;
    double totalBeratTagihan = 0;
    double totalAsuransi = 0;
    double totalPendapatan = 0;
    double biayaTertinggi = -1;
    string nomorPaketBiayaTertinggi;
};

//parent class

enum class StatusPengiriman { Diproses, Dikirim, Terkirim, Dibatalkan };

string statusKeString(StatusPengiriman s) {
    switch (s) {
        case StatusPengiriman::Diproses:   return "Diproses";
        case StatusPengiriman::Dikirim:    return "Dikirim";
        case StatusPengiriman::Terkirim:   return "Terkirim";
        case StatusPengiriman::Dibatalkan: return "Dibatalkan";
    }
    return "-";
}

// Parent class
class Paket {
protected:
    string nomorPaket;
    double beratAktual;
    double panjang, lebar, tinggi;
    char zona;
    double nilaiBarang;
    bool pakaiAsuransi;
    StatusPengiriman status;
    double totalBiaya;

    double tarifPerKg() const {
        if (zona == 'A') return 8000;
        if (zona == 'B') return 12000;
        return 18000;
    }
    virtual double biayaTambahan(double biayaDasarPaket) const = 0;

public:
    Paket(const string& nomor, double nilai, double berat, double p, double l,
          double t, char z, bool asuransi)
        : nomorPaket(nomor), beratAktual(berat), panjang(p), lebar(l),
          tinggi(t), zona(z), nilaiBarang(nilai), pakaiAsuransi(asuransi),
          status(StatusPengiriman::Diproses), totalBiaya(0) {}
    virtual ~Paket() {}

    virtual string jenisLayanan() const = 0;

    double beratVolumetrik() const { return (panjang * lebar * tinggi) / 6000; }
    double beratTagihan() const { return ceil(max(beratAktual, beratVolumetrik())); }
    double biayaDasar() const { return beratTagihan() * tarifPerKg(); }
    double biayaLayanan() const { return biayaTambahan(biayaDasar()); }
    double biayaAsuransi() const {
        return pakaiAsuransi ? max(0.01 * nilaiBarang, 5000.0) : 0.0;
    }
    double hitungTotalBiaya() {
        totalBiaya = biayaDasar() + biayaLayanan() + biayaAsuransi();
        return totalBiaya;
    }

    const string& getNomor() const { return nomorPaket; }
    char getZona() const { return zona; }
    double getTotalBiaya() const { return totalBiaya; }
    StatusPengiriman getStatus() const { return status; }
    void setStatus(StatusPengiriman s) { status = s; }

     
    double getBeratAktual() const { return beratAktual; }
    bool menggunakanBeratVolumetrik() const { return beratVolumetrik() > beratAktual; }

     // Fitur : tampilkan berat volumetrik dan berat tagihan dan tampilkan rincian biaya
    void tampilkanBerat() const {
        cout << "\n--- Berat Paket " << nomorPaket << " ---" << endl;
        cout << "Berat aktual: " << beratAktual << " kg" << endl;
        cout << "Dimensi (P x L x T): " << panjang << " x " << lebar
             << " x " << tinggi << " cm" << endl;
        cout << "Berat volumetrik: " << beratVolumetrik() << " kg" << endl;
        cout << "Berat tagihan: " << beratTagihan() << " kg" << endl;
        cout << "Dasar penagihan: "
             << (menggunakanBeratVolumetrik() ? "Berat volumetrik" : "Berat aktual")
             << endl;
    }

    void tampilkanBiaya() const {
        cout << "\n--- Rincian Biaya Paket " << nomorPaket << " ---" << endl;
        cout << "Jenis layanan: " << jenisLayanan() << endl;
        cout << "Zona tujuan: " << zona << endl;
        cout << "Berat tagihan: " << beratTagihan() << " kg" << endl;
        cout << "Biaya dasar: Rp " << biayaDasar() << endl;
        cout << "Biaya tambahan pelayanan: Rp " << biayaLayanan() << endl;
        cout << "Biaya asuransi: Rp " << biayaAsuransi() << endl;
        cout << "Total biaya: Rp " << totalBiaya << endl;
    }

    void tampilkanRincian() const {
        cout << "\n--- Detail Paket " << nomorPaket << " ---" << endl;
        cout << "Jenis layanan: " << jenisLayanan() << endl;
        cout << "Status pengiriman: " << statusKeString(status) << endl;
        cout << "Zona tujuan: " << zona << endl;
        cout << "Berat aktual: " << beratAktual << " kg" << endl;
        cout << "Berat tagihan: " << beratTagihan() << " kg" << endl;
        cout << "Total biaya: Rp " << totalBiaya << endl;
    }
};

// Child class: tarif reguler
class PaketReguler : public Paket {
protected:
    double biayaTambahan(double) const override { return 0; }
public:
    PaketReguler(const string& nomor, double nilai, double berat, double p,
                 double l, double t, char z, bool asuransi)
        : Paket(nomor, nilai, berat, p, l, t, z, asuransi) {
        hitungTotalBiaya();
    }
    string jenisLayanan() const override { return "Reguler"; }
};
// Child class: tambahan biaya prioritas 40%
class PaketPrioritas : public Paket {
protected:
    double biayaTambahan(double biayaDasarPaket) const override {
        return 0.40 * biayaDasarPaket;
    }
public:
    PaketPrioritas(const string& nomor, double nilai, double berat, double p,
                   double l, double t, char z, bool asuransi)
        : Paket(nomor, nilai, berat, p, l, t, z, asuransi) {
        hitungTotalBiaya();
    }
    string jenisLayanan() const override { return "Prioritas"; }
};

// Helper input: membaca angka, gagal jika bukan angka / negatif / (nol bila tidak boleh)
bool bacaAngka(const string& label, double& nilai, bool bolehNol) {
    cout << label;
    if (!(cin >> nilai) || !isfinite(nilai) || nilai < 0 || (!bolehNol && nilai == 0)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }
    return true;
}

// penyimpanan paket dan status pengiriman
class PengirimanManager {
private:
    vector<unique_ptr<Paket> > daftarPaket;

    Paket* cariPaket(const string& nomor) const {
        for (size_t i = 0; i < daftarPaket.size(); ++i) {
            if (daftarPaket[i]->getNomor() == nomor) return daftarPaket[i].get();
        }
        return nullptr;
    }

// Meminta nomor paket lalu mencari; mengembalikan nullptr apabila tidak ada
    Paket* mintaDanCariPaket() const {
        string nomor;
        cout << "Masukkan Nomor Paket: ";
        cin >> nomor;
        Paket* p = cariPaket(nomor);
        if (p == nullptr) cout << "Paket tidak ditemukan." << endl;
        return p;
    }

public:
    void tambahPaket(Paket* paket) { daftarPaket.push_back(unique_ptr<Paket>(paket)); }
   // Fitur 1: menambahkan paket (input data dipindahkan dari main)
    void tambahPaketBaru() {
        string nomor_paket;
        double nilai_barang, berat_aktual, panjang, lebar, tinggi;
        char zona_tujuan, pilihan_asuransi;
        int jenis_pelayanan;

        cout << "\n=== Tambah Paket Baru ===" << endl;
        cout << "Masukkan Nomor Paket: ";
        if (!(cin >> nomor_paket)) {
            cin.clear();
            cout << "Nomor paket tidak valid." << endl;
            return;
        }
        if (cariPaket(nomor_paket) != nullptr) {
            cout << "Nomor paket sudah terdaftar." << endl;
            return;
        }
        if (!bacaAngka("Masukkan nilai Barang (Rp): ", nilai_barang, true)) {
            cout << "Nilai barang harus berupa angka yang tidak negatif." << endl;
            return;
        }
        if (!bacaAngka("Masukkan Berat Aktual (kg): ", berat_aktual, false)) {
            cout << "Berat aktual harus berupa angka lebih dari 0." << endl;
            return;
        }
        if (!bacaAngka("Masukkan Panjang (cm): ", panjang, false)) {
            cout << "Panjang harus berupa angka lebih dari 0." << endl;
            return;
        }
        if (!bacaAngka("Masukkan Lebar (cm): ", lebar, false)) {
            cout << "Lebar harus berupa angka lebih dari 0." << endl;
            return;
        }
        if (!bacaAngka("Masukkan Tinggi (cm): ", tinggi, false)) {
            cout << "Tinggi harus berupa angka lebih dari 0." << endl;
            return;
        }

        cout << "Masukkan Zona Tujuan (A/B/C): ";
        if (!(cin >> zona_tujuan)) {
            cin.clear();
            cout << "Zona tujuan tidak valid." << endl;
            return;
        }
        zona_tujuan = static_cast<char>(toupper(static_cast<unsigned char>(zona_tujuan)));
        if (zona_tujuan != 'A' && zona_tujuan != 'B' && zona_tujuan != 'C') {
            cout << "Zona tujuan harus A, B, atau C." << endl;
            return;
        }

        cout << "Jenis Pelayanan (1. Reguler, 2. Prioritas): ";
        if (!(cin >> jenis_pelayanan) || (jenis_pelayanan != 1 && jenis_pelayanan != 2)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Jenis pelayanan harus 1 (Reguler) atau 2 (Prioritas)." << endl;
            return;
        }

        cout << "Apakah ingin menggunakan asuransi? (Y/N): ";
        if (!(cin >> pilihan_asuransi)) {
            cin.clear();
            cout << "Pilihan asuransi tidak valid." << endl;
            return;
        }
        pilihan_asuransi = static_cast<char>(toupper(static_cast<unsigned char>(pilihan_asuransi)));
        if (pilihan_asuransi != 'Y' && pilihan_asuransi != 'N') {
            cout << "Pilihan asuransi harus Y atau N." << endl;
            return;
        }

        if (jenis_pelayanan == 1) {
            tambahPaket(new PaketReguler(nomor_paket, nilai_barang, berat_aktual,
                panjang, lebar, tinggi, zona_tujuan, pilihan_asuransi == 'Y'));
        } else {
            tambahPaket(new PaketPrioritas(nomor_paket, nilai_barang, berat_aktual,
                panjang, lebar, tinggi, zona_tujuan, pilihan_asuransi == 'Y'));
        }
        cout << "Paket " << nomor_paket << " berhasil ditambahkan." << endl;
    }

    // Fitur 2: berat volumetrik dan berat tagihan
    void menuHitungBerat() const {
        Paket* p = mintaDanCariPaket();
        if (p != nullptr) p->tampilkanBerat();
    }

    // Fitur 3: hitung biaya
    void menuHitungBiaya() const {
        Paket* p = mintaDanCariPaket();
        if (p != nullptr) p->tampilkanBiaya();
    }

    // Fitur 4: cari nomor paket
    void menuCariPaket() const {
        Paket* p = mintaDanCariPaket();
        if (p != nullptr) p->tampilkanRincian();
    }

    // Fitur 5: ubah status pengiriman
    void menuUbahStatus() {
        Paket* p = mintaDanCariPaket();
        if (p == nullptr) return;
        cout << "Status saat ini: " << statusKeString(p->getStatus()) << endl;
        cout << "1. Diproses  2. Dikirim  3. Terkirim  4. Dibatalkan" << endl;
        cout << "Pilih status baru: ";
        int s;
        if (cin >> s && s >= 1 && s <= 4) {
            p->setStatus(static_cast<StatusPengiriman>(s - 1));
            cout << "Status diubah menjadi " << statusKeString(p->getStatus()) << "." << endl;
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Pilihan status tidak valid." << endl;
        }
    }

    // Fitur 6: tampilkan berdasarkan status
    void menuTampilkanBerdasarkanStatus() const {
        cout << "1. Diproses  2. Dikirim  3. Terkirim  4. Dibatalkan" << endl;
        cout << "Pilih status yang ditampilkan: ";
        int s;
        if (cin >> s && s >= 1 && s <= 4) {
            tampilkanSemua(s - 1);
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Pilihan status tidak valid." << endl;
        }
    }

    // Fitur 7: jumlah per zona, total berat, dan pendapatan (dihitung dari data tersimpan)
    void menuRekapitulasi() const {
        if (daftarPaket.empty()) {
            cout << "Belum ada paket." << endl;
            return;
        }
        RekapPengiriman rekap;
        for (size_t i = 0; i < daftarPaket.size(); ++i) {
            const Paket& p = *daftarPaket[i];
            if (p.getZona() == 'A') ++rekap.zonaA;
            else if (p.getZona() == 'B') ++rekap.zonaB;
            else ++rekap.zonaC;
            if (p.jenisLayanan() == "Reguler") ++rekap.reguler;
            else ++rekap.prioritas;
            if (p.menggunakanBeratVolumetrik()) ++rekap.menggunakanBeratVolumetrik;
            rekap.totalBeratAktual += p.getBeratAktual();
            rekap.totalBeratTagihan += p.beratTagihan();
            rekap.totalAsuransi += p.biayaAsuransi();
            rekap.totalPendapatan += p.getTotalBiaya();
        }
        cout << "\n========== REKAPITULASI PENGIRIMAN ==========" << endl;
        cout << "Jumlah paket zona A: " << rekap.zonaA << endl;
        cout << "Jumlah paket zona B: " << rekap.zonaB << endl;
        cout << "Jumlah paket zona C: " << rekap.zonaC << endl;
        cout << "Jumlah paket reguler: " << rekap.reguler << endl;
        cout << "Jumlah paket prioritas: " << rekap.prioritas << endl;
        cout << "Total berat aktual: " << rekap.totalBeratAktual << " kg" << endl;
        cout << "Total berat tagihan: " << rekap.totalBeratTagihan << " kg" << endl;
        cout << "Paket menggunakan berat volumetrik: "
             << rekap.menggunakanBeratVolumetrik << endl;
        cout << "Total asuransi: Rp " << rekap.totalAsuransi << endl;
        cout << "Total pendapatan: Rp " << rekap.totalPendapatan << endl;
    }

    // Fitur 8: menentukan biaya tertinggi
    void menuBiayaTertinggi() const {
        if (daftarPaket.empty()) {
            cout << "Belum ada paket." << endl;
            return;
        }
        const Paket* tertinggi = daftarPaket[0].get();
        for (size_t i = 1; i < daftarPaket.size(); ++i) {
            if (daftarPaket[i]->getTotalBiaya() > tertinggi->getTotalBiaya())
                tertinggi = daftarPaket[i].get();
        }
        cout << "\nPaket dengan biaya tertinggi: " << tertinggi->getNomor()
             << " (Rp " << tertinggi->getTotalBiaya() << ")" << endl;
    }


    // filterStatus = -1 menampilkan semua; 0..3 menampilkan status tertentu
    void tampilkanSemua(int filterStatus = -1) const {
        cout << "\n" << left << setw(12) << "No. Paket" << setw(11) << "Layanan"
             << setw(6) << "Zona" << setw(13) << "Status" << right
             << setw(16) << "Total Biaya (Rp)" << endl;
        cout << string(58, '-') << endl;
        int jumlah = 0;
        for (size_t i = 0; i < daftarPaket.size(); ++i) {
            const Paket& p = *daftarPaket[i];
            if (filterStatus != -1 && static_cast<int>(p.getStatus()) != filterStatus)
                continue;
            ++jumlah;
            cout << left << setw(12) << p.getNomor() << setw(11)
                 << p.jenisLayanan() << setw(6) << p.getZona() << setw(13)
                 << statusKeString(p.getStatus()) << right << setw(16)
                 << p.getTotalBiaya() << endl;
        }
        if (jumlah == 0) cout << "(Tidak ada paket)" << endl;
    }

// Menu utama berisi 8 fitur wajib
    void jalankanMenu() {
        int pilihan = -1;
        do {
            cout << "\n===== SISTEM PERHITUNGAN BIAYA PENGIRIMAN PAKET =====" << endl;
            cout << "1. Menambahkan paket" << endl;
            cout << "2. Menghitung berat volumetrik dan berat tagihan" << endl;
            cout << "3. Menghitung biaya" << endl;
            cout << "4. Mencari nomor paket" << endl;
            cout << "5. Mengubah status pengiriman" << endl;
            cout << "6. Menampilkan berdasarkan status" << endl;
            cout << "7. Menghitung jumlah per zona, total berat, dan pendapatan" << endl;
            cout << "8. Menentukan biaya tertinggi" << endl;
            cout << "9. Tampilkan semua paket" << endl;
            cout << "0. Keluar" << endl;
            cout << "Pilih menu: ";
            if (!(cin >> pilihan)) {
                if (cin.eof()) break;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                pilihan = -1;
                cout << "Input tidak valid." << endl;
                continue;
            }
            switch (pilihan) {
                case 1: tambahPaketBaru(); break;
                case 2: menuHitungBerat(); break;
                case 3: menuHitungBiaya(); break;
                case 4: menuCariPaket(); break;
                case 5: menuUbahStatus(); break;
                case 6: menuTampilkanBerdasarkanStatus(); break;
                case 7: menuRekapitulasi(); break;
                case 8: menuBiayaTertinggi(); break;
                case 9: tampilkanSemua(); break;
                case 0: cout << "Terima kasih." << endl; break;
                default: cout << "Menu tidak tersedia." << endl;
            }
        } while (pilihan != 0);
    }
};

int main() {
    int jumlah_paket;
    cout << "Masukkan jumlah paket: ";
    if (!(cin >> jumlah_paket) || jumlah_paket <= 0) {
        cerr << "Jumlah paket harus berupa bilangan bulat lebih dari 0." << endl;
        return 1;
    }

    RekapPengiriman rekap;
    PengirimanManager manager;
    const double tarifZonaA = 8000;
    const double tarifZonaB = 12000;
    const double tarifZonaC = 18000;

    cout << fixed << setprecision(2);

    for (int i = 1; i <= jumlah_paket; ++i) {
        string nomor_paket;
        double nilai_barang;
        double berat_aktual;
        double panjang;
        double lebar;
        double tinggi;
        char zona_tujuan;
        char pilihan_asuransi;
        int jenis_pelayanan;

        cout << "\n=== Data Paket " << i << " ===" << endl;
        cout << "Masukkan Nomor Paket: ";
        if (!(cin >> nomor_paket)) {
            cerr << "Nomor paket tidak valid." << endl;
            return 1;
        }

        cout << "Masukkan nilai Barang (Rp): ";
        if (!(cin >> nilai_barang) || !isfinite(nilai_barang) || nilai_barang < 0) {
            cerr << "Nilai barang harus berupa angka yang tidak negatif." << endl;
            return 1;
        }

        cout << "Masukkan Berat Aktual (kg): ";
        if (!(cin >> berat_aktual) || !isfinite(berat_aktual) || berat_aktual <= 0) {
            cerr << "Berat aktual harus berupa angka lebih dari 0." << endl;
            return 1;
        }

        cout << "Masukkan Panjang (cm): ";
        if (!(cin >> panjang) || !isfinite(panjang) || panjang <= 0) {
            cerr << "Panjang harus berupa angka lebih dari 0." << endl;
            return 1;
        }

        cout << "Masukkan Lebar (cm): ";
        if (!(cin >> lebar) || !isfinite(lebar) || lebar <= 0) {
            cerr << "Lebar harus berupa angka lebih dari 0." << endl;
            return 1;
        }

        cout << "Masukkan Tinggi (cm): ";
        if (!(cin >> tinggi) || !isfinite(tinggi) || tinggi <= 0) {
            cerr << "Tinggi harus berupa angka lebih dari 0." << endl;
            return 1;
        }

        cout << "Masukkan Zona Tujuan (A/B/C): ";
        if (!(cin >> zona_tujuan)) {
            cerr << "Zona tujuan tidak valid." << endl;
            return 1;
        }
        zona_tujuan = static_cast<char>(
            toupper(static_cast<unsigned char>(zona_tujuan)));

        double tarif_per_kg;
        if (zona_tujuan == 'A') {
            tarif_per_kg = tarifZonaA;
            ++rekap.zonaA;
        } else if (zona_tujuan == 'B') {
            tarif_per_kg = tarifZonaB;
            ++rekap.zonaB;
        } else if (zona_tujuan == 'C') {
            tarif_per_kg = tarifZonaC;
            ++rekap.zonaC;
        } else {
            cerr << "Zona tujuan harus A, B, atau C." << endl;
            return 1;
        }

        cout << "Jenis Pelayanan (1. Reguler, 2. Prioritas): ";
        if (!(cin >> jenis_pelayanan) ||
            (jenis_pelayanan != 1 && jenis_pelayanan != 2)) {
            cerr << "Jenis pelayanan harus 1 (Reguler) atau 2 (Prioritas)." << endl;
            return 1;
        }

        cout << "Apakah ingin menggunakan asuransi? (Y/N): ";
        if (!(cin >> pilihan_asuransi)) {
            cerr << "Pilihan asuransi tidak valid." << endl;
            return 1;
        }
        pilihan_asuransi = static_cast<char>(
            toupper(static_cast<unsigned char>(pilihan_asuransi)));
        if (pilihan_asuransi != 'Y' && pilihan_asuransi != 'N') {
            cerr << "Pilihan asuransi harus Y atau N." << endl;
            return 1;
        }

        const double berat_volumetrik = (panjang * lebar * tinggi) / 6000;
        const bool menggunakanBeratVolumetrik = berat_volumetrik > berat_aktual;
        const double berat_tagihan =
            ceil(max(berat_aktual, berat_volumetrik));
        const double biaya_dasar = berat_tagihan * tarif_per_kg;
        const double biaya_tambahan =
            jenis_pelayanan == 2 ? 0.40 * biaya_dasar : 0;
        double biaya_asuransi = 0;

        if (pilihan_asuransi == 'Y') {
            biaya_asuransi = max(0.01 * nilai_barang, 5000.0);
        }

        const double total_biaya =
            biaya_dasar + biaya_tambahan + biaya_asuransi;

        if (jenis_pelayanan == 1) {
            ++rekap.reguler;
        } else {
            ++rekap.prioritas;
        }
        if (menggunakanBeratVolumetrik) {
            ++rekap.menggunakanBeratVolumetrik;
        }

        rekap.totalBeratAktual += berat_aktual;
        rekap.totalBeratTagihan += berat_tagihan;
        rekap.totalAsuransi += biaya_asuransi;
        rekap.totalPendapatan += total_biaya;

        if (total_biaya > rekap.biayaTertinggi) {
            rekap.biayaTertinggi = total_biaya;
            rekap.nomorPaketBiayaTertinggi = nomor_paket;
        }

        cout << "\n--- Rincian Biaya Paket " << nomor_paket << " ---" << endl;
        cout << "Zona tujuan: " << zona_tujuan << endl;
        cout << "Berat volumetrik: " << berat_volumetrik << " kg" << endl;
        cout << "Berat tagihan: " << berat_tagihan << " kg" << endl;
        cout << "Biaya dasar: Rp " << biaya_dasar << endl;
        cout << "Biaya tambahan pelayanan: Rp " << biaya_tambahan << endl;
        cout << "Biaya asuransi: Rp " << biaya_asuransi << endl;
        cout << "Total biaya: Rp " << total_biaya << endl;

        if (jenis_pelayanan == 1) {
            manager.tambahPaket(new PaketReguler(nomor_paket, nilai_barang,
                berat_aktual, panjang, lebar, tinggi, zona_tujuan,
                pilihan_asuransi == 'Y'));
        } else {
            manager.tambahPaket(new PaketPrioritas(nomor_paket, nilai_barang,
                berat_aktual, panjang, lebar, tinggi, zona_tujuan,
                pilihan_asuransi == 'Y'));
        }
    }

    cout << "\n========== REKAPITULASI PENGIRIMAN ==========" << endl;
    cout << "Jumlah paket zona A: " << rekap.zonaA << endl;
    cout << "Jumlah paket zona B: " << rekap.zonaB << endl;
    cout << "Jumlah paket zona C: " << rekap.zonaC << endl;
    cout << "Jumlah paket reguler: " << rekap.reguler << endl;
    cout << "Jumlah paket prioritas: " << rekap.prioritas << endl;
    cout << "Total berat aktual: " << rekap.totalBeratAktual << " kg" << endl;
    cout << "Total berat tagihan: " << rekap.totalBeratTagihan << " kg" << endl;
    cout << "Paket menggunakan berat volumetrik: "
         << rekap.menggunakanBeratVolumetrik << endl;
    cout << "Total asuransi: Rp " << rekap.totalAsuransi << endl;
    cout << "Total pendapatan: Rp " << rekap.totalPendapatan << endl;
    cout << "Paket dengan biaya tertinggi: "
         << rekap.nomorPaketBiayaTertinggi << " (Rp "
         << rekap.biayaTertinggi << ")" << endl;

    manager.jalankanMenu();

    return 0;
}
