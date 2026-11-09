#pragma once
#include "Instruction.h"

// Handles opcode 3, including the memory-mapped screen at address FF.
class Store : public Instruction {
public:
    using Instruction::Instruction;
    void execute(Machine& m) override;
};
