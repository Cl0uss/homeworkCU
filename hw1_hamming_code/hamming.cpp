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

    uint8_t code = 0;
    code |= p1 << 0;
    code |= p2 << 1;
    code |= d1 << 2;
    code |= p3 << 3;
    code |= d2 << 4;
    code |= d3 << 5;
    code |= d4 << 6;

    return code;
}

extern "C" uint8_t decode(uint8_t data)
{
    uint8_t b[8] = {0};
    for (int pos = 1; pos <= 7; pos++)
    {
        b[pos] = (data >> (pos - 1)) & 1;
    }

    uint8_t c1 = b[1] ^ b[3] ^ b[5] ^ b[7];
    uint8_t c2 = b[2] ^ b[3] ^ b[6] ^ b[7];
    uint8_t c3 = b[4] ^ b[5] ^ b[6] ^ b[7];

    int errorPos = c1 * 1 + c2 * 2 + c3 * 4;

    if (errorPos != 0)
    {
        b[errorPos] ^= 1;
    }

    uint8_t result = 0;
    result |= b[3] << 0;
    result |= b[5] << 1;
    result |= b[6] << 2;
    result |= b[7] << 3;

    return result;
}
