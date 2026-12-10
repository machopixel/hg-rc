#include "pair_clear.h"
#include "access.h"

/* Low 32 bits of (value << 16) / divisor as the original's cdq/shld/idiv gives them (divisor > 0). */
static int32_t DivShifted16(int32_t value, uint32_t divisor)
{
    uint32_t magnitude = value < 0 ? 0u - (uint32_t)value : (uint32_t)value;
    uint64_t numerator = (uint64_t)magnitude << 16;
    uint64_t remainder = 0, quotient = 0;
    int bit;

    for (bit = 47; bit >= 0; bit--) {
        remainder = (remainder << 1) | ((numerator >> bit) & 1);
        if (remainder >= divisor) {
            remainder -= divisor;
            quotient |= (uint64_t)1 << bit;
        }
    }
    return value < 0 ? (int32_t)(0u - (uint32_t)quotient) : (int32_t)(uint32_t)quotient;
}

