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
    
    uint8_t result = 0;
    result |= (p1 << 0);
    result |= (p2 << 1);
    result |= (d1 << 2);
    result |= (p3 << 3);
    result |= (d2 << 4);
    result |= (d3 << 5);
    result |= (d4 << 6);
    
    return result;
    return 0;
}

extern "C" uint8_t decode(uint8_t data)
{
    // TODO: Implement Hamming decoding
   
    uint8_t p1 = (data >> 0) & 1u;
    uint8_t p2 = (data >> 1) & 1u;
    uint8_t d1 = (data >> 2) & 1u;
    uint8_t p3 = (data >> 3) & 1u;
    uint8_t d2 = (data >> 4) & 1u;
    uint8_t d3 = (data >> 5) & 1u;
    uint8_t d4 = (data >> 6) & 1u;

    uint8_t c1 = p1 ^ d1 ^ d2 ^ d4;
    uint8_t c2 = p2 ^ d1 ^ d3 ^ d4;
    uint8_t c3 = p3 ^ d2 ^ d3 ^ d4;

    uint8_t wrong_bit = (c3 << 2) | (c2 << 1) | c1;

    if (wrong_bit > 0) {
        data ^= (1u << (wrong_bit - 1));
    }

    d1 = (data >> 2) & 1u;
    d2 = (data >> 4) & 1u;
    d3 = (data >> 5) & 1u;
    d4 = (data >> 6) & 1u;

    return (d4 << 3) | (d3 << 2) | (d2 << 1) | d1;

    return 0;
}
