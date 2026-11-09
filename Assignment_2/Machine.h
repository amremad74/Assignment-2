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
    void Set_PC(uint16_t address)
    {
        pc=address;
    };
    void Increment_PC()
    {
        pc+=2;
    };
    uint16_t &Get_PC() const
    {
        return pc;
    };
    Memory &Get_memory() const
    {
        return memory;
    }
    Register &Get_register() const
    {
        return registers;
    }
    Screen &Get_screen() const
    {
        return screen;
    }
    void Halt()
    {
        halted=true;
    };
    void Run();
};

#endif
