/* The integer table Resource_LoadInts fills from the HDI resource (g_loadEntries): 8 rows of 16 entries (row * 16 + i),
   of which entries 0..14 are written; four values (0..100) and a word nothing writes. Write-only in 1.2 and in the port
   (no reader found; part 3 item). 1.2 0x10038dcb .. 0x10038e16. */
#ifndef HG_SIM_DATA_LOADENTRY_H
#define HG_SIM_DATA_LOADENTRY_H

#include <stdint.h>

typedef struct LoadEntry {
    int32_t v[4];
    uint32_t unused;
} LoadEntry;

typedef char LoadEntry_Size[sizeof(LoadEntry) == 0x14 ? 1 : -1];

#endif
