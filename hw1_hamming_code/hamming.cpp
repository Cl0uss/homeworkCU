#include <cstdint>
uint8_t bit_mask = 1;
bool Paraty_at_position(uint8_t data, int position1, int position2, int position3){
    int counter = 0 ;
    if (data & bit_mask << position1){counter++;}
    if (data & bit_mask << position2){counter++;}
    if (data & bit_mask << position3){counter++;}
    return counter % 2 == 0 ? 0 : 1;
}
extern "C" uint8_t encode(uint8_t data){
    uint8_t encoded_data = 0;
    encoded_data |= data & 0b1110;
    encoded_data <<= 1;
    encoded_data |= data & bit_mask;
    encoded_data <<= 2;
    encoded_data |= Paraty_at_position(encoded_data,6,4,2);
    encoded_data |= Paraty_at_position(encoded_data,6,5,2) << 1;
    encoded_data |= Paraty_at_position(encoded_data,6,5,4) << 3;
    return encoded_data;
}
extern "C" uint8_t decode(uint8_t data)
{   
    uint8_t decoded_data = 0;
    // decoded_data = 0b00000000
    // data = 0b0xyzP3vP2P1

    // "blind trust"
    decoded_data |= ((data >> 6) & 1) << 3; 
    // decoded_data = 0b0000000x
    decoded_data |= ((data >> 5) & 1) << 2; 
    // decoded_data = 0b000000xy
    decoded_data |= ((data >> 4) & 1) << 1; 
    // decoded_data = 0b00000xyz
    decoded_data |= ((data >> 2) & 1); 
    // decoded_data = 0b0000xyzv
    return decoded_data;
}