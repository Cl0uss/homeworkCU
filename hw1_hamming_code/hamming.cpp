#include <cstdint>

extern "C" uint8_t encode(uint8_t data)
{
    // TODO: Implement Hamming encoding

    uint8_t x = 0;

    x = x | ((data & 1) << 2);
    x = x | ((data >> 1) & 1) << 4;
    x = x | ((data >> 2) & 1) << 5;
    x = x | ((data >> 3) & 1) << 6;


    uint8_t p1 = ((x >> 2) ^ (x >> 4) ^ (x >> 6)) & 1;
    uint8_t p2 = ((x >> 2) ^ (x >> 5) ^ (x >> 6)) & 1;
    uint8_t p3 = ((x >> 4) ^ (x >> 5) ^ (x >> 6)) & 1;

    x = x | p1;
    x = x | p2 << 1;
    x = x | p3 << 3;

    return x;
}

extern "C" uint8_t decode(uint8_t data)
{
    // TODO: Implement Hamming decoding
    uint8_t x = data;
    uint8_t p1_count =  (x & 1) + ((x >> 2) & 1) + ((x >> 4) & 1) + ((x >> 6) & 1);

    uint8_t p2_count =  ((x >> 1) & 1) + ((x >> 2) & 1) + ((x >> 5) & 1) + ((x >> 6) & 1);

    uint8_t p3_count =  ((x >> 3) & 1) + ((x >> 4) & 1) + ((x >> 5) & 1) + ((x >> 6) & 1);

    uint8_t s1 = p1_count % 2;
    uint8_t s2 = p2_count % 2;
    uint8_t s3 = p3_count % 2;

    uint8_t syndrome = (s1 << 0) | (s2 << 1) | (s3 << 2);

    if (syndrome != 0)
    {
        x = x ^ (1 << (syndrome - 1));
    }

    uint8_t result = 0;

    result = result | ((x >> 2) & 1) << 0;
    result = result | ((x >> 4) & 1) << 1;
    result = result | ((x >> 5) & 1) << 2;
    result = result | ((x >> 6) & 1) << 3;

    return result;
}
