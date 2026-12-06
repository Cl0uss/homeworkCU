#include <cstdint>

extern "C" uint8_t encode(uint8_t data)
{
    unsigned code = 0;
    code = code | (((data >> 0) & 1u) << 2);   
    code = code | (((data >> 1) & 1u) << 4);   
    code = code | (((data >> 2) & 1u) << 5);   
    code = code | (((data >> 3) & 1u) << 6); 
    unsigned p1 = (((code >> 2) & 1u) + ((code >> 4) & 1u) + ((code >> 6) & 1u)) & 1u;
    unsigned p2 = (((code >> 2) & 1u) + ((code >> 5) & 1u) + ((code >> 6) & 1u)) & 1u;
    unsigned p3 = (((code >> 4) & 1u) + ((code >> 5) & 1u) + ((code >> 6) & 1u)) & 1u;  
    code = code | (p1 << 0);
    code = code | (p2 << 1);
    code = code | (p3 << 3);
    return code;

    return 0;
}

extern "C" uint8_t decode(uint8_t data)

{   unsigned value = data;
    unsigned c1 = ((value >> 0) & 1u) + ((value >> 2) & 1u) + ((value >> 4) & 1u) + ((value >> 6) & 1u);
    unsigned c2 = ((value >> 1) & 1u) + ((value >> 2) & 1u) + ((value >> 5) & 1u) + ((value >> 6) & 1u);
    unsigned c3 = ((value >> 3) & 1u) + ((value >> 4) & 1u) + ((value >> 5) & 1u) + ((value >> 6) & 1u);
    unsigned syndrome = (c1 & 1u) * 1 + (c2 & 1u) * 2 + (c3 & 1u) * 4;
    if (syndrome != 0) {
        value = value ^ (1u << (syndrome - 1));
    }
    unsigned d1 = (value >> 2) & 1u;
    unsigned d2 = ((value >> 4) & 1u) << 1;
    unsigned d3 = ((value >> 5) & 1u) << 2;
    unsigned d4 = ((value >> 6) & 1u) << 3;
    return d1 | d2 | d3 | d4;

    return 0;
}