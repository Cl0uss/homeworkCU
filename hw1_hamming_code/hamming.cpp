#include <cstdint>
#include <iostream>
using namespace std;

extern "C" uint8_t encode(uint8_t data)
{
    return data;
}

extern "C" uint8_t decode(uint8_t data)
{
    // TODO: Implement Hamming decoding
    return 0;
}