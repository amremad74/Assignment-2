#include "Move.h"
#include "Machine.h"

void Move::execute(Machine& m) {
    if (opcode() != 0x4)
        return;

    const uint8_t source = regS();
    const uint8_t destination = regT();
    m.writeRegister(destination, m.readRegister(source));
}
