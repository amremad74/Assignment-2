#include "Add.h"
#include "Machine.h"

#include <cmath>
#include <cstdint>
#include <limits>

namespace {

long double decodeVoleFloat(uint8_t bits) {
    const bool negative = (bits & 0x80) != 0;
    const int exponent = static_cast<int>((bits >> 4) & 0x07) - 4;
    const int mantissa = static_cast<int>(bits & 0x0F);

    long double value = std::ldexp(static_cast<long double>(mantissa), exponent);
    return negative ? -value : value;
}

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

} 

void Add::execute(Machine& m) {
    const uint8_t destination = n2;
    const uint8_t leftBits = m.Get_Register().read(n3);
    const uint8_t rightBits = m.Get_Register().read(n4);

    switch (opcode) {
    case 0x5: {
        const int left = static_cast<int>(static_cast<int8_t>(leftBits));
        const int right = static_cast<int>(static_cast<int8_t>(rightBits));
        const uint8_t result = static_cast<uint8_t>(left + right);
        m.Get_Register().write(destination, result);
        break;
    }

    case 0x6: { 
        const long double left = decodeVoleFloat(leftBits);
        const long double right = decodeVoleFloat(rightBits);
        m.Get_Register().write(destination, encodeVoleFloat(left + right));
        break;
    }

    default:
        break;
    }
}
