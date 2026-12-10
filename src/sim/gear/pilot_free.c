#include "light_shade.h"
#include "../data/design.h"
#include "../util/access.h"
#include "../hud/render_submit.h"
#include "../render/mat3_mul.h"
#include "../world/node_find.h"
#include "../debug/screenshot_code.h"
#include "../world/str_compare.h"
#include "../files/crt_f.h"
#include "../render/sky_load.h"
#include "../libm/hg_math.h"
#include "../crt/hg_winheap.h"
#include "../world/bits_of.h"
#include "../render/render_clip_2.h"
#include "../render/archive_item.h"
#include "../data/pof.h"
#include "../data/pool.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../crt/str_compare.h"

#define W10_HEAPFREE(block) \
    Hg_HeapFree(g_heapCurrent, 1, (void *)(uintptr_t)(block))

#define W10_HEAPALLOC(size) \
    Hg_HeapAlloc(g_heapCurrent, 1, (uint32_t)(size))

/* The original allocates on [0x1017b910] when it is set and puts [0x1017b900] back afterwards. */
static void *W10_ModelAlloc(uint32_t size)
{
    void *p;

    if (g_heapModels != 0)
        g_heapCurrent = g_heapModels;
    p = W10_HEAPALLOC(size);
    g_heapCurrent = g_heapDefault;
    return p;
}

// FUNCTION: HGSIM 0x10059a34
DesignRecord *__cdecl Model_Rebuild(const uint8_t *buf, uint32_t size)
{
    DesignRecord *obj;
    DesignRecord *d;
    uint32_t off = 0, word;
    int32_t i;

    if (buf == 0)
        return 0;
    obj = W10_ModelAlloc(sizeof(DesignRecord));
    d = obj;
    Mem_Move(&word, buf + off, 4);
    if (word != 0) {
        if (g_heapModels != 0)
            g_heapCurrent = g_heapModels;
        W10_HEAPFREE(obj);
        g_heapCurrent = g_heapDefault;
        return 0;
    }
    Mem_Move(obj->head, buf + off, sizeof(obj->head));                           /* the file's 0x84-byte head */
    Mem_Move(&obj->itemCount, buf + off + sizeof(obj->head), sizeof(obj->itemCount));   /* then its item count */
    off += (uint32_t)(sizeof(obj->head) + sizeof(obj->itemCount));
    if (d->itemCount != 0) {
        d->items = (DesignItem *)W10_ModelAlloc((uint32_t)d->itemCount * (uint32_t)sizeof(DesignItem));
        /* the parser: each file item's fields into the in-memory
           item, its item numbers into pointers: items + n, the item 1.2 computes as items + n * 0x438 */
        for (i = 0; i < d->itemCount; i++) {
            const uint8_t *f = buf + off + (uint32_t)i * sizeof(DesignItemFile);
            DesignItem *it = &d->items[i];
            uint32_t parent, child;

            Mem_Move(&it->at000, f, offsetof(DesignItemFile, parent));   /* at000 .. name2 */
            Mem_Move(it->name3, f + offsetof(DesignItemFile, name3), sizeof it->name3);
            Mem_Move(it->models, f + offsetof(DesignItemFile, tail), sizeof ((const DesignItemFile *)0)->tail);
            Mem_Move(&parent, f + offsetof(DesignItemFile, parent), 4);
            Mem_Move(&child, f + offsetof(DesignItemFile, child), 4);
            it->mapped.u32 = Screenshot_CodeMap(it->code);
            it->child = child != 0 ? d->items + child : 0;
            it->parent = parent != 0 ? d->items + parent : 0;
        }
        off += (uint32_t)d->itemCount * (uint32_t)sizeof(DesignItemFile);
    }
    Mem_Move(&word, buf + off, 4);
    if (word != 1 && word != 2) {
        W10_HEAPFREE(d->items);
        W10_HEAPFREE(obj);
        return 0;
    }
    Mem_Move(&d->tail, buf + off, sizeof(DesignTail));
    off += sizeof(DesignTail);
    if (d->tail.partCount != 0) {
        d->parts = (DesignPart *)W10_ModelAlloc((uint32_t)d->tail.partCount * (uint32_t)sizeof(DesignPart));
        Mem_Move(d->parts, buf + off, (uint32_t)d->tail.partCount * (uint32_t)sizeof(DesignPart));
        off += (uint32_t)d->tail.partCount * (uint32_t)sizeof(DesignPart);
    }
    if (off == size) {
        d->extraSize = 0;
        d->extra = 0;
        return obj;
    }
    Mem_Move(&d->extraSize, buf + off, 4);
    off += 4;
    d->extra = (uint8_t *)W10_ModelAlloc(d->extraSize);
    Mem_Move(d->extra, buf + off, d->extraSize);
    return obj;
}
