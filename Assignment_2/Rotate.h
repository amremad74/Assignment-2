#pragma once
#include "Instruction.h"

class Rotate : public Instruction {
public:
    using Instruction::Instruction;
    bool validate() const override { return n3 == 0; }
    void execute(Machine& m) override;
};
