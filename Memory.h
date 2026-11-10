#ifndef MEMORY_H
#define MEMORY_H

#include <cstdint>

class Memory {
private:
    uint8_t cells[256];
public:
    Memory();

    uint8_t read(uint8_t address);
    void write(uint8_t address, uint8_t value);
    void clear();
};

#endif