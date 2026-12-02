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
    result |= (p1 << 3);
    result |= (d2 << 4);
    result |= (d3 << 5);
    result |= (d4 << 6);
    
    return result;
    return 0;
}

extern "C" uint8_t decode(uint8_t data)
{
    // TODO: Implement Hamming decoding
    return 0;
}
