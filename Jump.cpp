#include "Jump.h"
#include "Machine.h"

void Jump::execute(Machine& m) {
    if (opcode() != 0xB)
        return;

    // B RXY: if register R equals register 0, jump to address XY.
    if (m.readRegister(regR()) == m.readRegister(0))
        m.setPC(operandXY());
}
