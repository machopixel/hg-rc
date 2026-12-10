#ifndef HG_SIM_UTIL_WORD_CLEAR_H
#define HG_SIM_UTIL_WORD_CLEAR_H
#include <stdint.h>
#include "../misc/group_for.h"

/* An action-kind routine: returns 0 (never). (1.2 returned the unit pointer with its low 16 bits cleared;
   Unit_RunActions keeps only the word.) The arguments are not used. */
uint16_t __cdecl Word_ClearLow(const void *obj, uint16_t unused1, uint16_t unused2);

#endif
