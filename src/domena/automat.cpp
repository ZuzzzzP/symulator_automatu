#include "automat.hpp"

Automat::Automat(): produkty_{
          Produkt{1, "Woda", 300, 5},
          Produkt{2, "Sok", 450, 4},
          Produkt{3, "Cola", 500, 3}
      } {}

const std::array<Produkt, 3>& Automat::asortyment() const { return produkty_; }

std::optional<int> Automat::wybrane_id() const {return id_;}

bool Automat::wybierz_produkt(int id) {
    for (const auto& produkt : produkty_) {
        if (produkt.id == id) {
            id_ = id;
            return true;
        }
    }
    return false;
}
