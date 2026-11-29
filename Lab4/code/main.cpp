#include "tests.h"
#include "benchmarks.h"
#include <iostream>

int main()
{
    runAllTests();

    FieldElement251_NB A = FieldElement251_NB::fromHexString(
        "0518AC6FA0FBA8C8C86CCD697DC564718D4FA0AEA303B66D51EAA73E9FF3682B"
    );
    FieldElement251_NB B = FieldElement251_NB::fromHexString(
        "025FC30E8809CB137D92C6976D8E2EBB20C5299E8AE90733EB612A1ED7276CC9"
    );
    FieldElement251_NB N = FieldElement251_NB::fromHexString(
        "0437E069C43E621C383CB980EFEA6CEFB30C6AB70348DAC8DEC77500381542AD"
    );

    std::cout << "A      = " << A.toHexString() << "\n";
    std::cout << "B      = " << B.toHexString() << "\n";
    std::cout << "N      = " << N.toHexString() << "\n";
    std::cout << "A + B  = " << (A + B).toHexString() << "\n";
    std::cout << "A * B  = " << (A * B).toHexString() << "\n";
    std::cout << "A^2    = " << A.square().toHexString() << "\n";
    std::cout << "A^(-1) = " << A.invert().toHexString() << "\n";
    std::cout << "A^N    = " << A.power(N).toHexString() << "\n";
    std::cout << "tr(A)  = " << static_cast<int>(A.trace()) << "\n";

    runAllBenchmarks();

    return 0;
}