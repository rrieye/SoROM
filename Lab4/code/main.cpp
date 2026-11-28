#include "FieldElement251_NB.h"
#include <iostream>

int main()
{
    FieldElement251_NB o = FieldElement251_NB::one();
    FieldElement251_NB a("10110010111000101011");

    FieldElement251_NB a_inv = a.invert();

    std::cout << "a * a^(-1) == 1:       " << ((a * a_inv) == o) << "\n";
    std::cout << "a^(2^251 - 1) == 1:    " << (a.power(o) == o) << "\n";
    std::cout << "a^2 == a.square():     " << (a.power(2) == a.square()) << "\n";
    std::cout << "a^3 == a * a.square(): " << (a.power(3) == (a * a.square())) << "\n";

    return 0;
}