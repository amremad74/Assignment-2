#pragma once
#include "Instruction.h"

class Stop : public Instruction {
public:
    using Instruction::Instruction;
    void execute(Machine& m) override;
};
