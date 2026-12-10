/* A part record of a gear design (0x6c bytes; the design's +0xc8 points to `parts` of them): read by Gear_BuildDesign
   and its old-format twin (gear_build.c). Layout checked below. */
#ifndef HG_SIM_DATA_DESIGNPART_H
#define HG_SIM_DATA_DESIGNPART_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

typedef struct HG_MAY_ALIAS DesignPart {
    int32_t kind;               /* +0x0: 2 chassis, 3 cockpit, ... */
    int32_t sub;                /* +0x4: the sub-kind */
    int32_t size;               /* +0x8 */
    int32_t value;              /* +0xc */
    HgWord count;               /* +0x10: the number of words (its low half is copied as a word) */
    int32_t words[20];          /* +0x14 */
    int32_t at064;              /* +0x64: a colour / the sensors */
    int32_t at068;              /* +0x68: a second colour */
} DesignPart;
typedef char DesignPart_words_At[offsetof(DesignPart, words) == 0x14 ? 1 : -1];
typedef char DesignPart_Size[sizeof(DesignPart) == 0x6c ? 1 : -1];

#endif
