#ifndef HG_SIM_UTIL_DATA_UNSCRAMBLE_H
#define HG_SIM_UTIL_DATA_UNSCRAMBLE_H
#include <stdint.h>
#include "../fx/data_unscramble.h"

/*
 * The inverse of Data_Scramble (same keys from `seed`): per byte, subtract the
 * second key, xor the first key, then subtract 0x6c if bit 0 is set.
 */
void __cdecl Data_Unscramble(uint8_t *buf, uint32_t count, uint32_t seed);

#endif
