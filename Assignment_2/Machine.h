#ifndef MACHINE_H
#define MACHINE_H



#include <cstdint>
#include "Register.h"
#include "Memory.h"
#include "Screen.h"
class Machine
{
private:
    Register registers;
    Memory memory;
    Screen screen;
    uint16_t pc = 0;
    bool halted= false;

public:
    void Run();
};

#endif
