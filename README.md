# Symulator automatu sprzedającego

Symulator automatu z napojami w C++20. Wybierasz produkt, wrzucasz monety i kupujesz napój albo anulujesz transakcje. Pierwsza wersja bedzie działać w terminalu, a kolejna dostanie interfejs graficzny w SFML 3.

> **Status:** projekt jest na etapie dokumentacji. Nie ma jeszcze wersji do uruchomienia. Poniżej opisano planowane funkcje.

## Plan wydań

| Wersja | Zakres |
| --- | --- |
| `v0.1.0` | Wersja terminalowa: stały asortyment, wybór produktu, wpłata, zakup i anulowanie. Reszta i zwrot podawane jako kwoty. |
| `v0.2.0` | Te same transakcje w oknie SFML 3, z widokiem asortymentu, salda i wyniku operacji. |
| `v1.0.0` | Asortyment i poczatkowy stan monet wczytywane z plików. Automat wydaje reszte z dostępnych monet i przy anulowaniu zwraca wrzucone monety. |

## Jak działa automat

Uzytkownik wybiera produkt i wpłaca monety. Może kupić produkt albo anulować transakcje. W wersji końcowej, jeśli w automacie zabraknie towaru lub monet do wydania reszty, zakup nie dojdzie do skutku. Saldo i zapasy pozostana bez zmian.

## Architektura i testy

Logika transakcji nie zalezy od interfejsu. Terminal i okno SFML korzystają z tych samych reguł, a sam widok nie modyfikuje salda ani zapasów. Ceny i saldo są przechowywane jako całkowita liczba groszy.

Projekt przewiduje hermetyzacje stanu, kompozycje obiektów i jawna obsługę błędów. CMake posłuży do budowania projektu, Catch2 do testowania reguł transakcji, a GitHub Actions do automatycznego budowania i uruchamiania testów.

## Pobieranie i uruchamianie

Gotowe paczki ZIP dla Windows 10/11 x64 beda publikowane w sekcji [Releases](https://github.com/ZuzzzzP/symulator_automatu/releases). Po wydaniu pierwszej wersji wystarczy pobrać paczkę, rozpakowac ja w całości i uruchomić `automat.exe`. Instrukcja budowania ze źródeł i uruchamiania testów pojawi się wraz z konfiguracją CMake.

## Rejestr uzycia LLM

`src/domena/`: ChatGPT sprawdzil deklaracje produktu, uzupelnil naglowek automatu i konstruktor oraz poprawil wybor produktu. Weryfikacja: kompilacja Clang i testy asortymentu oraz wyboru.

`tests/asortyment_test.cpp`, `CMakeLists.txt`: ChatGPT wygenerowal testy asortymentu i wyboru oraz podpial je do CMake. Weryfikacja: budowanie Clang i uruchomienie CTest, 6 z 6 testow zaliczonych.

`src/domena/`, `tests/wplaty_test.cpp`, `CMakeLists.txt`: ChatGPT doradzal przy implementacji wplat i salda oraz dodal testy tych regul do CMake. Weryfikacja: budowanie Clang, 10 z 10 testow CTest zaliczonych.

## O projekcie

Projekt zespołowy na zajęcia z zaawansowanego programowania obiektowego.

Ten plik README powstał z pomoca AI.
