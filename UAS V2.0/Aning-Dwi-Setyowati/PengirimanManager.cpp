
#include "PengirimanManager.h"

#include <iomanip>
#include <iostream>
#include <map>
#include <utility>

bool PengirimanManager::tambah(
    std::unique_ptr<Paket> paket
) {
    if (!paket || penuh() || cari(paket->getNomor()))
        return false;

    daftar.push_back(std::move(paket));

    return true;
}

Paket* PengirimanManager::cari(
    const std::string& nomor
) {
    for (auto& paket : daftar) {
        if (paket->getNomor() == nomor)
            return paket.get();
    }

    return nullptr;
}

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

void PengirimanManager::tampilkanSemua() const {
    if (kosong()) {
        std::cout
            << "Belum ada data paket. Array/daftar masih kosong.\n";
        return;
    }

    std::cout
        << "\nJumlah data tersimpan: "
        << daftar.size()
        << " dari "
        << KAPASITAS_MAKSIMAL
        << " slot.\n";

    for (const auto& paket : daftar) {
        paket->tampilkan();
    }
}

void PengirimanManager::tampilkanStatus(
    const std::string& status
) const {
    bool ditemukan = false;

    for (const auto& paket : daftar) {
        if (paket->getStatus() == status) {
            paket->tampilkan();
            ditemukan = true;
        }
    }

    if (!ditemukan) {
        std::cout
            << "Tidak ada paket dengan status "
            << status << ".\n";
    }
}

void PengirimanManager::prosesSemua() const {
    if (kosong()) {
        std::cout
            << "Belum ada data untuk dihitung. "
            << "Tambahkan paket terlebih dahulu.\n";
        return;
    }

    std::cout
        << "\n=== HASIL PROSES / PERHITUNGAN SELURUH PAKET ===\n";

    for (const auto& paket : daftar) {
        paket->tampilkan();
    }

    std::cout
        << "Perhitungan selesai untuk "
        << daftar.size()
        << " paket.\n";
}

void PengirimanManager::rekap() const {
    if (kosong()) {
        std::cout
            << "Belum ada data. Rekapitulasi belum dapat dibuat.\n";
        return;
    }

    std::map<std::string, int> zona, layanan;

    double totalBeratAktual = 0.0;
    double totalBeratTagihan = 0.0;
    double totalAsuransi = 0.0;
    double totalPendapatan = 0.0;
    double biayaTertinggi = -1.0;

    int jumlahVolumetrik = 0;

    std::string nomorBiayaTertinggi = "-";

    for (const auto& paket : daftar) {
        zona[paket->getZona()]++;
        layanan[paket->getLayanan()]++;

        totalBeratAktual += paket->getBeratAktual();
        totalBeratTagihan += paket->beratTagihan();

        totalAsuransi += paket->biayaAsuransi();
        totalPendapatan += paket->totalBiaya();

        if (
            paket->beratVolumetrik() >
            paket->getBeratAktual()
        ) {
            ++jumlahVolumetrik;
        }

        if (paket->totalBiaya() > biayaTertinggi) {
            biayaTertinggi = paket->totalBiaya();

            nomorBiayaTertinggi = paket->getNomor();
        }
    }

    std::cout
        << std::fixed << std::setprecision(2)

        << "\n=== REKAPITULASI PENGIRIMAN ===\n"

        << "Jumlah paket                 : "
        << daftar.size() << "\n"

        << "Kapasitas daftar             : "
        << KAPASITAS_MAKSIMAL << " paket\n"

        << "Zona A                       : "
        << zona["A"] << "\n"

        << "Zona B                       : "
        << zona["B"] << "\n"

        << "Zona C                       : "
        << zona["C"] << "\n"

        << "Layanan Reguler              : "
        << layanan["Reguler"] << "\n"

        << "Layanan Prioritas            : "
        << layanan["Prioritas"] << "\n"

        << "Total berat aktual           : "
        << totalBeratAktual << " kg\n"

        << "Total berat tagihan          : "
        << totalBeratTagihan << " kg\n"

        << "Jumlah paket volumetrik      : "
        << jumlahVolumetrik << "\n"

        << "Total biaya asuransi         : Rp"
        << totalAsuransi << "\n"

        << "Total pendapatan             : Rp"
        << totalPendapatan << "\n"

        << "Paket dengan biaya tertinggi : "
        << nomorBiayaTertinggi
        << " (Rp" << biayaTertinggi << ")\n";
}

std::size_t PengirimanManager::jumlah() const {
    return daftar.size();
}

bool PengirimanManager::kosong() const {
    return daftar.empty();
}

bool PengirimanManager::penuh() const {
    return daftar.size() >= KAPASITAS_MAKSIMAL;
}
