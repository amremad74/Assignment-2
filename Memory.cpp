#include "Memory.h"


Memory::Memory() {
    clear();
}


void Memory::clear() {
    for (int i = 0; i < 256; i++) {
        cells[i] = 0;
    }
}


uint8_t Memory::read(uint8_t address) {
    return cells[address];
}


void Memory::write(uint8_t address, uint8_t value) {
    cells[address] = value;
}