#include "Jump.h"
#include "Machine.h"

void Jump::execute(Machine& m) {
    if (opcode() != 0xB)
        return;

    
    if (m.readRegister(regR()) == m.readRegister(0))
        m.setPC(operandXY());
}
