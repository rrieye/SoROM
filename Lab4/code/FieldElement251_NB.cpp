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

FieldElement251_NB FieldElement251_NB::operator+(const FieldElement251_NB& other) const
{
    FieldElement251_NB res;
    for (size_t i = 0; i < NUM_WORDS; ++i)
    {
        res.words[i] = words[i] ^ other.words[i];
    }
    return res;
}

FieldElement251_NB FieldElement251_NB::operator-(const FieldElement251_NB& other) const
{
    return *this + other;
}

FieldElement251_NB& FieldElement251_NB::operator+=(const FieldElement251_NB& other)
{
    for (size_t i = 0; i < NUM_WORDS; ++i)
    {
        words[i] ^= other.words[i];
    }
    return *this;
}

FieldElement251_NB& FieldElement251_NB::operator-=(const FieldElement251_NB& other)
{
    return *this += other;
}

FieldElement251_NB FieldElement251_NB::square() const
{
    FieldElement251_NB res;
    uint64_t top_bit = (words[3] >> 58) & 1ULL;
    res.words[0] = (words[0] << 1) | top_bit;
    res.words[1] = (words[1] << 1) | (words[0] >> 63);
    res.words[2] = (words[2] << 1) | (words[1] >> 63);
    res.words[3] = ((words[3] << 1) | (words[2] >> 63)) & TOP_WORD_MASK;
    return res;
}

uint8_t FieldElement251_NB::trace() const
{
    uint64_t folded = words[0] ^ words[1] ^ words[2] ^ words[3];
    return static_cast<uint8_t>(__builtin_popcountll(folded) & 1);
}

const std::array<FieldElement251_NB::LambdaRow, FieldElement251_NB::M>& FieldElement251_NB::getLambda()
{
    static const std::array<LambdaRow, M> lambda = []()
    {
        std::array<LambdaRow, M> table;
        const int p = 2 * static_cast<int>(M) + 1;
        std::array<int, M> pow2;
        pow2[0] = 1;
        for (size_t i = 1; i < M; ++i)
        {
            pow2[i] = (pow2[i - 1] * 2) % p;
        }

        for (size_t i = 0; i < M; ++i)
        {
            table[i].count = 0;
            for (size_t j = 0; j < M; ++j)
            {
                int sum = (pow2[i] + pow2[j]) % p;
                int diff1 = (pow2[i] - pow2[j] + p) % p;
                int diff2 = (pow2[j] - pow2[i] + p) % p;
                if (sum == 1 || sum == p - 1 || diff1 == 1 || diff2 == 1)
                {
                    table[i].cols[table[i].count] = static_cast<int>(j);
                    table[i].count++;
                }
            }
        }
        return table;
    }();
    return lambda;
}

FieldElement251_NB FieldElement251_NB::rotateLeft1() const
{
    FieldElement251_NB res;
    uint64_t low_bit = words[0] & 1ULL;
    res.words[0] = (words[0] >> 1) | (words[1] << 63);
    res.words[1] = (words[1] >> 1) | (words[2] << 63);
    res.words[2] = (words[2] >> 1) | (words[3] << 63);
    res.words[3] = (words[3] >> 1) | (low_bit << 58);
    return res;
}

FieldElement251_NB FieldElement251_NB::operator*(const FieldElement251_NB& other) const
{
    const auto& lambda = getLambda();
    FieldElement251_NB res;
    FieldElement251_NB u = *this;
    FieldElement251_NB v = other;

    for (size_t i = 0; i < M; ++i)
    {
        int z_bit = 0;
        for (size_t r = 0; r < M; ++r)
        {
            if (u.getBit(r))
            {
                for (int k = 0; k < lambda[r].count; ++k)
                {
                    z_bit ^= v.getBit(lambda[r].cols[k]);
                }
            }
        }
        if (z_bit)
        {
            res.setBit(i, 1);
        }
        u = u.rotateLeft1();
        v = v.rotateLeft1();
    }

    return res;
}

