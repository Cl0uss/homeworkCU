#include <cstdint>
#include <iostream>
#include <cstdio>
#include <format>
using namespace std;

extern "C" uint8_t encode(uint8_t data)
{
    uint8_t result = 0;

    int nums[4] = {0, 0, 0, 0};

    for(int i = 3; i >= 0; i--){
        nums[i] = ((data >> i) & 1);
        printf("%d", nums[i]);
    }
    
    //pos3
    if(nums[0] == 1){
        result ^= (1 << 2); 
    }
    //pos5
    if(nums[1] == 1){
        result ^= (1 << 4);  
    }
    //pos6
    if(nums[2] == 1){
        result ^= (1 << 5);
    }
    //pos7
    if(nums[3] == 1){
        result ^= (1 << 6);
    }

    //now the Ps
    
    //P1 (pos1)
    if((nums[0] + nums[1] + nums[3]) % 2 == 1){
        result ^= 1;
    }
    //P2 (pos2)
    if((nums[0] + nums[2] + nums[3]) % 2 == 1){
        result ^= (1 << 1); 
    }
    //P3 (pos4)
    if((nums[1] + nums[2] + nums[3]) % 2 == 1){
        result ^= (1 << 3); 
    }
    
    printf("\n");
    
    //cout << bitset<7>(result) << "\n";
    return result;
}


extern "C" uint8_t decode(uint8_t data)
{
    int nums[7] = {0, 0, 0, 0, 0, 0, 0};
    uint8_t result = 0;
    
    
    for(int i = 6; i >= 0; i--){
        nums[i] = ((data >> i) & 1);
        printf("%d", nums[i]);
    }
    printf("\n");
    
    
    
    //checks
    int c1 = ((nums[0] + nums[2] + nums[4] + nums[6]) % 2);
    int c2 = (nums[1] + nums[2] + nums[5] + nums[6]) % 2;
    int c4 = (nums[3] + nums[4] + nums[5] + nums[6]) % 2;
    
    int error_pos = (c4 * 4) + (c2 *2) + (c1 * 1);
    
    //fixik
    if (error_pos != 0){
        nums[error_pos - 1] ^= 1;
    }
    
    //assembling the result
    if(nums[2] != 0){
        result ^= (1 << 0);
    }
    if(nums[4] != 0){
        result ^= (1 << 1);
    }
    if(nums[5] != 0){
        result ^= (1 << 2);
    }
    if(nums[6] != 0){
        result ^= (1 << 3);
    }
    
    
    return result;
}
