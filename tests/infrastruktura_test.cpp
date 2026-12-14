#include <string_view>

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Infrastruktura testow obsluguje C++20")
{
    constexpr std::string_view nazwa{"symulator_automatu"};
    REQUIRE(nazwa.starts_with("symulator"));
}
