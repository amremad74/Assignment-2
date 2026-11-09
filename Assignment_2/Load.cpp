#include "Load.h"
#include "Machine.h"

void Load::execute(Machine& m) {
    const uint8_t destination = n2;
    const uint8_t addressOrValue = (n3<<4)|n4;

    switch (opcode) {
    case 0x1:
        m.Get_Register().write(destination, m.Get_Memory().read(addressOrValue));
        break;

    case 0x2:
        m.Get_Register().write(destination, addressOrValue);
        break;

    default:
        break;
    }
}
