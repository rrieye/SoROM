#ifndef BENCHMARKS_NB_H
#define BENCHMARKS_NB_H

#include "FieldElement251_NB.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <random>
#include <string>

inline FieldElement251_NB makeBenchElement(std::mt19937_64& rng)
{
    std::array<uint64_t, FieldElement251_NB::NUM_WORDS> w;
    for (size_t i = 0; i < FieldElement251_NB::NUM_WORDS; ++i)
    {
        w[i] = rng();
    }
    return FieldElement251_NB(w);
}

inline void printBenchRow(const std::string& name, int iterations, double avg_ns)
{
    std::cout << std::left << std::setw(22) << name
              << std::right << std::setw(12) << iterations
              << std::setw(16) << std::fixed << std::setprecision(2) << avg_ns
              << std::setw(16) << std::fixed << std::setprecision(4) << (avg_ns / 1000.0)
              << "\n";
}

inline void runAllBenchmarks()
{
    std::mt19937_64 rng(42);
    FieldElement251_NB a = makeBenchElement(rng);
    FieldElement251_NB b = makeBenchElement(rng);
    FieldElement251_NB exp = makeBenchElement(rng);
    while (a.isZero())
    {
        a = makeBenchElement(rng);
    }

    volatile uint64_t sink = 0;

    std::cout << "\nBenchmarks:\n";
    std::cout << std::left << std::setw(22) << "Operation"
              << std::right << std::setw(12) << "Iterations"
              << std::setw(16) << "Avg (ns)"
              << std::setw(16) << "Avg (us)"
              << "\n";
    std::cout << std::string(66, '-') << "\n";

    {
        const int iters = 1000000;
        auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < iters; ++i)
        {
            FieldElement251_NB res = a + b;
            sink ^= res.words[0];
        }
        auto end = std::chrono::steady_clock::now();
        double total_ns = std::chrono::duration<double, std::nano>(end - start).count();
        printBenchRow("Addition (+)", iters, total_ns / iters);
    }

    {
        const int iters = 1000000;
        auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < iters; ++i)
        {
            FieldElement251_NB res = a.square();
            sink ^= res.words[0];
        }
        auto end = std::chrono::steady_clock::now();
        double total_ns = std::chrono::duration<double, std::nano>(end - start).count();
        printBenchRow("Squaring (square)", iters, total_ns / iters);
    }

    {
        const int iters = 1000000;
        auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < iters; ++i)
        {
            uint8_t t = a.trace();
            sink ^= t;
        }
        auto end = std::chrono::steady_clock::now();
        double total_ns = std::chrono::duration<double, std::nano>(end - start).count();
        printBenchRow("Trace (trace)", iters, total_ns / iters);
    }

    {
        const int iters = 2000;
        auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < iters; ++i)
        {
            FieldElement251_NB res = a * b;
            sink ^= res.words[0];
        }
        auto end = std::chrono::steady_clock::now();
        double total_ns = std::chrono::duration<double, std::nano>(end - start).count();
        printBenchRow("Multiplication (*)", iters, total_ns / iters);
    }

    {
        const int iters = 200;
        auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < iters; ++i)
        {
            FieldElement251_NB res = a.invert();
            sink ^= res.words[0];
        }
        auto end = std::chrono::steady_clock::now();
        double total_ns = std::chrono::duration<double, std::nano>(end - start).count();
        printBenchRow("Inversion (invert)", iters, total_ns / iters);
    }

    {
        const int iters = 50;
        auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < iters; ++i)
        {
            FieldElement251_NB res = a.power(exp);
            sink ^= res.words[0];
        }
        auto end = std::chrono::steady_clock::now();
        double total_ns = std::chrono::duration<double, std::nano>(end - start).count();
        printBenchRow("Power (251-bit N)", iters, total_ns / iters);
    }

    (void)sink;
}

#endif