#pragma once
#include "Instruction.h"

class Jump : public Instruction {
public:
    using Instruction::Instruction;
    void execute(Machine& m) override;
};
