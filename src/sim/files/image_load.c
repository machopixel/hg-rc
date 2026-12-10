#include "../ai/image_load.h"
#include "../data/animslot.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "../hud/cache_load.h"
#include "../data/strings9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "cache_load.h"
#include "image_load.h"
static const char g_dumpFmtSKIP[12] = "++++SKIP";  /* ++++SKIP (was 0x10131948) */

/* The cache loader (thunk 0x10003413): (file name, constant, 0) -> data or NULL. */
#define LOAD_CACHED(name, arg) Cache_Load((char *)((name)), (char *)((arg)), (uint32_t *)(0))

// FUNCTION: HGSIM 0x1001b705
int __cdecl Image_LoadIntoSlot(const char *name, void *obj)
{
    AnimSlot *slot = obj;
    uint8_t *image, *p;
    int i;

    if (obj == 0 || name == 0)
        return 1;
    Str_Copy(slot->name, name);
    image = (uint8_t *)LOAD_CACHED(slot->name, ((uint8_t *)g_dumpFmt3DI));
    slot->image = image;
    if (image == 0)
        return 1;
    slot->header = (AnimHeader *)(void *)image;
    p = image + (uint32_t)sizeof(AnimHeader);
    for (i = 0; i < slot->header->tracks.s32; i++) {
        AnimTrack *track = &slot->tracks[i];

        if (Str_Length((const char *)p) < 8)
            Str_Copy((char *)p, (const char *)((uint8_t *)g_dumpFmtSKIP));
        track->bone = p;
        p += 0x20;
        track->posKeys = p;
        p = p + ((uint32_t)ANIM_KEYS_COUNT(track->posKeys) << 4) + 4;
        track->rotKeys = p;
        p = p + (uint32_t)ANIM_KEYS_COUNT(track->rotKeys) * 0x14u + 4;
    }
    slot->events = p;
    slot->loaded = 1;
    g_modelsLoaded = g_modelsLoaded + 1;
    return 0;
}

// FUNCTION: HGSIM 0x1001b880
void *__cdecl Image_Load(const char *name)
{
    AnimSlot *slot = 0;
    int i;

    for (i = 0; i < 0x80 && slot == 0; i++) {
        if (ANIM_SLOT_AT(i)->loaded == 0)
            slot = ANIM_SLOT_AT(i);
    }
    if (slot != 0 && Image_LoadIntoSlot(name, slot) == 0)
        return slot;
    return 0;
}
