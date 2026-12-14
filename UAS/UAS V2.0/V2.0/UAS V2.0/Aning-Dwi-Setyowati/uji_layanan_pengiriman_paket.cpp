
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// =====================================================
// CLASS INDUK: PAKET
// =====================================================

class Paket {
protected:
    string nomorPaket;
    string namaPenerima;
    string zona;
    double nilaiBarang;
    double beratAktual;
    double panjang, lebar, tinggi;
    bool asuransi;
    string status;

    void validasi(
        const string& nama,
        const string& z,
        double nilai,
        double berat,
        double p,
        double l,
        double t
    ) const {
        if (nama.empty())
            throw invalid_argument("Nama penerima tidak boleh kosong.");

        if (z != "A" && z != "B" && z != "C")
            throw invalid_argument("Zona tidak valid.");

        if (!isfinite(nilai) || nilai < 0)
            throw invalid_argument("Nilai barang tidak valid.");

        if (!isfinite(berat) || berat <= 0)
            throw invalid_argument("Berat tidak valid.");

        if (!isfinite(p) || p <= 0 ||
            !isfinite(l) || l <= 0 ||
            !isfinite(t) || t <= 0)
            throw invalid_argument("Dimensi tidak valid.");
    }

public:
    Paket(
        string nomor,
        string nama,
        string z,
        double nilai,
        double berat,
        double p,
        double l,
        double t,
        bool menggunakanAsuransi
    ) {
        if (nomor.empty())
            throw invalid_argument("Nomor paket tidak boleh kosong.");

        validasi(nama, z, nilai, berat, p, l, t);

        nomorPaket = nomor;
        namaPenerima = nama;
        zona = z;
        nilaiBarang = nilai;
        beratAktual = berat;
        panjang = p;
        lebar = l;
        tinggi = t;
        asuransi = menggunakanAsuransi;
        status = "Diproses";
    }

    virtual ~Paket() = default;

    virtual string getLayanan() const = 0;
    virtual double biayaPrioritas() const = 0;

    double beratVolumetrik() const {
        return panjang * lebar * tinggi / 6000.0;
    }

    double beratTagihan() const {
        return ceil(max(beratAktual, beratVolumetrik()) - 1e-9);
    }

    double tarifZona() const {
        if (zona == "A") return 8000;
        if (zona == "B") return 12000;
        return 18000;
    }

    double biayaDasar() const {
        return beratTagihan() * tarifZona();
    }

    double biayaAsuransi() const {
        if (!asuransi) return 0;
        return max(nilaiBarang * 0.01, 5000.0);
    }

    double totalBiaya() const {
        return biayaDasar() + biayaPrioritas() + biayaAsuransi();
    }

    string getStatus() const {
        return status;
    }

    void setStatus(const string& statusBaru) {
        if (statusBaru.empty())
            throw invalid_argument("Status tidak boleh kosong.");

        status = statusBaru;
    }

    string getZona() const {
        return zona;
    }

    double getBeratAktual() const {
        return beratAktual;
    }

    string getNomor() const {
        return nomorPaket;
    }

    void ubahData(
        const string& nama,
        const string& z,
        double nilai,
        double berat,
        double p,
        double l,
        double t,
        bool menggunakanAsuransi
    ) {
        // Validasi dilakukan sebelum data lama diubah.
        validasi(nama, z, nilai, berat, p, l, t);

        namaPenerima = nama;
        zona = z;
        nilaiBarang = nilai;
        beratAktual = berat;
        panjang = p;
        lebar = l;
        tinggi = t;
        asuransi = menggunakanAsuransi;
    }
};

// =====================================================
// CLASS TURUNAN: PAKET REGULER
// =====================================================

class PaketReguler : public Paket {
public:
    using Paket::Paket;

    string getLayanan() const override {
        return "Reguler";
    }

    double biayaPrioritas() const override {
        return 0;
    }
};

// =====================================================
// CLASS TURUNAN: PAKET PRIORITAS
// =====================================================

