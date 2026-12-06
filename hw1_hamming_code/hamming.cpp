#include <cstdint>

extern "C" uint8_t encode(uint8_t data)
{
    // TODO: Implement Hamming encoding
    uint8_t d1 = (data >> 0) & 1u;
    uint8_t d2 = (data >> 1) & 1u;
    uint8_t d3 = (data >> 2) & 1u;
    uint8_t d4 = (data >> 3) & 1u;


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
    // TODO: Implement Hamming decoding
    uint8_t b1 = (data >> 0) & 1u;
    uint8_t b2 = (data >> 1) & 1u;
    uint8_t b3 = (data >> 2) & 1u;
    uint8_t b4 = (data >> 3) & 1u;
    uint8_t b5 = (data >> 4) & 1u;
    uint8_t b6 = (data >> 5) & 1u;
    uint8_t b7 = (data >> 6) & 1u;

    uint8_t c1 = b1 ^ b3 ^ b5 ^ b7;
    uint8_t c2 = b2 ^ b3 ^ b6 ^ b7;
    uint8_t c3 = b4 ^ b5 ^ b6 ^ b7;

    uint8_t mainParity = c1 + (c2 << 1) + (c3 << 2);

    if (mainParity != 0) {
        data ^= (1u << (mainParity - 1));
    }

    uint8_t d1 = (data >> 2) & 1u;
    uint8_t d2 = (data >> 4) & 1u;
    uint8_t d3 = (data >> 5) & 1u;
    uint8_t d4 = (data >> 6) & 1u;

    uint8_t dec = 0;
    dec |= (d1 << 0);
    dec |= (d2 << 1);
    dec |= (d3 << 2);
    dec |= (d4 << 3);

    return dec;

}