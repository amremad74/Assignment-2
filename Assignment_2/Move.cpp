#include "Move.h"
#include "Machine.h"

void Move::execute(Machine& m) {
    if ( opcode!= 0x4)
        return;

    const uint8_t source = n3;
    const uint8_t destination = n4;
    m.Get_Register().write(destination, m.Get_Register().read(source));
}
