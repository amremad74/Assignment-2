#include "Load.h"
#include "Machine.h"

void Load::execute(Machine& m) {
    const uint8_t destination = regR();
    const uint8_t addressOrValue = operandXY();

    switch (opcode()) {
    case 0x1:
        m.writeRegister(destination, m.readMemory(addressOrValue));
        break;

    case 0x2:
        m.writeRegister(destination, addressOrValue);
        break;

    default:
        break;
    }
}
