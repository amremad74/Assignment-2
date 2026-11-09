#pragma once
#include "Instruction.h"

// Handles opcodes 7 (OR), 8 (AND), and 9 (XOR).
class Logic : public Instruction {
public:
    using Instruction::Instruction;
    void execute(Machine& m) override;
};
