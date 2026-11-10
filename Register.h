#ifndef REGISTER_H
#define REGISTER_H

#include <cstdint>


class Register {
private:
    uint8_t values[16];
public:
    Register();

    uint8_t read(uint8_t index);
    void write(uint8_t index, uint8_t value);
    void clear();
};

#endif
