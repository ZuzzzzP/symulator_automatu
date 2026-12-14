#include "automat.hpp"

Automat::Automat()
    : produkty_{
          Produkt{1, "Woda", 300, 5},
          Produkt{2, "Sok", 450, 4},
          Produkt{3, "Cola", 500, 3}
      }
{
}

