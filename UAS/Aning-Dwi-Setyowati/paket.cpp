
#include "Paket.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

Paket::Paket(
    std::string n,
    std::string p,
    std::string z,
    double nilai,
    double berat,
    double pj,
    double lb,
    double tg,
    bool a
)
    : nomor(std::move(n)),
      penerima(std::move(p)),
      zona(std::move(z)),
      nilaiBarang(nilai),
      beratAktual(berat),
      panjang(pj),
      lebar(lb),
      tinggi(tg),
      asuransi(a) {

    if (nomor.empty() || penerima.empty())
        throw std::invalid_argument(
            "Nomor dan penerima wajib diisi."
        );

    if (
        !std::isfinite(nilai) ||
        !std::isfinite(berat) ||
        !std::isfinite(pj) ||
        !std::isfinite(lb) ||
        !std::isfinite(tg) ||
        nilai < 0 ||
        berat <= 0 ||
        pj <= 0 ||
        lb <= 0 ||
        tg <= 0
    ) {
        throw std::invalid_argument(
            "Nilai barang harus >= 0; berat dan dimensi harus > 0."
        );
    }

    if (zona != "A" && zona != "B" && zona != "C")
        throw std::invalid_argument(
            "Zona harus A, B, atau C."
        );
}

const std::string& Paket::getNomor() const {
    return nomor;
}

const std::string& Paket::getStatus() const {
    return status;
}

const std::string& Paket::getZona() const {
    return zona;
}

double Paket::getBeratAktual() const {
    return beratAktual;
}

void Paket::setStatus(const std::string& s) {
    if (s.empty())
        throw std::invalid_argument(
            "Status tidak boleh kosong."
        );

    status = s;
}

double Paket::beratVolumetrik() const {
    return panjang * lebar * tinggi / 6000.0;
}

double Paket::beratTagihan() const {
    return std::ceil(
        std::max(beratAktual, beratVolumetrik())
    );
}

double Paket::tarifZona() const {
    return zona == "A"
        ? 8000.0
        : (zona == "B" ? 12000.0 : 18000.0);
}

double Paket::biayaDasar() const {
    return beratTagihan() * tarifZona();
}

double Paket::biayaPrioritas() const {
    return 0.0;
}

double Paket::biayaAsuransi() const {
    return asuransi
        ? std::max(nilaiBarang * 0.01, 5000.0)
        : 0.0;
}

double Paket::totalBiaya() const {
    return biayaDasar()
        + biayaPrioritas()
        + biayaAsuransi();
}

void Paket::tampilkan() const {
    std::cout
        << std::fixed << std::setprecision(2)
        << "\nNomor paket: " << nomor
        << "\nPenerima: " << penerima
        << "\nZona: " << zona
        << "\nLayanan: " << getLayanan()
        << "\nBerat aktual: " << beratAktual << " kg"
        << "\nBerat volumetrik: " << beratVolumetrik() << " kg"
        << "\nBerat tagihan (dibulatkan ke atas): "
        << beratTagihan() << " kg"
        << "\nBiaya dasar: Rp" << biayaDasar()
        << "\nTambahan layanan: Rp" << biayaPrioritas()
        << "\nAsuransi: Rp" << biayaAsuransi()
        << "\nTotal biaya: Rp" << totalBiaya()
        << "\nStatus: " << status << "\n";
}

void Paket::ubahData(
    const std::string& p,
    const std::string& z,
    double n,
    double b,
    double pj,
    double lb,
    double tg,
    bool a
) {
    if (
        p.empty() ||
        !std::isfinite(n) ||
        !std::isfinite(b) ||
        !std::isfinite(pj) ||
        !std::isfinite(lb) ||
        !std::isfinite(tg) ||
        n < 0 ||
        b <= 0 ||
        pj <= 0 ||
        lb <= 0 ||
        tg <= 0
    ) {
        throw std::invalid_argument(
            "Data perubahan tidak valid."
        );
    }

    if (z != "A" && z != "B" && z != "C")
        throw std::invalid_argument(
            "Zona harus A, B, atau C."
        );

    penerima = p;
    zona = z;
    nilaiBarang = n;
    beratAktual = b;
    panjang = pj;
    lebar = lb;
    tinggi = tg;
    asuransi = a;
}
