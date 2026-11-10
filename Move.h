#pragma once
#include "Instruction.h"

class Move : public Instruction {
public:
    using Instruction::Instruction;
    bool validate() const override { return n2 == 0; }
    void execute(Machine& m) override;
};
