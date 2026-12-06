#include <cstdint>

extern "C" uint8_t encode(uint8_t data)
{
    const unsigned d1 = data & 1u;
    const unsigned d2 = (data >> 1) & 1u;
    const unsigned d3 = (data >> 2) & 1u;
    const unsigned d4 = (data >> 3) & 1u;

    const unsigned p1 = d1 ^ d2 ^ d4;
    const unsigned p2 = d1 ^ d3 ^ d4;
    const unsigned p3 = d2 ^ d3 ^ d4;

    return static_cast<uint8_t>(p1 | (p2 << 1) | (d1 << 2) | (p3 << 3) |
                                (d2 << 4) | (d3 << 5) | (d4 << 6));
}

extern "C" uint8_t decode(uint8_t data)
{
    unsigned codeword = data;
    const auto bitAt = [&codeword](unsigned position) {
        return (codeword >> (position - 1)) & 1u;
    };

    const unsigned p1 = bitAt(1) ^ bitAt(3) ^ bitAt(5) ^ bitAt(7);
    const unsigned p2 = bitAt(2) ^ bitAt(3) ^ bitAt(6) ^ bitAt(7);
    const unsigned p3 = bitAt(4) ^ bitAt(5) ^ bitAt(6) ^ bitAt(7);
    const unsigned syndrome = p1 | (p2 << 1) | (p3 << 2);

    if (syndrome != 0) {
        codeword ^= 1u << (syndrome - 1);
    }

    return static_cast<uint8_t>(bitAt(3) | (bitAt(5) << 1) |
                                (bitAt(6) << 2) | (bitAt(7) << 3));
}
