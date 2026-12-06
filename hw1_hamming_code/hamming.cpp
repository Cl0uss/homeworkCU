#include <cstdint>

extern "C" uint8_t encode(uint8_t data)
{

uint8_t result = 0;

result |= ((data >> 0) & 1u) << 2; 
result |= ((data >> 1) & 1u) << 4; 
result |= ((data >> 2) & 1u) << 5; 
result |= ((data >> 3) & 1u) << 6; 

uint8_t p1= ((result>>2))  ^  ((result>>4))  ^ ((result>>6)) & 1u;
uint8_t p2= ((result>>2))  ^  ((result>>5))  ^ ((result>>6)) & 1u;
uint8_t p3= ((result>>4))  ^  ((result>>5))  ^ ((result>>6)) & 1u;

result |=p1;
result |= p2<<1;
result |= p3<<3;


return result;

}

extern "C" uint8_t decode(uint8_t data)
{
   

uint8_t p1= ((data>>0)  ^  (data>>2)  ^ (data>>4) ^  (data>>6))& 1u;

uint8_t p2= ((data>>1)  ^  (data>>2)  ^ (data>>5) ^  (data>>6)) & 1u;
uint8_t p3= ((data>>3)  ^  (data>>4)  ^ (data>>5) ^  (data>>6)) & 1u;
unint8_t error = p1 + (p2 * 2) + (p3 * 4);
if(error != 0){
    data ^= (1 << (error - 1));
}
uint8_t result = 0;

result |= (data >> 2) & 1u;
result |= ((data >> 4) & 1u)<< 1;
result |= ((data >> 5) & 1u)<< 2;
result |= ((data >> 6) & 1u)<<3;


return result;

}