#include "group_add.h"
#include "../data/formation.h"
#include "ai_fp.h"
#include "../world/str_compare.h"
#include "../data/worldconst.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"

// FUNCTION: HGSIM 0x100daea4
int __cdecl Group_AddRecord(const void *src)
{
    const FormationChunk *chunk = (const FormationChunk *)src;
    uint32_t count = (chunk->size - 0x18u) / 12u;
    Formation *rec;
    int i;

    if (g_groupBook.count >= 0x20 || (int32_t)count > 8)
        return 0;
    rec = FORM_PROFILE(g_groupBook.count);
    g_groupBook.count = (int32_t)(u32a)(((u32a)g_groupBook.count) + 1);
    Str_CopyN(rec->name, chunk->name, 0x10);
    for (i = 0; i < (int32_t)count; i++) {
        rec->x[i].f32 = (float)chunk->points[i].x;
        rec->z[i].f32 = (float)chunk->points[i].z;
        rec->heading[i].f32 = (float)((double)chunk->points[i].heading * (double)g_worldOneOver65536);
    }
    rec->count = (int32_t)count;
    return 1;
}
