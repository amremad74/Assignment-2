#include "Load.h"
#include "Machine.h"

void Load::execute(Machine& m) {
    const uint8_t destination = regR();
    const uint8_t addressOrValue = operandXY();

    switch (opcode()) {
    case 0x1: // 1RXY: R <- memory[XY]
        m.writeRegister(destination, m.readMemory(addressOrValue));
        break;

    case 0x2: // 2RXY: R <- XY
        m.writeRegister(destination, addressOrValue);
        break;

    default:
        // The CPU/decoder should reject unsupported opcodes before execute().
        break;
    }
}
