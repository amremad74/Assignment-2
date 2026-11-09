#pragma once
#include "Instruction.h"

class Stop : public Instruction {
public:
    using Instruction::Instruction;
    bool validate() const override
    { return n2 == 0 && n3 == 0 && n4 == 0;}
    void execute(Machine& m) override;
};
