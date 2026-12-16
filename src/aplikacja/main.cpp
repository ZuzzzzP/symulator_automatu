#include "terminal.hpp"

#include <iostream>

int main()
{
    Automat automat;
    for (int i = 0; i < 4; ++i) {
        automat.wplac_monete(500);
    }
    uruchom_terminal(automat, std::cin, std::cout);
}
