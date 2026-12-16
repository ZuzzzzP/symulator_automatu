#include "automat.hpp"

#include <catch2/catch_test_macros.hpp>

using StatusZakupu = Automat::StatusZakupu;

TEST_CASE("Z jednej wplaty mozna kupic kilka produktow")
{
    Automat automat;
    REQUIRE(automat.wplac_monete(500));
    REQUIRE(automat.wplac_monete(500));

    REQUIRE(automat.wybierz_produkt(1));
    REQUIRE(automat.kup() == StatusZakupu::sukces);
    CHECK(automat.saldo() == 700);
    CHECK(automat.asortyment()[0].zapas == 4);
    CHECK_FALSE(automat.wybrane_id().has_value());

    REQUIRE(automat.wybierz_produkt(2));
    REQUIRE(automat.kup() == StatusZakupu::sukces);
    CHECK(automat.saldo() == 250);
    CHECK(automat.asortyment()[1].zapas == 3);
    CHECK_FALSE(automat.wybrane_id().has_value());

    CHECK(automat.zakoncz_transakcje() == 250);
    CHECK(automat.saldo() == 0);
    CHECK(automat.asortyment()[0].zapas == 4);
    CHECK(automat.asortyment()[1].zapas == 3);
}

TEST_CASE("Zakup za odliczona kwote jest mozliwy")
{
    Automat automat;
    REQUIRE(automat.wplac_monete(500));
    REQUIRE(automat.wybierz_produkt(3));

    CHECK(automat.kup() == StatusZakupu::sukces);
    CHECK(automat.saldo() == 0);
    CHECK(automat.zakoncz_transakcje() == 0);
}

TEST_CASE("Zakup bez wyboru nie zmienia stanu")
{
    Automat automat;
    REQUIRE(automat.wplac_monete(500));

    CHECK(automat.kup() == StatusZakupu::brak_wyboru);
    CHECK(automat.saldo() == 500);
    CHECK_FALSE(automat.wybrane_id().has_value());
    CHECK(automat.asortyment()[0].zapas == 5);
}

TEST_CASE("Zakup bez wystarczajacego salda nie zmienia stanu")
{
    Automat automat;
    REQUIRE(automat.wplac_monete(200));
    REQUIRE(automat.wybierz_produkt(1));

    CHECK(automat.kup() == StatusZakupu::brak_srodkow);
    CHECK(automat.saldo() == 200);
    CHECK(automat.wybrane_id() == 1);
    CHECK(automat.asortyment()[0].zapas == 5);
}

TEST_CASE("Zakup produktu bez zapasu nie zmienia stanu")
{
    Automat automat;
    for (int i = 0; i < 4; ++i) {
        REQUIRE(automat.wplac_monete(500));
    }
    for (int i = 0; i < 5; ++i) {
        REQUIRE(automat.wybierz_produkt(1));
        REQUIRE(automat.kup() == StatusZakupu::sukces);
    }
    REQUIRE(automat.wybierz_produkt(1));

    CHECK(automat.kup() == StatusZakupu::brak_towaru);
    CHECK(automat.saldo() == 500);
    CHECK(automat.wybrane_id() == 1);
    CHECK(automat.asortyment()[0].zapas == 0);
}

TEST_CASE("Zakonczenie bez zakupu zwraca cala wplate i usuwa wybor")
{
    Automat automat;
    REQUIRE(automat.wplac_monete(500));
    REQUIRE(automat.wybierz_produkt(1));

    CHECK(automat.zakoncz_transakcje() == 500);
    CHECK(automat.saldo() == 0);
    CHECK_FALSE(automat.wybrane_id().has_value());
    CHECK(automat.asortyment()[0].zapas == 5);
    CHECK(automat.zakoncz_transakcje() == 0);
}
