#include "camera_mode.h"
#include "../data/matchstats.h"
#include "../data/gameconfig.h"
#include "res_collect.h"
#include "table_find.h"
#include "../world/cache_dump.h"
#include "../world/str_compare.h"
#include "crt_str.h"
#include "../crt/crt_f.h"
#include "../crt/crt_fmt.h"
#include "../crt/crt_str_2.h"
#include "../gear/heap_alloc.h"
#include "../world/bits_of.h"
#include "../crt/hg_winheap.h"
#include "../crt/crt_ch.h"
#include "crt_f.h"
#include "../crt/crt_f_2.h"
#include "resource_load.h"
#include "../data/files.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../crt/heap_alloc_3.h"
#include "../crt/str_compare.h"
#include "cache_dump.h"
#include "path_in.h"
static const char g_modeReadText[4] = "r";  /* "r" (was 0x1013b0dc) */

// FUNCTION: HGSIM 0x100461e8
void *__cdecl File_LoadWhole(const char *name, void *buffer)
{
    CrtStream *f = Crt_FOpen(name, g_modeReadText);     /* "r" */
    int32_t size;
    void *p;

    if (f == 0)
        return 0;
    Crt_FSeek(f, 0, 2);
    size = Crt_FTell(f);
    Crt_FSeek(f, 0, 0);
    if (buffer == 0)
        p = Hg_HeapAlloc(g_heapCurrent, 1, (uint32_t)size);
    else
        p = buffer;
    Crt_FRead(p, 1, (uint32_t)size, f);
    Crt_FClose(f);
    return p;
}

// FUNCTION: HGSIM 0x10046ac4
int32_t __cdecl File_ReadAll(const char *name, uint32_t *size, void **buffer, const uint32_t *alloc)
{
    /* The original passes no third argument: _open only reads it with O_CREAT (0x100), not set here. */
    int32_t h = (int32_t)Crt_Open((const void *)name, 0x8000, 0);

    if (h == -1)
        return -1;
    *size = (uint32_t)File_GetLength((uint32_t)h);
    if (alloc == 0)
        *buffer = Hg_HeapAlloc(g_heapCurrent, 1, *size);
    else {
        /* the original also reads *alloc and passes it as a second argument, which Heap_AllocRaw does not use */
        volatile uint32_t unused = *alloc;

        (void)unused;
        *buffer = Heap_AllocRaw(*size);
    }
    if (*buffer == 0) {
        Crt_Close((uint32_t)h);
        return -1;
    }
    if ((uint32_t)Crt_Read((uint32_t)h, (uint8_t *)*buffer, *size) != *size) {
        if (alloc == 0)
            Hg_HeapFree(g_heapCurrent, 1, *buffer);
        Crt_Close((uint32_t)h);
        return -1;
    }
    return h;
}

// FUNCTION: HGSIM 0x10046f7f
int __cdecl File_SaveRecord(const char *name, const void *data)
{
    int32_t h = (int32_t)Crt_Open((const void *)Path_InFolder(name), 0x8101, 0x80);

    if (h == -1)
        return -1;
    Crt_Write((uint32_t)h, (const uint8_t *)(data), 0x21c);       /* 1.2 (0x1003951f): its 0x21c-byte HGCAR record */
    Crt_Close((uint32_t)h);
    return 0;
}

// FUNCTION: HGSIM 0x10046fe5
int __cdecl Settings_Load(const char *name, uint8_t **out)
{
    uint32_t size;              /* [ebp-4] */
    void *buffer;               /* [ebp-0xc] */
    int32_t h;

    *out = Hg_HeapAlloc(g_heapCurrent, 9, 0x17);
    h = File_ReadAll(Path_InFolder(name), &size, &buffer, 0);
    if (h != -1)
        Mem_Move(*out, buffer, size);
    else if (*out == 0)
        return -1;
    Crt_Close((uint32_t)h);
    if (g_netActive != 0) {
        ((GameConfig *)*out)->damageLevel = 2;
        ((GameConfig *)*out)->at001 = 0;
    } else {
        ((GameConfig *)*out)->gravity = 0;
        ((GameConfig *)*out)->skyPhase = 0;
        ((GameConfig *)*out)->temperature = 0;
        ((GameConfig *)*out)->at009 = 1;
        ((GameConfig *)*out)->splashDamage = 1;
        ((GameConfig *)*out)->collisionDamage = 1;
        ((GameConfig *)*out)->heatTracking = 0;
    }
    return 1;
}
