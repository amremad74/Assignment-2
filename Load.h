#pragma once
#include "Instruction.h"

// Handles opcode 1 (load from memory) and opcode 2 (load immediate).
class Load : public Instruction {
public:
    using Instruction::Instruction;
    void execute(Machine& m) override;
};
