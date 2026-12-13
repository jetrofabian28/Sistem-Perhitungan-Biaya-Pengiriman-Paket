
#include "PaketPrioritas.h"

std::string PaketPrioritas::getLayanan() const {
    return "Prioritas";
}

double PaketPrioritas::biayaPrioritas() const {
    return biayaDasar() * 0.40;
}
