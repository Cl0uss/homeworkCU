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
    uint8_t encoded_data = ((data & 0b1110) << 3) | ((data & bit_mask) << 2);
    encoded_data |= Paraty_at_position(encoded_data,6,4,2) | Paraty_at_position(encoded_data,6,5,2) << 1 | Paraty_at_position(encoded_data,6,5,4) << 3;
    return encoded_data;
}
extern "C" uint8_t decode(uint8_t data)
{   
    uint8_t decoded_data = 0;

    //check parity bits
    bool P1 = Paraty_at_position(data,6,4,2) ^ ((data >> 0) & 1);
    bool P2 = Paraty_at_position(data,6,5,2) ^ ((data >> 1) & 1);
    bool P3 = Paraty_at_position(data,6,5,4) ^ ((data >> 3) & 1);
    //FIX ERROR
    if (P1 || P2 || P3){
        int error_position = P1 * 1 + P2 * 2 + P3 * 4;
        data ^= bit_mask << (error_position - 1);
    }

    //decode
    decoded_data |= ((data >> 6) & 1) << 3 | ((data >> 5) & 1) << 2 | ((data >> 4) & 1) << 1| ((data >> 2) & 1); 

    return decoded_data;
}