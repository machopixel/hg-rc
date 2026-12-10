/* The attach items (g_listItems, 64 of 0x34 bytes): markers hung on a unit (kind 1), a scene object's node (kind 2) or
   nothing (kind 6), each with its own scene node (made by Node_LaunchAll).
   Attach_Take hands out a free one (g_attachList.indexes / g_attachList.current) and links it on g_attachList.first / g_attachList.last;
   Attach_Free gives it back. Layout unchanged and checked below. */
#ifndef HG_SIM_DATA_ATTACH_H
#define HG_SIM_DATA_ATTACH_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

typedef struct AttachItem {
    uint32_t index;             /* +0x0: its own index (Attach_Add returns it) */
    uint32_t kind;              /* +0x4: 1, 2 or 6; 0 free */
    void *source;            /* +0x8: kind 1 a unit, kind 2 a record whose +0x3c is a node */
    struct AttachItem *prev;    /* +0xc: the list of g_attachList.first / g_attachList.last */
    struct AttachItem *next;    /* +0x10 */
    uint32_t pos[3];            /* +0x14: x, y, z (float bits) */
    uint32_t value20;           /* +0x20: Attach_Set's fourth value */
    uint32_t value24;           /* +0x24: Attach_Set's fifth value */
    uint32_t value28;           /* +0x28 */
    uint32_t range;             /* +0x2c: float bits (1000.0, 2000.0, 1.0) */
    NodePtr node;               /* +0x30: its scene node (its model at SceneNode.object) */
} AttachItem;
#if UINTPTR_MAX == 0xffffffffu
#endif

#endif
