#include "FieldElement251_NB.h"
#include <iostream>

int main()
{
    FieldElement251_NB z = FieldElement251_NB::zero();
    FieldElement251_NB o = FieldElement251_NB::one();
    FieldElement251_NB a("101100101");

    std::cout << "a + a == 0: " << ((a + a) == z) << "\n";
    std::cout << "a + 0 == a: " << ((a + z) == a) << "\n";
    std::cout << "trace(0):   " << static_cast<int>(z.trace()) << "\n";
    std::cout << "trace(1):   " << static_cast<int>(o.trace()) << "\n";
    std::cout << "trace(a):   " << static_cast<int>(a.trace()) << "\n";

    FieldElement251_NB sq = a;
    for (size_t i = 0; i < FieldElement251_NB::M; ++i)
    {
        sq = sq.square();
    }
    std::cout << "a^(2^251) == a: " << (sq == a) << "\n";

    return 0;
}