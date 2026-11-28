#include "FieldElement251_NB.h"
#include <iostream>

int main()
{
    FieldElement251_NB z = FieldElement251_NB::zero();
    FieldElement251_NB o = FieldElement251_NB::one();
    FieldElement251_NB a("10110010111000101011");
    FieldElement251_NB b("01101100101011100101");
    FieldElement251_NB c("11010101001101011010");

    std::cout << "a * 0 == 0:             " << ((a * z) == z) << "\n";
    std::cout << "a * 1 == a:             " << ((a * o) == a) << "\n";
    std::cout << "a * a == a.square():    " << ((a * a) == a.square()) << "\n";
    std::cout << "a * b == b * a:         " << ((a * b) == (b * a)) << "\n";
    std::cout << "(a + b) * c == a*c+b*c: " << (((a + b) * c) == (a * c + b * c)) << "\n";

    return 0;
}