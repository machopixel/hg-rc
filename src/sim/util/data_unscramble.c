#include "../fx/data_unscramble.h"
#include "../data/renderstate.h"
#include "../data/records9.h"
#include "data_unscramble.h"

// FUNCTION: HGSIM 0x1003c860
void __cdecl Data_Unscramble(uint8_t *buf, uint32_t count, uint32_t seed)
{
    uint8_t k1 = (uint8_t)(seed * 0x29);
    uint8_t k2 = (uint8_t)(seed / 0x46 + 0x35);
    uint8_t n = (uint8_t)(seed % 0x46);

    while (count-- != 0) {
        uint8_t b = *buf;

        b = (uint8_t)(b - k2);
        b ^= k1;
        if (b & 1)
            b = (uint8_t)(b - 0x6c);
        *buf++ = b;
        k1 = (uint8_t)(k1 + 0x29);
        n = (uint8_t)(n + 1);
        if (n == 0x46) {
            n = 0;
            k2 = (uint8_t)(k2 + 1);
        }
    }
}
