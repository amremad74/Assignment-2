#pragma once
#include "Instruction.h"

class Rotate : public Instruction {
public:
    using Instruction::Instruction;
    void execute(Machine& m) override;
};
