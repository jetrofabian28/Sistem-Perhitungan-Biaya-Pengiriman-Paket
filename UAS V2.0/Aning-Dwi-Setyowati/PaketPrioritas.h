
#pragma once

#include "Paket.h"

class PaketPrioritas : public Paket {
public:
    using Paket::Paket;

    std::string getLayanan() const override;

    double biayaPrioritas() const override;
};
