#include "FieldElement251_NB.h"
#include <iostream>

int main()
{
    FieldElement251_NB z = FieldElement251_NB::zero();
    FieldElement251_NB o = FieldElement251_NB::one();

    std::cout << "Zero isZero: " << z.isZero() << ", isOne: " << z.isOne() << "\n";
    std::cout << "One  isZero: " << o.isZero() << ", isOne: " << o.isOne() << "\n";
    std::cout << "One  length: " << o.toBinaryString().length() << "\n";
    std::cout << "One  (bin):  " << o << "\n";

    FieldElement251_NB a("10110");
    std::cout << "a[0..4]: " << a.getBit(0) << a.getBit(1) << a.getBit(2) << a.getBit(3) << a.getBit(4) << "\n";

    return 0;
}