/* An animation value table loaded from an "ANFLOBJICID" record file (Anim_LoadTable, gear/anim_load.c; 0x14 bytes,
   one per slot of g_animRecords). */
#ifndef HG_SIM_DATA_ANIMVALUES_H
#define HG_SIM_DATA_ANIMVALUES_H

#include <stdint.h>
#include "../util/access.h"

typedef struct AnimValues {
    uint32_t noName;        /* +0x0: 1 when loaded for a name whose first word is -1 */
    uint32_t count;         /* +0x4: values */
    uint32_t kind;          /* +0x8: below 3 integers, else 16.16 fixed point (both turned to floats at load) */
    uint8_t *values;        /* +0xc: the floats, in the loaded file */
    uint8_t *rest;          /* +0x10: the file's data after the tables */
} AnimValues;

#if UINTPTR_MAX == 0xffffffffu
typedef char AnimValues_Size[sizeof(AnimValues) == 0x14 ? 1 : -1];
#endif


#endif
