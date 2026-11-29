#include "tests.h"
#include "benchmarks.h"
#include "FieldElement251.h"
#include <iostream>
#include <string>

int main()
{
    runFieldTests();
    runFieldBenchmarks();

    std::string hexA = "01BE3331E19BE841843173E696303C89DFEF1743CAC57A0D84CF0843F4F8C5EC"; 
    std::string hexB = "03D897F0A4743AFB675FFA333C7547A412982DE192602A2573A1F977408E701A";
    std::string hexN = "01B0BC958BD1182740875FC93648955AC557597ED6354ABABED2A9171FAD84D2";

    FieldElement251 A = FieldElement251::fromHexString(hexA);
    FieldElement251 B = FieldElement251::fromHexString(hexB);
    FieldElement251 N = FieldElement251::fromHexString(hexN);

    std::cout << "\n[RESULTS]\n";
    std::cout << "A:         " << A.toHexString() << "\n";
    std::cout << "B:         " << B.toHexString() << "\n";
    std::cout << "N:         " << N.toHexString() << "\n";
    std::cout << "A + B:     " << (A + B).toHexString() << "\n";
    std::cout << "A * B:     " << (A * B).toHexString() << "\n";
    std::cout << "A^2:       " << A.square().toHexString() << "\n";
    std::cout << "A^N:       " << A.power(N).toHexString() << "\n";
    std::cout << "Trace(A):  " << static_cast<int>(A.trace()) << "\n";
    
    FieldElement251 A_inv = A.invert();
    std::cout << "A^-1:      " << A_inv.toHexString() << "\n";
    std::cout << "A * A^-1:  " << (A * A_inv).toHexString() << "\n";
    std::cout << "=================================================================\n";

    return 0;
}