FieldElement251_NB& FieldElement251_NB::operator*=(const FieldElement251_NB& other)
{
    *this = *this * other;
    return *this;
}

FieldElement251_NB FieldElement251_NB::power(uint64_t n) const
{
    if (n == 0)
    {
        return FieldElement251_NB::one();
    }

    if (n == 1)
    {
        return *this;
    }

    FieldElement251_NB res = FieldElement251_NB::one();
    FieldElement251_NB base = *this;

    int highest_bit = 63;
    while (highest_bit >= 0 && !((n >> highest_bit) & 1ULL))
    {
        highest_bit--;
    }

    for (int i = highest_bit; i >= 0; --i)
    {
        res = res.square();
        if ((n >> i) & 1ULL)
        {
            res *= base;
        }
    }

    return res;
}

FieldElement251_NB FieldElement251_NB::power(const FieldElement251_NB& exponent) const
{
    FieldElement251_NB res = FieldElement251_NB::one();
    int first_bit = -1;

    for (size_t i = 0; i < M; ++i)
    {
        if (exponent.getBit(i))
        {
            first_bit = static_cast<int>(i);
            break;
        }
    }

    if (first_bit == -1)
    {
        return res;
    }

    for (size_t i = static_cast<size_t>(first_bit); i < M; ++i)
    {
        res = res.square();
        if (exponent.getBit(i))
        {
            res *= *this;
        }
    }

    return res;
}

static FieldElement251_NB power2k(const FieldElement251_NB& a, int k)
{
    FieldElement251_NB res = a;
    for (int i = 0; i < k; ++i)
    {
        res = res.square();
    }
    return res;
}

FieldElement251_NB FieldElement251_NB::invert() const
{
    if (isZero())
    {
        return FieldElement251_NB::zero();
    }

    size_t m_minus_1 = M - 1;
    int highest_bit = 0;
    while ((size_t(1) << (highest_bit + 1)) <= m_minus_1)
    {
        highest_bit++;
    }

    FieldElement251_NB b = *this;
    int k = 1;

    for (int i = highest_bit - 1; i >= 0; --i)
    {
        b = power2k(b, k) * b;
        k *= 2;

        if ((m_minus_1 >> i) & 1)
        {
            b = b.square() * (*this);
            k += 1;
        }
    }

    return b.square();
}

std::string FieldElement251_NB::toHexString() const
{
    std::string bin = "00000" + toBinaryString();
    static const char* HEX_DIGITS = "0123456789ABCDEF";
    std::string hex;
    hex.reserve(64);

    for (size_t i = 0; i < 256; i += 4)
    {
        int val = 0;
        for (size_t j = 0; j < 4; ++j)
        {
            val = (val << 1) | (bin[i + j] == '1' ? 1 : 0);
        }
        hex.push_back(HEX_DIGITS[val]);
    }

    return hex;
}

FieldElement251_NB FieldElement251_NB::fromHexString(const std::string& hex_str)
{
    std::string bin;
    bin.reserve(hex_str.length() * 4);

    for (char ch : hex_str)
    {
        int val = 0;
        if (ch >= '0' && ch <= '9')
        {
            val = ch - '0';
        }
        else if (ch >= 'A' && ch <= 'F')
        {
            val = 10 + (ch - 'A');
        }
        else if (ch >= 'a' && ch <= 'f')
        {
            val = 10 + (ch - 'a');
        }
        else
        {
            continue;
        }

        for (int b = 3; b >= 0; --b)
        {
            bin.push_back(((val >> b) & 1) ? '1' : '0');
        }
    }

    if (bin.length() > M)
    {
        bin = bin.substr(bin.length() - M);
    }
    else if (bin.length() < M)
    {
        bin = std::string(M - bin.length(), '0') + bin;
    }

    return fromBinaryString(bin);
}