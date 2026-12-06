#include <cstdint>

extern "C" uint8_t encode(uint8_t data)
{
    uint8_t result = 0;

    // Copy data bits into positions 3, 5, 6, 7
    result |= ((data >> 0) & 1) << 2;
    result |= ((data >> 1) & 1) << 4;
    result |= ((data >> 2) & 1) << 5;
    result |= ((data >> 3) & 1) << 6;

    // Calculate parity bits
    uint8_t p1 = ((result >> 2) ^ (result >> 4) ^ (result >> 6)) & 1;
    uint8_t p2 = ((result >> 2) ^ (result >> 5) ^ (result >> 6)) & 1;
    uint8_t p3 = ((result >> 4) ^ (result >> 5) ^ (result >> 6)) & 1;

    result |= p1;
    result |= p2 << 1;
    result |= p3 << 3;

    return result;
}

extern "C" uint8_t decode(uint8_t data)
{
    uint8_t p1 = ((data >> 0) ^ (data >> 2) ^ (data >> 4) ^ (data >> 6)) & 1;
    uint8_t p2 = ((data >> 1) ^ (data >> 2) ^ (data >> 5) ^ (data >> 6)) & 1;
    uint8_t p3 = ((data >> 3) ^ (data >> 4) ^ (data >> 5) ^ (data >> 6)) & 1;

    uint8_t syndrome = p1 + (p2 << 1) + (p3 << 2);

    if (syndrome != 0)
    {
        data ^= (1 << (syndrome - 1));
    }

    uint8_t result = 0;

    result |= ((data >> 2) & 1);
    result |= ((data >> 4) & 1) << 1;
    result |= ((data >> 5) & 1) << 2;
    result |= ((data >> 6) & 1) << 3;

    return result;
}