#include "automat.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Automat udostepnia staly asortyment")
{
    const Automat automat;
    const auto& produkty = automat.asortyment();

    REQUIRE(produkty.size() == 3);
    CHECK(produkty[0].id == 1);
    CHECK(produkty[0].nazwa == "Woda");
    CHECK(produkty[0].cena_gr == 300);
    CHECK(produkty[0].zapas == 5);
    CHECK(produkty[1].id == 2);
    CHECK(produkty[1].nazwa == "Sok");
    CHECK(produkty[1].cena_gr == 450);
    CHECK(produkty[1].zapas == 4);
    CHECK(produkty[2].id == 3);
    CHECK(produkty[2].nazwa == "Cola");
    CHECK(produkty[2].cena_gr == 500);
    CHECK(produkty[2].zapas == 3);
}

TEST_CASE("Automat zaczyna bez wybranego produktu")
{
    const Automat automat;

    CHECK_FALSE(automat.wybrane_id().has_value());
}

TEST_CASE("Wybor istniejacego produktu zapisuje jego ID")
{
    Automat automat;

    REQUIRE(automat.wybierz_produkt(2));
    CHECK(automat.wybrane_id() == 2);
    REQUIRE(automat.wybierz_produkt(3));
    CHECK(automat.wybrane_id() == 3);
}

TEST_CASE("Nieznane ID nie tworzy wyboru")
{
    Automat automat;

    CHECK_FALSE(automat.wybierz_produkt(99));
    CHECK_FALSE(automat.wybrane_id().has_value());
}

TEST_CASE("Nieznane ID nie zmienia poprzedniego wyboru")
{
    Automat automat;
    REQUIRE(automat.wybierz_produkt(2));

    CHECK_FALSE(automat.wybierz_produkt(99));
    CHECK(automat.wybrane_id() == 2);
}
