#ifndef TESTS_NB_H
#define TESTS_NB_H

#include "FieldElement251_NB.h"
#include <iostream>
#include <random>
#include <cassert>

inline FieldElement251_NB randomElement(std::mt19937_64& rng)
{
    std::array<uint64_t, FieldElement251_NB::NUM_WORDS> w;
    for (size_t i = 0; i < FieldElement251_NB::NUM_WORDS; ++i)
    {
        w[i] = rng();
    }
    return FieldElement251_NB(w);
}

inline bool isPrimeNumber(int n)
{
    if (n < 2)
    {
        return false;
    }
    for (int i = 2; i * i <= n; ++i)
    {
        if (n % i == 0)
        {
            return false;
        }
    }
    return true;
}

inline void testONBExistence()
{
    const int m = static_cast<int>(FieldElement251_NB::M);
    const int p = 2 * m + 1;

    bool p_prime = isPrimeNumber(p);
    int k = 1;
    int val = 2 % p;
    while (val != 1 && k <= 2 * m)
    {
        val = (val * 2) % p;
        k++;
    }

    bool cond_a = (k == 2 * m);
    bool cond_b = (p % 4 == 3) && (k == m);
    bool exists = p_prime && (cond_a || cond_b);

    std::cout << "ONB Type 2 check (m = " << m << ", p = " << p << "):\n";
    std::cout << "  p is prime: " << p_prime << "\n";
    std::cout << "  p mod 4:    " << (p % 4) << "\n";
    std::cout << "  ord_p(2):   " << k << "\n";
    std::cout << "  ONB exists: " << exists << "\n";

    assert(exists);
}

inline void testFieldIdentities(int iterations = 10)
{
    std::mt19937_64 rng(251);
    FieldElement251_NB z = FieldElement251_NB::zero();
    FieldElement251_NB o = FieldElement251_NB::one();

    assert(z.isZero() && !z.isOne());
    assert(o.isOne() && !o.isZero());
    assert(z.trace() == 0);
    assert(o.trace() == 1);

    for (int i = 0; i < iterations; ++i)
    {
        FieldElement251_NB a = randomElement(rng);
        FieldElement251_NB b = randomElement(rng);
        FieldElement251_NB c = randomElement(rng);
        FieldElement251_NB d = randomElement(rng);
        while (d.isZero())
        {
            d = randomElement(rng);
        }

        assert(FieldElement251_NB::fromBinaryString(a.toBinaryString()) == a);

        assert((a + z) == a);
        assert((a + a) == z);
        assert((a + b) == (b + a));

        assert((a * z) == z);
        assert((a * o) == a);
        assert((a * b) == (b * a));
        assert(((a * b) * c) == (a * (b * c)));
        assert(((a + b) * c) == ((b * c) + (c * a)));

        assert((a * a) == a.square());
        assert(a.power(2) == a.square());
        assert(a.power(3) == (a * a.square()));

        assert((a + b).trace() == (a.trace() ^ b.trace()));
        assert(a.square().trace() == a.trace());

        FieldElement251_NB d_inv = d.invert();
        assert((d * d_inv) == o);
        assert(d.power(o) == o);
    }

    std::cout << "All field identity tests passed (" << iterations << " random sets)!\n";
}

inline void runAllTests()
{
    testONBExistence();
    testFieldIdentities(10);
}

#endif