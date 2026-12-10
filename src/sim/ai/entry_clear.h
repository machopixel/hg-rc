#ifndef HG_SIM_AI_ENTRY_CLEAR_H
#define HG_SIM_AI_ENTRY_CLEAR_H
#include "../sound/mono_clear.h"
#include "../world/grid_floor.h"
#include "../world/mono_clear.h"
#include <stdint.h>
#include "../debug/mono_clear.h"

/* Clears 0x3524 bytes at g_entries (the entry table counted by [g_entries]); returns 1. */
int __cdecl Entry_ClearTable(void);

#endif
