/* The gear kinds: per kind the routine that sets a new gear up and the six methods the gear object gets at
   +0x30..+0x44, as routine numbers (src/sim/routines.h; called by name in misc/gearcalls.c). */
#ifndef HG_SIM_DATA_GEARKINDS_H
#define HG_SIM_DATA_GEARKINDS_H


#include <stdint.h>
#include "../routines.h"

typedef struct GearKind {
    int32_t kind;
    GearInitRt init;            /* Unit_AllocRecord's set-up routine */
    GearMethodRt method30;      /* the methods copied to the gear object +0x30..+0x44 */
    GearMethodRt method34;
    GearMethodRt method38;
    GearMethodRt method3c;      /* the own player's only */
    GearMethodRt method40;      /* the own player's only */
    GearMethodRt method44;
} GearKind;
typedef char GearKindSize[sizeof(GearKind) == 0x20 ? 1 : -1];
extern GearKind g_gearKinds[11];  /* (was 0x10135300) */

#endif
