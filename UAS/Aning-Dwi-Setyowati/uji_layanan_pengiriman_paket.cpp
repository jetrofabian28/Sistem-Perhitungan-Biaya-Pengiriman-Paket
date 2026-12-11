
#include "Paket.h"
#include "PaketReguler.h"
#include "PaketPrioritas.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

#ifdef NDEBUG
#error "Jangan definisikan NDEBUG: pengujian ini menggunakan assert."
#endif

template <typename Callable>
void harusMenolak(Callable aksi, const std::string& namaUji) {
    bool ditolak = false;

    try {
        aksi();
    } catch (const std::invalid_argument&) {
        ditolak = true;
    }

    assert(ditolak &&
        "Input tidak valid harus menghasilkan invalid_argument.");

    std::cout << "[LULUS] " << namaUji << '\n';
}

bool hampirSama(double a, double b) {
    return std::fabs(a - b) < 0.001;
}

int main() {

    std::cout << "================================================\n";
    std::cout << "   PENGUJIAN SISTEM PENGIRIMAN PAKET VERSI 2.0\n";
    std::cout << "================================================\n";
    std::cout << "Anggota: Aning Dwi Setyowati & Fabian Jethro\n\n";

    // UJI 1: Layanan Reguler
    {
        PaketReguler paket(
            "REG001", "Aning", "A",
            100000, 2, 30, 20, 10, true
        );

        assert(paket.getLayanan() == "Reguler");

        std::cout
            << "[LULUS] Layanan Reguler berhasil dibuat dan dikenali\n";
    }

    // UJI 2: Layanan Prioritas
    {
        PaketPrioritas paket(
            "PRI001", "Fabian Jethro", "A",
            100000, 2, 30, 20, 10, true
        );

        assert(paket.getLayanan() == "Prioritas");

        std::cout
            << "[LULUS] Layanan Prioritas berhasil dibuat dan dikenali\n";
    }

    // UJI 3: Berat volumetrik
    {
        PaketReguler paket(
            "REG002", "Budi", "A",
            100000, 2, 30, 20, 10, false
        );

        // 30 x 20 x 10 / 6000 = 1 kg
        assert(hampirSama(paket.beratVolumetrik(), 1.0));

        std::cout
            << "[LULUS] Perhitungan berat volumetrik sebesar 1 kg\n";
    }

    // UJI 4: Berat tagihan berdasarkan berat aktual
    {
        PaketReguler paket(
            "REG003", "Sari", "A",
            100000, 2, 30, 20, 10, false
        );

        // Berat aktual 2 kg lebih besar dari volumetrik 1 kg
        assert(hampirSama(paket.beratTagihan(), 2.0));

        std::cout
            << "[LULUS] Berat tagihan menggunakan berat aktual terbesar\n";
    }

    // UJI 5: Berat tagihan berdasarkan volumetrik
    {
        PaketReguler paket(
            "REG004", "Dina", "A",
            100000, 1, 60, 40, 30, false
        );

        // Volumetrik = 60 x 40 x 30 / 6000 = 12 kg
        assert(hampirSama(paket.beratVolumetrik(), 12.0));
        assert(hampirSama(paket.beratTagihan(), 12.0));

        std::cout
            << "[LULUS] Berat volumetrik lebih besar dari berat aktual\n";
    }

    // UJI 6: Pembulatan berat tagihan ke atas
    {
        PaketReguler paket(
            "REG005", "Tari", "A",
            100000, 2.3, 30, 20, 10, false
        );

        assert(hampirSama(paket.beratTagihan(), 3.0));

        std::cout
            << "[LULUS] Berat 2,3 kg dibulatkan menjadi 3 kg\n";
    }

    // UJI 7: Tarif Zona A
    {
        PaketReguler paket(
            "REG006", "Budi", "A",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.tarifZona(), 8000));
        assert(hampirSama(paket.biayaDasar(), 16000));

        std::cout
            << "[LULUS] Tarif Zona A sebesar Rp8.000 per kg\n";
    }

    // UJI 8: Tarif Zona B
    {
        PaketReguler paket(
            "REG007", "Ani", "B",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.tarifZona(), 12000));
        assert(hampirSama(paket.biayaDasar(), 24000));

        std::cout
            << "[LULUS] Tarif Zona B sebesar Rp12.000 per kg\n";
    }

    // UJI 9: Tarif Zona C
    {
        PaketReguler paket(
            "REG008", "Rina", "C",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.tarifZona(), 18000));
        assert(hampirSama(paket.biayaDasar(), 36000));

        std::cout
            << "[LULUS] Tarif Zona C sebesar Rp18.000 per kg\n";
    }

    // UJI 10: Tambahan biaya Prioritas
    {
        PaketPrioritas paket(
            "PRI002", "Fabian Jethro", "A",
            100000, 2, 30, 20, 10, false
        );

        // 40% x Rp16.000 = Rp6.400
        assert(hampirSama(paket.biayaPrioritas(), 6400));

        std::cout
            << "[LULUS] Tambahan layanan Prioritas sebesar 40%\n";
    }

    // UJI 11: Layanan Reguler tidak memiliki biaya tambahan
    {
        PaketReguler paket(
            "REG009", "Eka", "A",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.biayaPrioritas(), 0));

        std::cout
            << "[LULUS] Layanan Reguler tidak dikenakan biaya Prioritas\n";
    }

    // UJI 12: Perhitungan asuransi
    {
        PaketReguler paket(
            "REG010", "Lia", "A",
            100000, 2, 30, 20, 10, true
        );

        // 1% x Rp100.000 = Rp1.000
        // Minimum asuransi = Rp5.000
        assert(hampirSama(paket.biayaAsuransi(), 5000));

        std::cout
            << "[LULUS] Asuransi menggunakan biaya minimum Rp5.000\n";
    }

    // UJI 13: Asuransi tanpa pilihan asuransi
    {
        PaketReguler paket(
            "REG011", "Mira", "A",
            100000, 2, 30, 20, 10, false
        );

        assert(hampirSama(paket.biayaAsuransi(), 0));

        std::cout
            << "[LULUS] Paket tanpa asuransi memiliki biaya Rp0\n";
    }

    // UJI 14: Total biaya Reguler
    {
        PaketReguler paket(
            "REG012", "Aning", "A",
            100000, 2, 30, 20, 10, true
        );

        // Biaya dasar = Rp16.000
        // Prioritas = Rp0
        // Asuransi = Rp5.000
        // Total = Rp21.000

        assert(hampirSama(paket.totalBiaya(), 21000));

        std::cout
            << "[LULUS] Total biaya Reguler sebesar Rp21.000\n";
    }

    // UJI 15: Total biaya Prioritas
    {
        PaketPrioritas paket(
            "PRI003", "Fabian Jethro", "A",
            100000, 2, 30, 20, 10, true
        );

        // Biaya dasar = Rp16.000
        // Prioritas = Rp6.400
        // Asuransi = Rp5.000
        // Total = Rp27.400

        assert(hampirSama(paket.totalBiaya(), 27400));

        std::cout
            << "[LULUS] Total biaya Prioritas sebesar Rp27.400\n";
    }

    // UJI 16: Asuransi 1% lebih besar dari minimum
    {
        PaketReguler paket(
            "REG013", "Nadia", "B",
            1000000, 2, 30, 20, 10, true
        );

        assert(hampirSama(paket.biayaAsuransi(), 10000));

        std::cout
            << "[LULUS] Asuransi sebesar 1% dari nilai barang\n";
    }

    // UJI 17: Polymorphism menggunakan pointer parent
    {
        PaketReguler reguler(
            "REG014", "Budi", "A",
            100000, 2, 30, 20, 10, false
        );

        PaketPrioritas prioritas(
            "PRI004", "Fabian Jethro", "A",
            100000, 2, 30, 20, 10, false
        );

        Paket* daftar[] = {&reguler, &prioritas};

        assert(daftar[0]->getLayanan() == "Reguler");
        assert(daftar[1]->getLayanan() == "Prioritas");

        assert(hampirSama(daftar[0]->totalBiaya(), 16000));
        assert(hampirSama(daftar[1]->totalBiaya(), 22400));

        std::cout
            << "[LULUS] Polymorphism melalui pointer class Paket\n";
    }

    // UJI 18: Status awal paket
    {
        PaketReguler paket(
            "REG015", "Sari", "A",
            100000, 2, 30, 20, 10, false
        );

        assert(paket.getStatus() == "Diproses");

        std::cout
            << "[LULUS] Status awal paket adalah Diproses\n";
    }

    // UJI 19: Mengubah status paket
    {
        PaketReguler paket(
            "REG016", "Dina", "B",
            100000, 2, 30, 20, 10, false
        );

        paket.setStatus("Selesai");

        assert(paket.getStatus() == "Selesai");

        std::cout
            << "[LULUS] Perubahan status paket berhasil\n";
    }

    // UJI 20: Mengubah data paket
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

        std::cout
            << "[LULUS] Perubahan data paket berhasil disimpan\n";
    }

    // UJI 21: Nomor paket kosong ditolak
    harusMenolak([] {
        PaketReguler paket(
            "", "Aning", "A",
            100000, 2, 30, 20, 10, false
        );
    }, "Nomor paket kosong ditolak");

    // UJI 22: Nama penerima kosong ditolak
    harusMenolak([] {
        PaketReguler paket(
            "REG018", "", "A",
            100000, 2, 30, 20, 10, false
        );
    }, "Nama penerima kosong ditolak");

    // UJI 23: Zona tidak valid ditolak
    harusMenolak([] {
        PaketReguler paket(
            "REG019", "Aning", "D",
            100000, 2, 30, 20, 10, false
        );
    }, "Zona pengiriman tidak valid ditolak");

    // UJI 24: Berat nol ditolak
    harusMenolak([] {
        PaketReguler paket(
            "REG020", "Aning", "A",
            100000, 0, 30, 20, 10, false
        );
    }, "Berat nol ditolak");

    // UJI 25: Berat negatif ditolak
    harusMenolak([] {
        PaketReguler paket(
            "REG021", "Aning", "A",
            100000, -2, 30, 20, 10, false
        );
    }, "Berat negatif ditolak");

    // UJI 26: Nilai barang negatif ditolak
    harusMenolak([] {
        PaketReguler paket(
            "REG022", "Aning", "A",
            -100000, 2, 30, 20, 10, false
        );
    }, "Nilai barang negatif ditolak");

    // UJI 27: Dimensi nol ditolak
    harusMenolak([] {
        PaketReguler paket(
            "REG023", "Aning", "A",
            100000, 2, 0, 20, 10, false
        );
    }, "Dimensi paket nol ditolak");

    // UJI 28: Berat tidak hingga ditolak
    harusMenolak([] {
        PaketReguler paket(
            "REG024", "Aning", "A",
            100000,
            std::numeric_limits<double>::infinity(),
            30, 20, 10, false
        );
    }, "Berat tak hingga ditolak");

    // UJI 29: Berat NaN ditolak
    harusMenolak([] {
        PaketReguler paket(
            "REG025", "Aning", "A",
            100000,
            std::numeric_limits<double>::quiet_NaN(),
            30, 20, 10, false
        );
    }, "Berat NaN ditolak");

    // UJI 30: Status kosong ditolak
    {
        PaketReguler paket(
            "REG026", "Aning", "A",
            100000, 2, 30, 20, 10, false
        );

        harusMenolak([&paket] {
            paket.setStatus("");
        }, "Status kosong ditolak");

        assert(paket.getStatus() == "Diproses");

        std::cout
            << "[LULUS] Status tetap konsisten setelah input gagal\n";
    }

    // UJI 31: Perubahan data tidak valid ditolak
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

        std::cout
            << "[LULUS] Data lama tetap konsisten setelah perubahan gagal\n";
    }

    // HASIL AKHIR
    std::cout << "\n================================================\n";
    std::cout << "             PENGUJIAN SELESAI\n";
    std::cout << "================================================\n";
    std::cout << "Total skenario pengujian : 31\n";
    std::cout << "Kesimpulan               : Semua assert berhasil dilewati.\n";
    std::cout << "================================================\n";

    return 0;
}
