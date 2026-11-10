#include "Jump.h"
#include "Machine.h"

void Jump::execute(Machine& m) {
    if (opcode != 0xB)
        return;

    
    if (m.Get_Register().read(n2) == m.Get_Register().read(0))
        m.Set_PC((n3<<4)|n4);
}
