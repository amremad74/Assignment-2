#include "Rotate.h"
#include "Machine.h"

void Rotate::execute(Machine& m) {
    if (opcode() != 0xA)
        return;

    const uint8_t registerIndex = regR();
    const uint8_t count = regT(); // A R 0 X: rotate right X times
    uint8_t value = m.readRegister(registerIndex);

    for (uint8_t i = 0; i < count; ++i) {
        const uint8_t leastSignificantBit = static_cast<uint8_t>(value & 0x01);
        value = static_cast<uint8_t>(value >> 1);
        if (leastSignificantBit)
            value = static_cast<uint8_t>(value | 0x80);
    }

    m.writeRegister(registerIndex, value);
}
