#ifndef SCREEN_H
#define SCREEN_H

#include <cstdint>

class Screen {
public:
    void display(uint8_t value);
    void clear();
};

#endif