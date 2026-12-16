#include "terminal.hpp"

#include <istream>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>

namespace {

std::optional<int> odczytaj_liczbe(const std::string& wiersz)
{
    std::istringstream dane(wiersz);
    int liczba;
    if (!(dane >> liczba))
        return std::nullopt;

    dane >> std::ws;
    if (!dane.eof())
        return std::nullopt;

    return liczba;
}

void wyswietl_asortyment(const Automat& automat, std::ostream& wyjscie)
{
    wyjscie << "Asortyment:\n";
    for (const auto& produkt : automat.asortyment()) {
        wyjscie << produkt.id << ". " << produkt.nazwa
                << " | Cena: " << produkt.cena_gr << " gr"
                << " | Zapas: " << produkt.zapas << " szt.\n";
    }
    wyjscie << "Saldo: " << automat.saldo() << " gr\n";
    if (const auto id = automat.wybrane_id())
        wyjscie << "Wybrany produkt: ID " << *id << '\n';
}

}

void uruchom_terminal(Automat& automat, std::istream& wejscie, std::ostream& wyjscie)
{
    std::string wiersz;
    while (true) {
        wyswietl_asortyment(automat, wyjscie);
        wyjscie << "1. Wybierz produkt\n2. Kup\n3. Wplac monete\n"
                << "4. Zakoncz transakcje\n0. Wyjdz\n> ";
        if (!std::getline(wejscie, wiersz))
            break;

        const auto opcja = odczytaj_liczbe(wiersz);
        if (opcja == 0)
            break;

        if (opcja == 4) {
            wyjscie << "Zwrot: " << automat.zakoncz_transakcje() << " gr\n\n";
            continue;
        }

        if (opcja == 3) {
            wyjscie << "Podaj nominal monety w groszach: ";
            if (!std::getline(wejscie, wiersz))
                break;

            const auto nominal = odczytaj_liczbe(wiersz);
            if (nominal && automat.wplac_monete(*nominal))
                wyjscie << "Przyjeto monete: " << *nominal << " gr\n\n";
            else
                wyjscie << "Nieprawidlowy nominal.\n\n";
            continue;
        }

        if (opcja == 2) {
            switch (automat.kup()) {
                case Automat::StatusZakupu::sukces:
                    wyjscie << "Zakup udany.\n\n";
                    break;
                case Automat::StatusZakupu::brak_wyboru:
                    wyjscie << "Najpierw wybierz produkt.\n\n";
                    break;
                case Automat::StatusZakupu::brak_towaru:
                    wyjscie << "Brak towaru.\n\n";
                    break;
                case Automat::StatusZakupu::brak_srodkow:
                    wyjscie << "Za malo srodkow.\n\n";
                    break;
            }
            continue;
        }

        if (opcja != 1) {
            wyjscie << "Nieprawidlowa opcja.\n\n";
            continue;
        }

        wyjscie << "Podaj ID produktu: ";
        if (!std::getline(wejscie, wiersz))
            break;

        const auto id = odczytaj_liczbe(wiersz);
        if (!id)
            wyjscie << "Nieprawidlowe ID.\n\n";
        else if (!automat.wybierz_produkt(*id))
            wyjscie << "Nie ma produktu o tym ID.\n\n";
        else
            wyjscie << "Wybrano produkt o ID " << *id << ".\n\n";
    }

    const int zwrot_gr = automat.zakoncz_transakcje();
    if (zwrot_gr > 0)
        wyjscie << "Zwrot: " << zwrot_gr << " gr\n";
}
