#pragma once
#include "produkt.hpp"
#include <array>
#include <optional>

class Automat {
public:
    Automat();
    const std::array<Produkt, 3>& asortyment() const;
    std::optional<int> wybrane_id() const;
    bool wybierz_produkt(int id);

private:
    std::array<Produkt, 3> produkty_;
    std::optional<int> id_;
};
