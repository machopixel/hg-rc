/* The fade slots (g_keyedValues, 0x80 x 0x14 bytes): an object Fade_Start is fading out
   (its scene node), since when, its scale (16.0 at the start, lowered by the fade) and the routine to call when it
   is done. A freed slot gets g_debrisTable.entryBlank's five words. */
#ifndef HG_SIM_DATA_FADESLOT_H
#define HG_SIM_DATA_FADESLOT_H

#include <stdint.h>
#include "../util/access.h"
#include "records9.h"

#define FADE_SLOTS 0x80

typedef struct FadeSlot {
    uint32_t inUse;         /* +0x0 */
    NodePtr node;           /* +0x4: the scene node fading out */
    uint32_t start;         /* +0x8: g_simTime at the start */
    HgWord scale;           /* +0xc: a float */
    uint32_t done;          /* +0x10: the ObjectDone routine (RT_*), 0 none */
} FadeSlot;

/* A freed slot: 1.2 copies the blank's five dwords over the slot's 0x14 bytes. Field by field here, because the slot
   is larger with 8-byte pointers. (words: the blank, g_debrisTable.entryBlank) */
static inline void FadeSlot_SetBlank(FadeSlot *slot, const uint32_t *words)
{
    slot->inUse = words[0];
    slot->node = (NodePtr)(uintptr_t)words[1];
    slot->start = words[2];
    slot->scale.u32 = words[3];
    slot->done = words[4];
}

#define FADESLOT(i) (&g_keyedValues[(i)])

extern FadeSlot g_keyedValues[128];  /* 0x80 entries of 0x14 bytes (was 0x109f09e0) */
#endif
