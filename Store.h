#pragma once
#include "Instruction.h"

class Store : public Instruction {
public:
    using Instruction::Instruction;
    void execute(Machine& m) override;
};
