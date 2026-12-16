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
    int saldo() const;
    bool wplac_monete(int nominal_gr);   

    enum class StatusZakupu {
        sukces,
        brak_wyboru,
        brak_towaru,
        brak_srodkow
    };

    StatusZakupu kup();
    int zakoncz_transakcje();

private:
    std::array<Produkt, 3> produkty_;
    std::optional<int> id_;
    int saldo_gr_ = 0;
    int monety_gr_[6] = {10, 20, 50, 100, 200, 500};
};
