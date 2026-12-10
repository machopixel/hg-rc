#include "../files/camera_mode.h"
#include "../data/animvalues.h"
#include "../files/res_collect.h"
#include "../files/table_find.h"
#include "../world/cache_dump.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_f.h"
#include "../crt/crt_fmt.h"
#include "../crt/crt_str_2.h"
#include "heap_alloc.h"
#include "../world/bits_of.h"
#include "../crt/hg_winheap.h"
#include "../crt/crt_ch.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../files/resource_load.h"
#include "../data/files.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/records10.h"
#include "../crt/heap_alloc_3.h"
#include "anim_load.h"
#include "../sound/sound_get.h"

// FUNCTION: HGSIM 0x100463bf
int __cdecl Anim_LoadRecords(const void *name)
{
    uint32_t ids[32];       /* [ebp-0x80]: the original has room for 32 */
    uint32_t loaded;        /* [ebp-0x84], written by 0x100b8d6c */
    uint8_t *data;
    uint32_t count, nvals, off;
    uint32_t base;
    int32_t i, k;

    data = Resource_Load((int16_t *)(name), FILE_EXT(FX_X3DI), (const char *)FILE_EXT(FX_X3DI_12), 3, &loaded,
                             (const uint32_t *)(((const char *)((uint8_t *)g_chunkTags + 0x18))));        /* "ANFLOBJICID" */
    if (data == 0)
        return 0;
    count = ((const u32a *)(const void *)data)[0];    /* the X3DI head: record count, values per record */
    nvals = ((const u32a *)(const void *)data)[1];
    off = 8;
    base = Sound_GetCurrentPair();
    for (i = 0; i < (int32_t)count; i++) {
        int32_t id = S32(data, off);
        uint32_t kind;
        uint8_t *vals;

        off += 4;
        kind = U32(data, off);
        off += 4;
        if (id >= 0x20)
            return 0;
        id = (int32_t)((uint32_t)id + base);
        if (id >= 0x320)
            return 0;
        vals = data + off;
        off += nvals * 4;
        g_animRecords[id] = (AnimValues *)Heap_AllocRaw(sizeof(AnimValues));
        if (g_animRecords[id] == 0)
            return 0;
        if (nvals != 0)
            for (k = 0; k < (int32_t)nvals; k++) {
                if ((int32_t)kind < 3)
                    ((HgWord *)(void *)vals)[k].f32 = (float)((HgWord *)(void *)vals)[k].s32;
                else
                    ((HgWord *)(void *)vals)[k].f32 = (float)((double)((HgWord *)(void *)vals)[k].s32 * (double)g_netOneOver65536B);
            }
        g_animRecords[id]->values = vals;
        g_animRecords[id]->kind = kind;
        g_animRecords[id]->count = nvals;
        g_animRecords[id]->noName = S16(name, 0) == -1;
        ids[i] = (uint32_t)id;
    }
    for (i = 0; i < (int32_t)count; i++)
        g_animRecords[ids[i]]->rest = data + off;
    return 1;
}
