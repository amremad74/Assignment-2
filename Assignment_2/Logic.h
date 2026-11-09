#pragma once
#include "Instruction.h"

class Logic : public Instruction {
public:
    using Instruction::Instruction;
    void execute(Machine& m) override;
};
