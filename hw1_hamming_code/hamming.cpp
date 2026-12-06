#include <cstdint>

extern "C" uint8_t encode(uint8_t data)
{
    const int d1 = data & 1;
    const int d2 = (data >> 1) & 1;
    const int d3 = (data >> 2) & 1;
    const int d4 = (data >> 3) & 1;

    // Each parity bit makes the number of 1s in its group even.
    const int p1 = d1 ^ d2 ^ d4;
    const int p2 = d1 ^ d3 ^ d4;
    const int p3 = d2 ^ d3 ^ d4;

    return (d4 << 6) | (d3 << 5) | (d2 << 4) | (p3 << 3)
         | (d1 << 2) | (p2 << 1) | p1;
}

extern "C" uint8_t decode(uint8_t data)
{
    // The guide numbers positions from 1 on the right.
    int errorPosition = 0;
    for (int position = 1; position <= 7; ++position) {
        if ((data >> (position - 1)) & 1) {
            errorPosition ^= position;
        }
    }

    if (errorPosition != 0) {
        data ^= 1u << (errorPosition - 1);
    }

    // Recover the data bits from positions 3, 5, 6 and 7.
    const int d1 = (data >> 2) & 1;
    const int d2 = (data >> 4) & 1;
    const int d3 = (data >> 5) & 1;
    const int d4 = (data >> 6) & 1;
    return (d4 << 3) | (d3 << 2) | (d2 << 1) | d1;
}
