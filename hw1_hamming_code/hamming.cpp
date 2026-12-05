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
    
    cout << format("{:b}\n", result);
    return 0;
}

extern "C" uint8_t decode(uint8_t data)
{
    // TODO: Implement Hamming decoding
    return 0;
}


int main(){
   encode(11); 
}
