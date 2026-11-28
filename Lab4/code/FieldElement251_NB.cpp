#include "FieldElement251_NB.h"

FieldElement251_NB::FieldElement251_NB()
{
    words.fill(0);
}

FieldElement251_NB::FieldElement251_NB(const std::array<uint64_t, NUM_WORDS>& w)
{
    words = w;
    maskUnusedBits();
}

FieldElement251_NB::FieldElement251_NB(const std::string& bin_str)
{
    words.fill(0);
    *this = fromBinaryString(bin_str);
}

FieldElement251_NB FieldElement251_NB::zero()
{
    return FieldElement251_NB();
}

FieldElement251_NB FieldElement251_NB::one()
{
    std::array<uint64_t, NUM_WORDS> w = { ~0ULL, ~0ULL, ~0ULL, TOP_WORD_MASK };
    return FieldElement251_NB(w);
}

bool FieldElement251_NB::isZero() const
{
    for (size_t i = 0; i < NUM_WORDS; ++i)
    {
        if (words[i] != 0)
        {
            return false;
        }
    }
    return true;
}

bool FieldElement251_NB::isOne() const
{
    return words[0] == ~0ULL &&
           words[1] == ~0ULL &&
           words[2] == ~0ULL &&
           words[3] == TOP_WORD_MASK;
}

bool FieldElement251_NB::operator==(const FieldElement251_NB& other) const
{
    return words == other.words;
}

bool FieldElement251_NB::operator!=(const FieldElement251_NB& other) const
{
    return words != other.words;
}

void FieldElement251_NB::maskUnusedBits()
{
    words[3] &= TOP_WORD_MASK;
}

int FieldElement251_NB::getBit(size_t index) const
{
    if (index >= M)
    {
        return 0;
    }
    size_t word_idx = index / 64;
    size_t bit_idx = index % 64;
    return static_cast<int>((words[word_idx] >> bit_idx) & 1ULL);
}

void FieldElement251_NB::setBit(size_t index, int value)
{
    if (index >= M)
    {
        return;
    }
    size_t word_idx = index / 64;
    size_t bit_idx = index % 64;
    if (value)
    {
        words[word_idx] |= (1ULL << bit_idx);
    }
    else
    {
        words[word_idx] &= ~(1ULL << bit_idx);
    }
}

std::string FieldElement251_NB::toBinaryString() const
{
    std::string s;
    s.reserve(M);
    for (size_t i = 0; i < M; ++i)
    {
        s.push_back(getBit(i) ? '1' : '0');
    }
    return s;
}

FieldElement251_NB FieldElement251_NB::fromBinaryString(const std::string& str)
{
    FieldElement251_NB elem;
    size_t len = str.length();
    for (size_t i = 0; i < len && i < M; ++i)
    {
        if (str[i] == '1')
        {
            elem.setBit(i, 1);
        }
    }
    return elem;
}

std::ostream& operator<<(std::ostream& os, const FieldElement251_NB& elem)
{
    os << elem.toBinaryString();
    return os;
}