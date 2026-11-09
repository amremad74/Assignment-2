#include "Store.h"
#include "Machine.h"

void Store::execute(Machine& m) {
    if (opcode() != 0x3)
        return;

    const uint8_t value = m.readRegister(regR());
    const uint8_t address = operandXY();

    if (address == 0xFF)
        m.writeScreen(value);
    else
        m.writeMemory(address, value);
}
