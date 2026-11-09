#include<iostream>
#include <cstdint>
#include "Machine.h"
#include "Instruction.h"

#include <memory>
using namespace std;

void Machine ::Run()
{
    while (! halted)
    {
        if (pc>254)
        {
            cout<<"Error : PC is out of range\n";
            break;
        }

        uint8_t op_code=(memory.read(pc)>>4) & 0xF;
        unique_ptr<Instruction> ins=make_instruction(op_code);
        if (ins==nullptr)
        {
            cout<<"Invalid opcode at PC = "<<int(pc)<<endl;
            break;
        }

        ins->Fetch(*this);
        Increment_PC();
        ins->Decode();
        if (!(ins->Validate()))
        {
            cout<<"Invalid Instruction at PC = "<<int(pc-2)<<endl;
            break;
        }
        ins->Excute(*this);


    }
};


