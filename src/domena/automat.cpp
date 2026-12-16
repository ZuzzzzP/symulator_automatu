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

int Automat::saldo() const {return saldo_gr_;}

bool Automat::wplac_monete(int nominal_gr) {
    for(auto& moneta: monety_gr_){
        if(nominal_gr == moneta){
            saldo_gr_ += nominal_gr;
            return 1;
        } 
    }
    return 0;
}

Automat::StatusZakupu Automat::kup() {
    if (!id_)
        return StatusZakupu::brak_wyboru;

    for (auto& produkt : produkty_) {
        if (produkt.id != *id_)
            continue;

        if (produkt.zapas <= 0)
            return StatusZakupu::brak_towaru;

        if (saldo_gr_ < produkt.cena_gr)
            return StatusZakupu::brak_srodkow;

        saldo_gr_ -= produkt.cena_gr;
        --produkt.zapas;
        id_.reset();
        return StatusZakupu::sukces;
    }
    return StatusZakupu::brak_wyboru;
}

int Automat::zakoncz_transakcje() {
    const int zwrot_gr = saldo_gr_;
    saldo_gr_ = 0;
    id_.reset();
    return zwrot_gr;
}
