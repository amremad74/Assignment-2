#include "Move.h"
#include "Machine.h"

void Move::execute(Machine& m) {
    if (opcode() != 0x4)
        return;

    // 40RS: copy register R (the S nibble in the encoded word)
    // into register S (the T nibble in the encoded word).
    const uint8_t source = regS();
    const uint8_t destination = regT();
    m.writeRegister(destination, m.readRegister(source));
}
