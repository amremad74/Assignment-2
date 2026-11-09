#include "Add.h"
#include "Machine.h"

#include <cmath>
#include <cstdint>
#include <limits>

namespace {

// Vole 8-bit floating-point format:
// bit 7: sign; bits 6..4: exponent (excess-4); bits 3..0: mantissa.
// Value = (+/-) mantissa * 2^(exponent - 4).
long double decodeVoleFloat(uint8_t bits) {
    const bool negative = (bits & 0x80) != 0;
    const int exponent = static_cast<int>((bits >> 4) & 0x07) - 4;
    const int mantissa = static_cast<int>(bits & 0x0F);

    long double value = std::ldexp(static_cast<long double>(mantissa), exponent);
    return negative ? -value : value;
}

// Encode to the closest representable Vole 8-bit floating-point value.
// Exhaustive search is small (only 256 encodings) and avoids fragile
// hand-written normalization and rounding edge cases.
uint8_t encodeVoleFloat(long double value) {
    uint8_t bestBits = 0;
    long double bestDifference = std::numeric_limits<long double>::infinity();

    for (int candidate = 0; candidate <= 0xFF; ++candidate) {
        const uint8_t bits = static_cast<uint8_t>(candidate);
        const long double represented = decodeVoleFloat(bits);
        const long double difference = std::fabs(represented - value);

        if (difference < bestDifference) {
            bestDifference = difference;
            bestBits = bits;
        }
    }

    return bestBits;
}

} // namespace

void Add::execute(Machine& m) {
    const uint8_t destination = regR();
    const uint8_t leftBits = m.readRegister(regS());
    const uint8_t rightBits = m.readRegister(regT());

    switch (opcode()) {
    case 0x5: { // 5RST: signed two's-complement addition
        const int left = static_cast<int>(static_cast<int8_t>(leftBits));
        const int right = static_cast<int>(static_cast<int8_t>(rightBits));
        const uint8_t result = static_cast<uint8_t>(left + right);
        m.writeRegister(destination, result);
        break;
    }

    case 0x6: { // 6RST: floating-point addition
        const long double left = decodeVoleFloat(leftBits);
        const long double right = decodeVoleFloat(rightBits);
        m.writeRegister(destination, encodeVoleFloat(left + right));
        break;
    }

    default:
        // The CPU/decoder should reject unsupported opcodes before execute().
        break;
    }
}
