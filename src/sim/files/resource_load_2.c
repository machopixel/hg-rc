#include "../data/loadentry.h"
#include "../gfx/resource_load.h"
#include "../hud/ai_choose.h"
#include "res_collect.h"
#include "../crt/hg_winheap.h"
#include "resource_load.h"
#include "../data/netconst.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "lang_key.h"
#include "resource_load_2.h"

/* Releases a loaded record: with HeapFree when the key word is -1, else through Name_Release (name at key + 2). */
static void Release(const int16_t *key, void *data, const char *table)
{
    if (key[0] == -1)
        Hg_HeapFree(g_heapCurrent, 1, data);
    else
        Name_Release((const uint32_t *)(key + 1), table);
}

// FUNCTION: HGSIM 0x100462c0
int __cdecl Resource_LoadFloats(const int16_t *key, float *a, float *b, float *c, float *d, float *e, float *f, float *g)
{
    uint32_t out;
    int32_t *data = Resource_Load((int16_t *)(key), FILE_EXT(FX_MGI), (const char *)FILE_EXT(FX_MGI_12), 7, &out, (const uint32_t *)(0));

    if (data == 0)
        return 0;
    *a = (float)data[0];
    *b = (float)data[1];
    *c = (float)data[2];
    *d = (float)data[3];
    *e = (float)data[4];
    *f = (float)((double)data[5] * (double)g_netOneOver65536B);
    *g = (float)data[6];
    Release(key, data, FILE_EXT(FX_MGI));
    return 1;
}

// FUNCTION: HGSIM 0x100466b6
int __cdecl Resource_LoadInts(const int16_t *key)
{
    uint32_t out;
    uint32_t *data = Resource_Load((int16_t *)(key), FILE_EXT(FX_HDI), (const char *)FILE_EXT(FX_HDI_12), 6, &out, (const uint32_t *)(0));
    uint32_t *p;
    int32_t v[4];
    int i, j;

    if (data == 0)
        return 0;
    p = data + 10;  /* the first five pairs of dwords are not used */
    for (i = 0; i < 3; i++)
        ((u32a *)g_loadWords)[i] = *p++;
    for (i = 0; i < 15; i++) {
        v[0] = (int32_t)*p++;
        v[1] = (int32_t)*p++;
        v[2] = (int32_t)*p++;
        v[3] = (int32_t)*p++;
        if (v[0] < 0 || v[0] > 100 || v[1] < 0 || v[1] > 100 || v[2] < 0 || v[2] > 100 || v[3] < 0 || v[3] > 100)
            v[0] = v[1] = v[2] = v[3] = 0;
        for (j = 0; j < 8; j++) {
            LoadEntry *at = &g_loadEntries[j * 16 + i];

            at->v[0] = v[0];
            at->v[1] = v[1];
            at->v[2] = v[2];
            at->v[3] = v[3];
        }
    }
    Release(key, data, FILE_EXT(FX_HDI));
    return 1;
}

/* a cockpit rectangle in the CPIT resource (from +0x28): signed x, y, width, height */
typedef struct CpitRect {
    int16_t x, y, width, height;
} CpitRect;
typedef char CpitRect_Size[sizeof(CpitRect) == 8 ? 1 : -1];

