#include "terminal.hpp"

#include <ostream>

void uruchom_terminal(Automat& automat, std::istream&, std::ostream& wyjscie)
{
    wyjscie << "Asortyment:\n";
    for (const auto& produkt : automat.asortyment()) {
        wyjscie << produkt.id << ". " << produkt.nazwa
                << " | Cena: " << produkt.cena_gr << " gr"
                << " | Zapas: " << produkt.zapas << " szt.\n";
    }
}
