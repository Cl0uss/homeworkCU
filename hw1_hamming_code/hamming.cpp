#include <cstdint>

extern "C" uint8_t encode(uint8_t data)
{
    int d1 = (data >> 0) & 1;
    int d2 = (data >> 1) & 1;
    int d3 = (data >> 2) & 1;
    int d4 = (data >> 3) & 1;

    int p1 = d1 ^ d2 ^ d4;
    int p2 = d1 ^ d3 ^ d4;
    int p4 = d2 ^ d3 ^ d4;

    uint8_t out = 0;
    out |= (uint8_t)((p1 & 1) << 0);
    out |= (uint8_t)((p2 & 1) << 1);
    out |= (uint8_t)((d1 & 1) << 2);
    out |= (uint8_t)((p4 & 1) << 3);
    out |= (uint8_t)((d2 & 1) << 4);
    out |= (uint8_t)((d3 & 1) << 5);
    out |= (uint8_t)((d4 & 1) << 6);

    return out;
}

extern "C" uint8_t decode(uint8_t code)
{
    int p1 = (code >> 0) & 1;
    int p2 = (code >> 1) & 1;
    int d1 = (code >> 2) & 1;
    int p4 = (code >> 3) & 1;
    int d2 = (code >> 4) & 1;
    int d3 = (code >> 5) & 1;
    int d4 = (code >> 6) & 1;

    int s1 = p1 ^ (d1 ^ d2 ^ d4);
    int s2 = p2 ^ (d1 ^ d3 ^ d4);
    int s4 = p4 ^ (d2 ^ d3 ^ d4);

    int syndrome = (s4 << 2) | (s2 << 1) | s1;

    if (syndrome != 0 && syndrome <= 7) {
        code ^= (uint8_t)(1u << (syndrome - 1));
        d1 = (code >> 2) & 1;
        d2 = (code >> 4) & 1;
        d3 = (code >> 5) & 1;
        d4 = (code >> 6) & 1;
    }

    uint8_t out = 0;
    out |= (uint8_t)((d1 & 1) << 0);
    out |= (uint8_t)((d2 & 1) << 1);
    out |= (uint8_t)((d3 & 1) << 2);
    out |= (uint8_t)((d4 & 1) << 3);

    return out;
}