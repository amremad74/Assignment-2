#ifndef MACHINE_H
#define MACHINE_H



#include <cstdint>
#include "Register.h"
#include "Memory.h"
#include "Screen.h"
#include <string>
#include <iostream>

class Machine
{
private:
    Register registers;
    Memory memory;
    Screen screen;
    uint16_t pc = 0;
    bool stopped= false;

public:
    void Set_PC(uint16_t address);
    uint16_t Get_PC() ;
    void Increment_PC();
    Memory &Get_Memory() ;
    Register &Get_Register() ;
    Screen &Get_Screen() ;
    void Reset();
    bool Load_Program(const std::string& filename, uint8_t start_address = 0);
    void Stop();
    void Run();
};

#endif
