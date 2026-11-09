//
// Created by asus on 11/9/2026.
//
#include<iostream>
#include<cstdint>
#include<memory>
#ifndef ASSIGNMENT_2_INSTRUCTION_H
#define ASSIGNMENT_2_INSTRUCTION_H

#endif //ASSIGNMENT_2_INSTRUCTION_H
class Machine;

class Instruction {
    protected:
    uint16_t word=0;
    uint8_t opcode=0,n2=0,n3=0,n4=0;
    uint8_t xy() const {
        return (n3 << 4) | n4;
    }

public:
    virtual ~Instruction() = default;
    void fetch(Machine& m);
    void decode();
    virtual bool validate() const {
        return true;
    }
    virtual void execute(Machine& m)=0;
};
std::unique_ptr<Instruction> createInstruction(uint8_t opcode);