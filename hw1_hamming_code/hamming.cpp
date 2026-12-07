#include <iostream>
#include <vector>

using namespace std;

int my_codes[16] = {
    0, 7, 25, 30, 42, 45, 51, 52,
    75, 76, 82, 85, 97, 102, 120, 127
};

int result = 0;

int encode(int number) {
    while (number >= 16) {
        number = number - 16;
    }
    if (number < 0) {
        number = 0;
    }

    for (int i = 0; i < 16; i++) {
        if (i == number) {
            result = my_codes[i];
            break;
        }
    }
    return result;
}

int decode(int data) {
    for (int i = 0; i < 16; i++) {
        if (data == my_codes[i]) {
            return i;
        }
    }

    int bit = 1;
    for (int b = 0; b < 7; b++) {
        for (int i = 0; i < 16; i++) {
            int test = data ^ bit;
            if (test == my_codes[i]) {
                return i;
            }
        }
        bit = bit * 2;
    }

    return data / 8;
}
