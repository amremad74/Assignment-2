#include "Store.h"
#include "Machine.h"

void Store::execute(Machine& m) {
    if (opcode != 0x3)
        return;

    const uint8_t value = m.Get_Register().read(n2);
    const uint8_t address = (n3<<4)|n4;

    if (address == 0xFF)
        m.Get_Screen().display(value);
    else
        m.Get_Memory().write(address, value);
}
