MEMBER 4 - INSTRUCTION IMPLEMENTATION
=====================================

Files
-----
Instructions/Load.h, Load.cpp
    Opcode 1: load register from memory.
    Opcode 2: load immediate value into register.

Instructions/Store.h, Store.cpp
    Opcode 3: store register value into memory.
    Address FF is memory-mapped to the screen and calls Machine::writeScreen.

Instructions/Add.h, Add.cpp
    Opcode 5: two's-complement integer addition.
    Opcode 6: Vole 8-bit floating-point addition.

Instructions/Move.h, Move.cpp
    Opcode 4: copy one register into another.

Instructions/Logic.h, Logic.cpp
    Opcode 7: OR; opcode 8: AND; opcode 9: XOR.

Instructions/Rotate.h, Rotate.cpp
    Opcode A: circular rotate right.

Instructions/Jump.h, Jump.cpp
    Opcode B: jump to XY if register R equals register 0.

Instructions/Stop.h, Stop.cpp
    Opcode C000: stop execution.

Required interfaces
--------------------
These files expect the following project headers:

1) Instruction.h
   - Constructor: Instruction(uint16_t)
   - Virtual function: execute(Machine&)
   - Accessors: opcode(), regR(), regS(), regT(), operandXY()
   - Protected member: word

2) Machine.h
   - readRegister(uint8_t)
   - writeRegister(uint8_t, uint8_t)
   - readMemory(uint8_t)
   - writeMemory(uint8_t, uint8_t)
   - writeScreen(uint8_t)
   - setPC(uint8_t)
   - stop()

The supplied Machine.h and Instruction.h in the conversation match these
method names. Keep the headers in the include path when compiling.

IMPORTANT INTEGRATION NOTES
---------------------------
- The CPU/decoder must create the right class for each opcode:
    1 or 2 -> Load
    3      -> Store
    4      -> Move
    5 or 6 -> Add
    7, 8, 9 -> Logic
    A      -> Rotate
    B      -> Jump
    C      -> Stop

- The CPU must increment PC by the instruction length (two bytes) during
  normal sequential execution. For a taken Jump, setPC(XY) overrides that
  next address. Coordinate the exact PC update order with the CPU teammate.
- The CPU/loader must validate instruction formats. In particular:
    C must be exactly C000; opcode A requires the middle nibble to be 0;
    opcode 4 requires the second nibble to be 0; opcode B and opcodes 5-9
    use their specified register fields.
- Address FF is reserved for screen output when executing opcode 3.
- This package does not include Machine.cpp, CPU.cpp, the loader, GUI, or main.

Compile example (from project root; add your Machine.cpp and other project
source files as appropriate):
    g++ -std=c++17 -I. -IInstructions -c Instructions/*.cpp

Floating-point note
-------------------
The assignment's machine-language table describes the 8-bit floating-point
operation but does not spell out rounding behavior. Add.cpp uses the common
Vole layout (1 sign bit, 3-bit excess-4 exponent, 4-bit mantissa) and chooses
the closest representable result by exhaustive search. Confirm this
representation and rounding convention with your instructor/team before
final submission.

All instruction classes inherit the uint16_t constructor from Instruction.
The CPU/decoder can construct an instruction as, for example:
    Load instruction(word);
    instruction.execute(machine);

Do not instantiate the abstract Instruction class directly.
