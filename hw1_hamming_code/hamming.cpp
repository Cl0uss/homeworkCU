#include <cstdint>
#include <iostream>
extern "C" uint8_t encode(uint8_t data)
{
    uint8_t num = 0;

    num |= (data % 2) << 2;
    data /= 2;

    num |= (data % 2) << 4;
    data /= 2;

    num |= (data % 2) << 5;
    data /= 2;

    num |= (data % 2) << 6;


    if ((((num >> 2) & 1) +
         ((num >> 4) & 1) +
         ((num >> 6) & 1)) % 2 == 1)
    {
        num |= (1 << 0);
    }


    if ((((num >> 2) & 1) +
         ((num >> 5) & 1) +
         ((num >> 6) & 1)) % 2 == 1)
    {
        num |= (1 << 1);
    }


    if ((((num >> 4) & 1) +
         ((num >> 5) & 1) +
         ((num >> 6) & 1)) % 2 == 1)
    {
        num |= (1 << 3);
    }

    return num;
}

extern "C" uint8_t decode(uint8_t data)
{
    // TODO: Implement Hamming decoding
    int shift=0;

    if ((((data>>2)&1)+((data>>0)&1)+((data>>4)&1)+((data>>6)&1))%2==1){
        shift+=1;
    }


      if ((((data>>1)&1)+((data>>2)&1)+((data>>5)&1)+((data>>6)&1))%2==1){
        shift+=2;
    }

      if ((((data>>3)&1)+((data>>4)&1)+((data>>5)&1)+((data>>6)&1))%2==1){
        shift+=4;
    }

    if (shift>0){
        shift-=1;
        data^=(1<<shift);

    }
    uint8_t result = 0;

    result|=((data>>2)&1)<<0;
    result|=((data>>4)&1)<<1;
    result|=((data>>5)&1)<<2;
    result|=((data>>6)&1)<<3;

    return result;

}