/* The 16 slots at g_soundSlots (0x40 bytes each; Slot16_ResetAll sets them up) and the slot g_slotPickObject points
   to (at first slot 0): an index, a box around a point (min x, y, z then max x, y, z) and words not understood yet.
   atNNN: meaning not clear yet. */
#ifndef HG_SIM_DATA_SLOT16_H
#define HG_SIM_DATA_SLOT16_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"
#include "records9.h"

#define SLOT16_COUNT 16

typedef struct Slot16 {
    uint32_t index;         /* +0x0 */
    uint32_t at004, at008, at00c;
    uint32_t at010;         /* +0x10: -1 after a reset */
    uint32_t at014;
    uint32_t at018;         /* +0x18: 0 after a reset; 1 for the picked slot */
    HgWord box[6];          /* +0x1c: min x, y, z, max x, y, z */
    uint32_t at034, at038;
    uint32_t at03c;         /* +0x3c: -1 after a reset */
} Slot16;

typedef char Slot16_box_At[offsetof(Slot16, box) == 0x1c ? 1 : -1];
typedef char Slot16_Size[sizeof(Slot16) == 0x40 ? 1 : -1];

#define SLOT16(i) (&g_soundSlots[(i)])
#define SLOT16_PICKED ((Slot16 *)g_slotPickObject)

extern Slot16 g_soundSlots[16];  /* 16 0x40-byte slots and what follows them (was 0x101d0440) */
#endif
