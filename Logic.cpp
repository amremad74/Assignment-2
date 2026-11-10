#include "Logic.h"
#include "Machine.h"

void Logic::execute(Machine& m) {
    const uint8_t left = m.Get_Register().read(n3);
    const uint8_t right = m.Get_Register().read(n4);
    uint8_t result = 0;

    switch (opcode) {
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

    m.Get_Register().write(n2, result);
}
