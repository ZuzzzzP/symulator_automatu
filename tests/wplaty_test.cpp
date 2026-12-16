#include "automat.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Saldo poczatkowe wynosi zero")
{
    const Automat automat;

    CHECK(automat.saldo() == 0);
}

TEST_CASE("Automat przyjmuje kazdy dozwolony nominal")
{
    constexpr int nominaly[] = {10, 20, 50, 100, 200, 500};

    for (const int nominal : nominaly) {
        CAPTURE(nominal);
        Automat automat;
        REQUIRE(automat.wplac_monete(nominal));
        CHECK(automat.saldo() == nominal);
    }
}

TEST_CASE("Kolejne wplaty zwiekszaja saldo")
{
    Automat automat;

    REQUIRE(automat.wplac_monete(20));
    REQUIRE(automat.wplac_monete(500));
    CHECK(automat.saldo() == 520);
}

TEST_CASE("Odrzucenie niedozwolonego nominalu nie zmienia salda")
{
    constexpr int nominaly[] = {-10, 0, 30, 501};
    Automat automat;
    REQUIRE(automat.wplac_monete(20));

    for (const int nominal : nominaly) {
        CAPTURE(nominal);
        CHECK_FALSE(automat.wplac_monete(nominal));
        CHECK(automat.saldo() == 20);
    }
}
