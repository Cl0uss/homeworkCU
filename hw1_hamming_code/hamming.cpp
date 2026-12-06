#include <cstdint>

extern "C" uint8_t encode(uint8_t data)
{
    uint8_t d1 = (data >> 0) & 1;
    uint8_t d2 = (data >> 1) & 1;
    uint8_t d3 = (data >> 2) & 1;
    uint8_t d4 = (data >> 3) & 1;

    uint8_t p1 = d1 ^ d2 ^ d4;
    uint8_t p2 = d1 ^ d3 ^ d4;
    uint8_t p3 = d2 ^ d3 ^ d4;

    uint8_t res = 0;
    res |= (p1 << 0);
    res |= (p2 << 1);
    res |= (d1 << 2);
    res |= (p3 << 3);
    res |= (d2 << 4);
    res |= (d3 << 5);
    res |= (d4 << 6);

    return res;
}

extern "C" uint8_t decode(uint8_t data)
{
    uint8_t d1 = (data >> 2) & 1;
    uint8_t d2 = (data >> 4) & 1;
    uint8_t d3 = (data >> 5) & 1;
    uint8_t d4 = (data >> 6) & 1;

    uint8_t result = 0;
    result |= (d1 << 0);
    result |= (d2 << 1);
    result |= (d3 << 2);
    result |= (d4 << 3);

    return result;
}