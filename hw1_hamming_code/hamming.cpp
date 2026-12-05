#include <cstdint>
#include <iostream>
using namespace std;

extern "C" uint8_t encode(uint8_t data)
{
    cout << data;
    return 0;
}

extern "C" uint8_t decode(uint8_t data)
{
    // TODO: Implement Hamming decoding
    return 0;
}