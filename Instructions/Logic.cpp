#include "Logic.h"
#include "Machine.h"

void Logic::execute(Machine& m) {
    const uint8_t left = m.readRegister(regS());
    const uint8_t right = m.readRegister(regT());
    uint8_t result = 0;

    switch (opcode()) {
    case 0x7:
        result = static_cast<uint8_t>(left | right);
        break;
    case 0x8:
        result = static_cast<uint8_t>(left & right);
        break;
    case 0x9:
        result = static_cast<uint8_t>(left ^ right);
        break;
    default:
        return;
    }

    m.writeRegister(regR(), result);
}
