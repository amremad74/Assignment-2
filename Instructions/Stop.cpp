#include "Stop.h"
#include "Machine.h"

void Stop::execute(Machine& m) {
    if (opcode() == 0xC && (word & 0x0FFF) == 0x000)
        m.stop();
}
