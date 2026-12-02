#include <cstdint>
#include <iostream>
extern "C" uint8_t encode(uint8_t data)
{
    int bit1=data%2;
    uint8_t num=0b00000000;
    num=num|(data%2<<6);
    data/=2;
    num=num|(data%2<<5);
    data/=2;
    num=num|(data%2<<4);
    data/=2;
    num=num|(data%2<<2);
    int p1=0;
    if (((num & (1<<2))+ (num & (1<<4))+(num&(1<<6)))%2==1){
        num=num|1;
    }


      if (((num & (1<<2))+ (num & (1<<5))+(num&(1<<6)))%2==1){
        num=num|(1<<1);
    }

    if (((num & (1<<4))+ (num & (1<<5))+(num&(1<<6)))%2==1){
        num=num|(1<<2);
    }
    
    return num;
}

extern "C" uint8_t decode(uint8_t data)
{
    // TODO: Implement Hamming decoding
    return 0;
}