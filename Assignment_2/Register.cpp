#include "Register.h"
#include <iostream>

using namespace std;


Register::Register() {
    clear(); 
}


void Register::clear() {
    for (int i = 0; i < 16; i++) {
        values[i] = 0;
    }
}


uint8_t Register::read(uint8_t index) {
    if (index < 16) {
        return values[index];
    }

    cerr << "Error: Invalid register index! \n";
    return 0;
}


void Register::write(uint8_t index, uint8_t value) {
    if (index < 16) {
        values[index] = value;
    }
    else {
        cerr << "Error: Register index out of range! \n";
    }
}