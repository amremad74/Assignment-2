#include "Instruction.h"
#include "Machine.h"
#include "load.h"
#include "store.h"
#include "Add.h"
#include "Halt.h"
#include "Logic.h"
#include "Rotate.h"
#include "Jump.h"
#include "Stop.h"

class Move : public Instruction {
public:
    bool validate() const override {
        return n2==0;
    }
};

class Halt : public Instruction {
public:
    bool validate() const override {
        return n2==0 && n3==0 && n4==0;
    }
};


void Instruction::fetch(Machine& m) {
    uint8_t pc = m.Get_PC();
    word = (m.Get_Memory().read(pc) << 8) | m.Get_Memory().read(pc + 1);
}
void Instruction ::decode() {
    opcode = (word >> 12) & 0xF;
    n2 = (word >> 8) & 0xF;
    n3 = (word >> 4) & 0xF;
    n4 = word  & 0xF;
}
std::unique_ptr<Instruction> createInstruction(uint8_t opcode)
{
    switch (opcode) {
    case 0x1 : return std::make_unique<Load>();break;
    case 0x2 : return std::make_unique<Load>();break;
    case 0x3 : return std::make_unique<Store>();break;
    case 0x4 : return std::make_unique<Move>();break;
    case 0x5 : return std::make_unique<Add>();break;
    case 0x6 : return std::make_unique<Add>();break;
    case 0x7 : return std::make_unique<Logic>();break;
    case 0x8 : return std::make_unique<Logic>();break;
    case 0x9 : return std::make_unique<Logic>();break;
    case 0xA : return std::make_unique<Rotate>();break;
    case 0xB : return std::make_unique<Jump>(); break;
    case 0xC : return std::make_unique<Stop>(); break;
    default : return nullptr;
    }
}
