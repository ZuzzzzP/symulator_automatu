# Symulator automatu sprzedającego

Desktopowy symulator automatu z napojami napisany w C++20 z interfejsem graficznym w SFML 3.
Uzytkownik wplaca monety i kupuje kolejne produkty do wysokosci salda. Automat zwraca niewydane saldo po zakonczeniu transakcji.
Automat obsługuje stany awaryjne: brak towaru i brak monet do wydania reszty. Asortyment wczytuje z pliku.

> Projekt jest w trakcie tworzenia. Postęp prac opisuje sekcja [Wersje](#wersje).

## Funkcje

- Wybór produktu i zmiana wyboru przed zakupem
- Wpłata monetami: 10 gr, 20 gr, 50 gr, 1 zł, 2 zł, 5 zł
- Kolejne zakupy z jednego salda
- Zwrot niewydanego salda przy zakonczeniu z dostepnych monet. Bez zakupow automat zwraca wplacone monety.
- Komunikaty o odmowach: za mało pieniędzy, brak towaru, brak reszty, nieprawidłowa moneta
- Asortyment i początkowe monety wczytywane z plików w katalogu `config/`
- Maszyna stanów: Gotowy, Wybrano, Nieczynny (oraz niespodzianki w wersji końcowej)

## Platforma

- System: Windows 10/11 x64
- Paczki z gotowym programem: [GitHub Releases](https://github.com/<uzytkownik>/<repozytorium>/releases)

## Uruchomienie gotowego programu

1. Pobierz `automat-vX.Y.Z-windows-x64.zip` z [Releases](https://github.com/<uzytkownik>/<repozytorium>/releases).
2. Rozpakuj archiwum.
3. Uruchom `automat.exe`. Katalogi `assets/` i `config/` muszą leżeć obok programu.

## Obsługa

1. Kliknij produkt, który chcesz kupić.
2. Wrzuć monety przyciskami nominałów. Saldo widać na ekranie.
3. Kliknij **Kup**. Odbierz produkt. Pozostale saldo mozesz wydac na kolejne zakupy.
4. Kliknij **Zakoncz**, aby odebrac niewydane saldo.

## Budowanie ze źródeł

Wymagania:

- CMake 3.24 lub nowszy
- Kompilator z obsługą C++20: Visual Studio 2022, GCC 11+ albo Clang 14+
- Git

Biblioteki SFML i Catch2 CMake pobiera automatycznie przy pierwszej konfiguracji.

```
git clone https://github.com/<uzytkownik>/<repozytorium>.git
cd <repozytorium>
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Uruchamiaj program z katalogu głównego repozytorium, bo tam leżą `assets/` i `config/`:

- Windows (Visual Studio): `build\Release\automat.exe`
- Linux / macOS (nieoficjalnie): `./build/automat`

## Testy

Testy jednostkowe są napisane w Catch2. Wszystkie uruchamia jedno polecenie (po zbudowaniu projektu):

```
ctest --test-dir build -C Release --output-on-failure
```

Testy uruchamiają się też automatycznie w GitHub Actions przy każdym pushu do gałęzi `main`.

## Konfiguracja asortymentu

Plik `config/produkty.txt`, jedna linia na produkt, pola oddzielone średnikiem:

```
# id;nazwa;cena_gr;ilosc
A1;Woda;300;5
A2;Cola;450;3
B1;Baton;380;0
```

Plik `config/monety.txt` opisuje monety w automacie na start:

```
# nominal_gr;ilosc
10;10
20;10
50;5
100;5
200;2
500;0
```

Ceny podajemy w groszach. Błędny plik kończy się czytelnym komunikatem z numerem linii.

## Struktura projektu

```
src/logika/      logika automatu bez SFML: automat, stany, monety
src/interfejs/   widok, przyciski, akcje użytkownika (SFML)
src/aplikacja/   pętla programu łącząca interfejs z logiką
tests/           testy jednostkowe Catch2
config/          pliki z asortymentem i monetami
assets/          fonty, grafiki, dźwięki
docs/            dokumentacja
```

## Dokumentacja
- [Architektura i diagram klas](docs/architektura.md)
- [Mapa koncepcji obiektowych](docs/koncepcje.md)

## Pomoc
Pomoc w przekształceniu tekstu do formatu Markdown - claude.ai
