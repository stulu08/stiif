#pragma once
#include "core.h"
#include "pixel.h"

namespace stiif {
    inline constexpr float16_t convert8BitFloatTo16Bit(float8_t f8) {
        // Extract components of the 8-bit float
        float8_t sign = (f8 >> 7) & 0x1;
        float8_t exp8 = (f8 >> 4) & 0x7; // 3-bit exponent
        float8_t mant8 = f8 & 0xF;       // 4-bit mantissa

        // Special case: zero
        if (exp8 == 0 && mant8 == 0) {
            return sign << 15; // Just the sign bit shifted into the MSB
        }

        // Convert to 16-bit components
        float16_t sign16 = sign;
        float16_t exp16 = 0;
        float16_t mant16 = 0;

        if (exp8 == 0) {
            // Subnormal number
            exp16 = 0;
            mant16 = mant8 << 6; // Shift mantissa from 4 to 10 bits (4 + (10 - 4))
        }
        else if (exp8 == 7) {
            // Infinite or NaN
            exp16 = 0x1F; // All bits set
            mant16 = mant8 ? (mant8 << 6) : 0; // Preserve NaN payload
        }
        else {
            // Normalized number
            int exp = exp8 - 3 + 15; // Adjust exponent bias from 3 to 15
            exp16 = exp & 0x1F;      // Keep only 5 bits
            mant16 = mant8 << 6;     // Shift mantissa from 4 to 10 bits
        }

        // Combine components into a 16-bit float
        float16_t f16 = (sign16 << 15) | (exp16 << 10) | mant16;
        return f16;
    }
}