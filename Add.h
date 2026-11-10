#pragma once
#include "Instruction.h"

class Add : public Instruction {
public:
    using Instruction::Instruction;
    void execute(Machine& m) override;
};
