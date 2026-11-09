#pragma once
#include "Instruction.h"

// Handles opcode 5 (two's-complement integer addition)
// and opcode 6 (Vole floating-point addition).
class Add : public Instruction {
public:
    using Instruction::Instruction;
    void execute(Machine& m) override;
};
