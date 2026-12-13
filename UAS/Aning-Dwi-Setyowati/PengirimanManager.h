
#pragma once

#include "Paket.h"

#include <cstddef>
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
