#include <cstdint>

uint8_t bit_mask = 1;

bool _position_check(uint8_t data, int position){
    return data & bit_mask << position;
}

bool Paraty_at_position(uint8_t data, int position1, int position2, int position3){
    int counter = 0 ;
    if (_position_check(data, position1)){counter++;}
    if (_position_check(data, position2)){counter++;}
    if (_position_check(data, position3)){counter++;}
    return counter % 2 == 0 ? 0 : 1;
}

extern "C" uint8_t encode(uint8_t data)
{
    // data = 0b0000xyzv
    uint8_t encoded_data = 0;
    
    encoded_data |= data & bit_mask << 3;
    // encoded_data = 0b0000x000
    encoded_data |= data & bit_mask << 2;
    // encoded_data = 0b0000xy00
    encoded_data |= data & bit_mask << 1;
    // encoded_data = 0b0000xyz0

    encoded_data <<= 1;
    // encoded_data = 0b000xyz00

    // bit_mask = 0b0000000v
    encoded_data |= data & bit_mask;
    // encoded_data = 0b000xyz0v
    encoded_data <<= 2;
    // encoded_data = 0b0xyz0v00


    // Calculate P1 (6,4,3 place at 0)
    encoded_data |= Paraty_at_position(encoded_data,6,4,2);
    // encoded_data = 0b0xyz0v0P1


    // Calculate P2 (6,5,2 place at 1)
    encoded_data |= Paraty_at_position(encoded_data,6,5,2) << 1;
    // encoded_data = 0b0xyz0vP2P1


    // Calculate P3 (6,5,4 place at 3)
    encoded_data |= Paraty_at_position(encoded_data,6,5,4) << 3;
    // encoded_data = 0b0xyzP3vP2P1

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