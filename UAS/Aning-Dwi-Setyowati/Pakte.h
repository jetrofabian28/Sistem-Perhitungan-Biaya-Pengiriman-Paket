
#pragma once

#include <string>

class Paket {
protected:
    std::string nomor, penerima, zona, status{"Diproses"};

    double nilaiBarang{}, beratAktual{};
    double panjang{}, lebar{}, tinggi{};

    bool asuransi{};

public:
    Paket(
        std::string,
        std::string,
        std::string,
        double,
        double,
        double,
        double,
        double,
        bool
    );

    virtual ~Paket() = default;

    const std::string& getNomor() const;
    const std::string& getStatus() const;
    const std::string& getZona() const;

    double getBeratAktual() const;

    void setStatus(const std::string&);

    virtual std::string getLayanan() const = 0;

    double beratVolumetrik() const;
    double beratTagihan() const;
    double tarifZona() const;

    virtual double biayaDasar() const;
    virtual double biayaPrioritas() const;

    double biayaAsuransi() const;
    double totalBiaya() const;

    void tampilkan() const;

    void ubahData(
        const std::string&,
        const std::string&,
        double,
        double,
        double,
        double,
        double,
        bool
    );
};
