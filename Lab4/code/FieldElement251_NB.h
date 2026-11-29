#ifndef FIELD_ELEMENT_251_NB_H
#define FIELD_ELEMENT_251_NB_H

#include <iostream>
#include <string>
#include <array>
#include <cstdint>

class FieldElement251_NB
{
public:
    static constexpr size_t M = 251;
    static constexpr size_t NUM_WORDS = 4;
    static constexpr uint64_t TOP_WORD_MASK = 0x07FFFFFFFFFFFFFFULL;

    std::array<uint64_t, NUM_WORDS> words;

    FieldElement251_NB();
    explicit FieldElement251_NB(const std::array<uint64_t, NUM_WORDS>& w);
    explicit FieldElement251_NB(const std::string& bin_str);

    std::string toHexString() const;
    static FieldElement251_NB fromHexString(const std::string& hex_str);

    static FieldElement251_NB zero();
    static FieldElement251_NB one();

    bool isZero() const;
    bool isOne() const;
    bool operator==(const FieldElement251_NB& other) const;
    bool operator!=(const FieldElement251_NB& other) const;

    FieldElement251_NB operator+(const FieldElement251_NB& other) const;
    FieldElement251_NB operator-(const FieldElement251_NB& other) const;
    FieldElement251_NB& operator+=(const FieldElement251_NB& other);
    FieldElement251_NB& operator-=(const FieldElement251_NB& other);
    FieldElement251_NB operator*(const FieldElement251_NB& other) const;
    FieldElement251_NB& operator*=(const FieldElement251_NB& other);
    FieldElement251_NB power(uint64_t n) const;
    FieldElement251_NB power(const FieldElement251_NB& exponent) const;
    FieldElement251_NB invert() const;

    FieldElement251_NB square() const;
    uint8_t trace() const;

    int getBit(size_t index) const;
    void setBit(size_t index, int value);
    void maskUnusedBits();

    std::string toBinaryString() const;
    static FieldElement251_NB fromBinaryString(const std::string& str);

    friend std::ostream& operator<<(std::ostream& os, const FieldElement251_NB& elem);

private:
    struct LambdaRow
    {
        int cols[2];
        int count;
    };

    static const std::array<LambdaRow, M>& getLambda();
    FieldElement251_NB rotateLeft1() const;
};

#endif