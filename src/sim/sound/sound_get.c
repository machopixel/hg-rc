#include "../files/table_find.h"
#include "../misc/fns_1004.h"
#include "../util/access.h"
#include "../data/state9.h"
#include "sound_get.h"

// FUNCTION: HGSIM 0x10019d8c
uint32_t __cdecl Sound_GetCurrentPair(void)
{
    return g_soundPairs.next;
}
