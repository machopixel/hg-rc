/* A weapon slot left behind (0x698 bytes, Part_FindOrAdd): the slot and its link records as they were, the mount
   node's position, and the list links. The list is g_partList.list (newest) .. g_partList.first (oldest);
   Gear_LoadSlotImage mounts it on a gear again. atNNN: meaning not clear yet. */
#ifndef HG_SIM_DATA_SLOTIMAGE_H
#define HG_SIM_DATA_SLOTIMAGE_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"
#include "unitparts.h"
#include "gearparts.h"

#define SLOTIMAGE_LINKS 0x25

typedef struct SlotImage {
    NodePtr key;                        /* +0x0: the mount node */
    NodePtr node;                       /* +0x4: the key's first child (Gear_LoadSlotImage's mount node) */
    NodePtr value;                      /* +0x8: the mount node's parent */
    WeaponSlot slot;                    /* +0xc */
    GearLink links[SLOTIMAGE_LINKS];    /* +0x134: the slot's link records, in order */
    uint8_t at668[0x18];
    HgWord pos[3];                      /* +0x680: the mount node's position */
    uint32_t animKind;                  /* +0x68c */
    struct SlotImage *next;             /* +0x690: towards g_partList.first */
    struct SlotImage *prev;             /* +0x694: towards g_partList.list */
} SlotImage;



#endif
