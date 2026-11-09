#pragma once
#include "Instruction.h"

// Handles C000: stop machine execution.
class Stop : public Instruction {
public:
    using Instruction::Instruction;
    void execute(Machine& m) override;
};
