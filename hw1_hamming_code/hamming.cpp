#include <cstdint>

extern "C" uint8_t encode(uint8_t data)
{
    uint8_t d1 = (data >> 0) & 1, d2 = (data >> 1) & 1, d3 = (data >> 2) & 1, d4 = (data >> 3) & 1;
    uint8_t p1 = d1 ^ d2 ^ d4, p2 = d1 ^ d3 ^ d4, p3 = d2 ^ d3 ^ d4;

    return (p1 << 0) | (p2 << 1) | (d1 << 2) | (p3 << 3) | (d2 << 4) | (d3 << 5) | (d4 << 6);

}

extern "C" uint8_t decode(uint8_t data)
{
    uint8_t s1 = ((data >> 0) ^ (data >> 2) ^ (data >> 4) ^ (data >> 6)) & 1;
    uint8_t s2 = ((data >> 1) ^ (data >> 2) ^ (data >> 5) ^ (data >> 6)) & 1;
    uint8_t s3 = ((data >> 3) ^ (data >> 4) ^ (data >> 5) ^ (data >> 6)) & 1;

    uint8_t error = s1 + s2 * 2 + s3 * 4;
    if (error) data ^= (1 << (error - 1));

    return ((data >> 2) & 1) | (((data >> 4) & 1) << 1) | (((data >> 5) & 1) << 2) | (((data >> 6) & 1) << 3);
}
```[cite: 1, 3, 4, 5, 6]