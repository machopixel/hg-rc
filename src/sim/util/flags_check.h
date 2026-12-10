#ifndef HG_SIM_UTIL_FLAGS_CHECK_H
#define HG_SIM_UTIL_FLAGS_CHECK_H
#include <stdint.h>
#include "../ai/group_profile.h"
#include "../data/input.h"

/*
 * Checks n chord keys {pointer to a dword, mask, kind}: an entry of kind 1
 * needs (*pointer & mask) == 0, any other kind needs it non-zero. Returns 0 at the
 * first entry that fails, 1 when all pass.
 */
int __cdecl Flags_CheckList(int32_t n, const InputChordKey *entries);

#endif
