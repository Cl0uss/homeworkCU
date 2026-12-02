#include <cstdint>
#include <iostream>
extern "C" uint8_t encode(uint8_t data)
{
    uint8_t num=0b0000000;
    num=num|(data%2<<3);
    data/=2;
    num=num|(data%2<<5);
    data/=2;
    num=num|(data%2<<6);
    data/=2;
    num=num|(data%2<<7);
    if (( ((num & (1<<3))>>3)+ ((num & (1<<5))>>5)+(((num&(1<<7)))>>7))%2==1){
        num=num|(1<<1);
    }


      if ((((num & (1<<3))>>3)+ ((num & (1<<6))>>6)+((num&(1<<7))>>7))%2==1){
        num=num|(1<<2);
    }

    if ((((num & (1<<5))>>5)+ ((num & (1<<6))>>6)+((num&(1<<7))>>7))%2==1){
        num=num|(1<<4);
    }
    
    return num;
}

extern "C" uint8_t decode(uint8_t data)
{
    // TODO: Implement Hamming decoding
    return 0;
}