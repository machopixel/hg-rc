#include "../world/model_level.h"
#include "access.h"
#include "../data/texts.h"
#include "mem_find.h"
static const char g_waveDataTag[8] = "data";

// FUNCTION: HGSIM 0x1000e060
void __cdecl Mem_FindMarker(const uint8_t **cursor, int *count)
{
    const uint8_t *p = *cursor;
    uint32_t value = 0;
    int i;

    for (i = 0; i < *count; i++) {
        if (U32(p, 0) == (*(const u32a *)g_waveDataTag)) {
            p += 4;
            value = U32(p, 0);
            p += 4;
            break;
        }
        p++;
    }
    *cursor = p;
    *count = (int)value;
}