class PaketPrioritas : public Paket {
public:
    using Paket::Paket;

    string getLayanan() const override {
        return "Prioritas";
    }

    double biayaPrioritas() const override {
        return biayaDasar() * 0.40;
    }
};

// =====================================================
// FUNGSI PENDUKUNG PENGUJIAN
// =====================================================

template <typename Callable>
void harusMenolak(Callable aksi, const string& namaUji) {
    bool ditolak = false;

    try {
        aksi();
    }
    catch (const invalid_argument&) {
        ditolak = true;
    }

    assert(ditolak &&
        "Input tidak valid harus menghasilkan invalid_argument.");

    cout << "[LULUS] " << namaUji << '\n';
}

bool hampirSama(double a, double b) {
    return fabs(a - b) < 0.001;
}

// =====================================================
// PROGRAM PENGUJIAN 31 SKENARIO
// =====================================================

int main() {
    cout << fixed;

    cout << "================================================\n";
    cout << "   PENGUJIAN SISTEM PENGIRIMAN PAKET VERSI 2.0\n";
    cout << "================================================\n";
    cout << "Anggota: Aning Dwi Setyowati & Fabian Jethro\n\n";

    // UJI 1: Layanan Reguler
    {
        PaketReguler paket(
            "REG001", "Aning", "A",
            100000, 2, 30, 20, 10, true
        );

        assert(paket.getLayanan() == "Reguler");
        cout << "[LULUS] Layanan Reguler berhasil dibuat dan dikenali\n";
    }

    // UJI 2: Layanan Prioritas
    {
        PaketPrioritas paket(
            "PRI001", "Fabian Jethro", "A",
            100000, 2, 30, 20, 10, true
        );

        assert(paket.getLayanan() == "Prioritas");
        cout << "[LULUS] Layanan Prioritas berhasil dibuat dan dikenali\n";
    }

    // UJI 3: Berat volumetrik
    {
        PaketReguler paket(
            "REG002", "Budi", "A",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.beratVolumetrik(), 1.0));
        cout << "[LULUS] Perhitungan berat volumetrik sebesar 1 kg\n";
    }

    // UJI 4: Berat tagihan berdasarkan berat aktual
    {
        PaketReguler paket(
            "REG003", "Sari", "A",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.beratTagihan(), 2.0));
        cout << "[LULUS] Berat tagihan menggunakan berat aktual terbesar\n";
    }

    // UJI 5: Berat tagihan berdasarkan volumetrik
    {
        PaketReguler paket(
            "REG004", "Dina", "A",
            100000, 1, 60, 40, 30, false
        );

        assert(hampirSama(paket.beratVolumetrik(), 12.0));
        assert(hampirSama(paket.beratTagihan(), 12.0));

        cout << "[LULUS] Berat volumetrik lebih besar dari berat aktual\n";
    }

    // UJI 6: Pembulatan berat ke atas
    {
        PaketReguler paket(
            "REG005", "Tari", "A",
            100000, 2.3, 30, 20, 10, false
        );

        assert(hampirSama(paket.beratTagihan(), 3.0));
        cout << "[LULUS] Berat 2,3 kg dibulatkan menjadi 3 kg\n";
    }

    // UJI 7: Tarif Zona A
    {
        PaketReguler paket(
            "REG006", "Budi", "A",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.tarifZona(), 8000));
        assert(hampirSama(paket.biayaDasar(), 16000));

        cout << "[LULUS] Tarif Zona A sebesar Rp8.000 per kg\n";
    }

    // UJI 8: Tarif Zona B
    {
        PaketReguler paket(
            "REG007", "Ani", "B",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.tarifZona(), 12000));
        assert(hampirSama(paket.biayaDasar(), 24000));

        cout << "[LULUS] Tarif Zona B sebesar Rp12.000 per kg\n";
    }

    // UJI 9: Tarif Zona C
    {
        PaketReguler paket(
            "REG008", "Rina", "C",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.tarifZona(), 18000));
        assert(hampirSama(paket.biayaDasar(), 36000));

        cout << "[LULUS] Tarif Zona C sebesar Rp18.000 per kg\n";
    }

    // UJI 10: Tambahan biaya Prioritas
    {
        PaketPrioritas paket(
            "PRI002", "Fabian Jethro", "A",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.biayaPrioritas(), 6400));
        cout << "[LULUS] Tambahan layanan Prioritas sebesar 40%\n";
    }

    // UJI 11: Reguler tanpa biaya tambahan
    {
        PaketReguler paket(
            "REG009", "Eka", "A",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.biayaPrioritas(), 0));
        cout << "[LULUS] Layanan Reguler tidak dikenakan biaya Prioritas\n";
    }

    // UJI 12: Perhitungan asuransi
    {
        PaketReguler paket(
            "REG010", "Lia", "A",
            100000, 2, 30, 20, 10, true
        );

        assert(hampirSama(paket.biayaAsuransi(), 5000));
        cout << "[LULUS] Asuransi menggunakan biaya minimum Rp5.000\n";
    }

    // UJI 13: Tanpa asuransi
    {
        PaketReguler paket(
            "REG011", "Mira", "A",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.biayaAsuransi(), 0));
        cout << "[LULUS] Paket tanpa asuransi memiliki biaya Rp0\n";
    }

    // UJI 14: Total biaya Reguler
    {
        PaketReguler paket(
            "REG012", "Aning", "A",
            100000, 2, 30, 20, 10, true
        );

        assert(hampirSama(paket.totalBiaya(), 21000));
        cout << "[LULUS] Total biaya Reguler sebesar Rp21.000\n";
    }

    // UJI 15: Total biaya Prioritas
    {
        PaketPrioritas paket(
            "PRI003", "Fabian Jethro", "A",
            100000, 2, 30, 20, 10, true
        );

        assert(hampirSama(paket.totalBiaya(), 27400));
        cout << "[LULUS] Total biaya Prioritas sebesar Rp27.400\n";
    }

    // UJI 16: Asuransi 1% lebih besar dari minimum
    {
        PaketReguler paket(
            "REG013", "Nadia", "B",
            1000000, 2, 30, 20, 10, true
        );

        assert(hampirSama(paket.biayaAsuransi(), 10000));
        cout << "[LULUS] Asuransi sebesar 1% dari nilai barang\n";
    }

    // UJI 17: Polymorphism
    {
        PaketReguler reguler(
            "REG014", "Budi", "A",
            100000, 2, 30, 20, 10, false
        );

        PaketPrioritas prioritas(
            "PRI004", "Fabian Jethro", "A",
            100000, 2, 30, 20, 10, false
        );

        Paket* daftar[] = { &reguler, &prioritas };

        assert(daftar[0]->getLayanan() == "Reguler");
        assert(daftar[1]->getLayanan() == "Prioritas");

        assert(hampirSama(daftar[0]->totalBiaya(), 16000));
        assert(hampirSama(daftar[1]->totalBiaya(), 22400));

        cout << "[LULUS] Polymorphism melalui pointer class Paket\n";
    }

    // UJI 18: Status awal
    {
        PaketReguler paket(
            "REG015", "Sari", "A",
            100000, 2, 30, 20, 10, false
        );

        assert(paket.getStatus() == "Diproses");
        cout << "[LULUS] Status awal paket adalah Diproses\n";
    }

    // UJI 19: Mengubah status
    {
        PaketReguler paket(
            "REG016", "Dina", "B",
            100000, 2, 30, 20, 10, false
        );

        paket.setStatus("Selesai");

        assert(paket.getStatus() == "Selesai");
        cout << "[LULUS] Perubahan status paket berhasil\n";
    }

    // UJI 20: Mengubah data
    {
        PaketReguler paket(
            "REG017", "Budi", "A",
            100000, 2, 30, 20, 10, false
        );

        paket.ubahData(
            "Fabian Jethro", "B",
            200000, 3, 40, 30, 20, true
        );

        assert(paket.getZona() == "B");
        assert(hampirSama(paket.getBeratAktual(), 3));
        assert(hampirSama(paket.biayaAsuransi(), 5000));

        cout << "[LULUS] Perubahan data paket berhasil disimpan\n";
    }

    // UJI 21: Nomor paket kosong
    harusMenolak([] {
        PaketReguler paket(
            "", "Aning", "A",
            100000, 2, 30, 20, 10, false
        );
    }, "Nomor paket kosong ditolak");

    // UJI 22: Nama penerima kosong
    harusMenolak([] {
        PaketReguler paket(
            "REG018", "", "A",
            100000, 2, 30, 20, 10, false
        );
    }, "Nama penerima kosong ditolak");

    // UJI 23: Zona tidak valid
    harusMenolak([] {
        PaketReguler paket(
            "REG019", "Aning", "D",
            100000, 2, 30, 20, 10, false
        );
    }, "Zona pengiriman tidak valid ditolak");

    // UJI 24: Berat nol
    harusMenolak([] {
        PaketReguler paket(
            "REG020", "Aning", "A",
            100000, 0, 30, 20, 10, false
        );
    }, "Berat nol ditolak");

    // UJI 25: Berat negatif
    harusMenolak([] {
        PaketReguler paket(
            "REG021", "Aning", "A",
            100000, -2, 30, 20, 10, false
        );
    }, "Berat negatif ditolak");

    // UJI 26: Nilai barang negatif
    harusMenolak([] {
        PaketReguler paket(
            "REG022", "Aning", "A",
            -100000, 2, 30, 20, 10, false
        );
    }, "Nilai barang negatif ditolak");

    // UJI 27: Dimensi nol
    harusMenolak([] {
        PaketReguler paket(
            "REG023", "Aning", "A",
            100000, 2, 0, 20, 10, false
        );
    }, "Dimensi paket nol ditolak");

    // UJI 28: Berat tak hingga
    harusMenolak([] {
        PaketReguler paket(
            "REG024", "Aning", "A",
            100000,
            numeric_limits<double>::infinity(),
            30, 20, 10, false
        );
    }, "Berat tak hingga ditolak");

    // UJI 29: Berat NaN
    harusMenolak([] {
        PaketReguler paket(
            "REG025", "Aning", "A",
            100000,
            numeric_limits<double>::quiet_NaN(),
            30, 20, 10, false
        );
    }, "Berat NaN ditolak");

    // UJI 30: Status kosong
    {
        PaketReguler paket(
            "REG026", "Aning", "A",
            100000, 2, 30, 20, 10, false
        );

        harusMenolak([&paket] {
            paket.setStatus("");
        }, "Status kosong ditolak");

        assert(paket.getStatus() == "Diproses");
        cout << "[LULUS] Status tetap konsisten setelah input gagal\n";
    }

    // UJI 31: Perubahan data tidak valid
    {
        PaketReguler paket(
            "REG027", "Aning", "A",
            100000, 2, 30, 20, 10, false
        );

        harusMenolak([&paket] {
            paket.ubahData(
                "Fabian Jethro", "D",
                200000, 3, 40, 30, 20, true
            );
        }, "Perubahan data dengan zona tidak valid ditolak");

        assert(paket.getZona() == "A");
        assert(hampirSama(paket.getBeratAktual(), 2));

        cout << "[LULUS] Data lama tetap konsisten setelah perubahan gagal\n";
    }

    // HASIL AKHIR
    cout << "\n================================================\n";
    cout << "             PENGUJIAN SELESAI\n";
    cout << "================================================\n";
    cout << "Total skenario pengujian : 31\n";
    cout << "Kesimpulan               : Semua assert berhasil dilewati.\n";
    cout << "================================================\n";

    return 0;
}
