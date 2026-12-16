# Symulator automatu sprzedającego

Symulator automatu z napojami w C++20. Wplacasz monety, kupujesz kolejne napoje i odbierasz niewydane saldo przy zakonczeniu. Pierwsza wersja bedzie dzialac w terminalu, a kolejna dostanie interfejs graficzny w SFML 3.

> **Status:** interfejs terminalowy obsluguje wybor, wplate, zakup i zwrot salda. Publikacja wydania jest jeszcze w planie.

## Plan wydań

| Wersja | Zakres |
| --- | --- |
| `v0.1.0` | Wersja terminalowa: staly asortyment, wplaty, kolejne zakupy z jednego salda i zwrot niewydanej kwoty przy zakonczeniu. |
| `v0.2.0` | Te same transakcje w oknie SFML 3, z widokiem asortymentu, salda i wyniku operacji. |
| `v1.0.0` | Asortyment i poczatkowy stan monet z plikow. Automat wydaje reszte w monetach przy zakonczeniu, a bez zakupow zwraca wplacone monety. |

## Jak działa automat

Udany zakup pomniejsza saldo o cene, zmniejsza zapas i czysci wybor produktu. Mozna wybrac kolejny produkt i wykorzystac pozostale saldo. Odmowa zakupu nie zmienia stanu. Przy zakonczeniu automat zwraca niewydane saldo bez cofania zakupow. W wersji koncowej brak monet potrzebnych do zwrotu bedzie blokowal zakonczenie bez zmiany salda ani zapasow.

## Obsluga w terminalu

`1` wybiera produkt po ID, `2` kupuje wybrany produkt, `3` wplaca monete o podanym nominale w groszach. `4` konczy transakcje i zwraca saldo, ale zostawia program otwarty. `0` zwraca niewydane saldo i zamyka program. Przy uruchomieniu terminal ma saldo startowe 20 zl.

## Architektura i testy

Logika transakcji nie zalezy od interfejsu. Terminal i okno SFML korzystają z tych samych reguł, a sam widok nie modyfikuje salda ani zapasów. Ceny i saldo są przechowywane jako całkowita liczba groszy.

Projekt przewiduje hermetyzacje stanu, kompozycje obiektów i jawna obsługę błędów. CMake posłuży do budowania projektu, Catch2 do testowania reguł transakcji, a GitHub Actions do automatycznego budowania i uruchamiania testów.

## Pobieranie i uruchamianie

Gotowe paczki ZIP dla Windows 10/11 x64 beda publikowane w sekcji [Releases](https://github.com/ZuzzzzP/symulator_automatu/releases). Po wydaniu pierwszej wersji wystarczy pobrać paczkę, rozpakowac ja w całości i uruchomić `automat.exe`. Instrukcja budowania ze źródeł i uruchamiania testów pojawi się wraz z konfiguracją CMake.

## Rejestr uzycia LLM

`src/domena/`: ChatGPT sprawdzil deklaracje produktu, uzupelnil naglowek automatu i konstruktor oraz poprawil wybor produktu. Weryfikacja: kompilacja Clang i testy asortymentu oraz wyboru.

`tests/asortyment_test.cpp`, `CMakeLists.txt`: ChatGPT wygenerowal testy asortymentu i wyboru oraz podpial je do CMake. Weryfikacja: budowanie Clang i uruchomienie CTest, 6 z 6 testow zaliczonych.

`src/domena/`, `tests/wplaty_test.cpp`, `CMakeLists.txt`: ChatGPT doradzal przy implementacji wplat i salda oraz dodal testy tych regul do CMake. Weryfikacja: budowanie Clang, 10 z 10 testow CTest zaliczonych.

`src/domena/`, `tests/transakcja_test.cpp`, `CMakeLists.txt` i dokumentacja: ChatGPT zmienil zakup na korzystanie ze wspolnego salda, dodal zwrot przy zakonczeniu oraz testy i opis zasad. Weryfikacja: budowanie Clang, 16 z 16 testow CTest zaliczonych.

`src/aplikacja/terminal.cpp` i `src/aplikacja/main.cpp`: ChatGPT dodal menu wyboru produktu, obsluge blednych danych i saldo startowe 20 zl. Weryfikacja: proby w terminalu, budowanie Clang i 16 z 16 testow CTest.

## O projekcie

Projekt zespołowy na zajęcia z zaawansowanego programowania obiektowego.

Ten plik README powstał z pomoca AI.
