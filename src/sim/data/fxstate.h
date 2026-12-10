/* State of the effect code that only src/sim/fx uses: were single globals of 1.2's data (1.2 addresses in the
   comments). Put back to their starting values by Data_ResetAll. The effect pool and the effect tables are in
   fxdata.h (g_fxPool, g_fxTables). */
#ifndef HG_SIM_DATA_FXSTATE_H
#define HG_SIM_DATA_FXSTATE_H

#include <stdint.h>
struct Unit;
#include "viewsaved.h"

/* The effect that holds the camera: a blast that moved the view (Fx_SpawnEffect, Fx_SpawnShake, EffectSlot_TickAll). */
typedef struct EffectView {
    uint32_t cameraSlot;        /* the effect slot that moved the camera; starts as 0xffffffff (1.2 0x1010ad00) */
    uint32_t blastHit;          /* (1.2 0x107c1f14) */
    struct Unit *blastObject; /* (1.2 0x107c1f18) */
    ViewSaved viewSaved;        /* the camera light saved while an effect holds the view (1.2 0x107f9760) */
} EffectView;

/* The emitters (Emitter_InitAll, Emitter_SetAll, Emitter_TickAll). */
typedef struct Emitters {
    uint32_t state;             /* starts as 1 (1.2 0x10124534) */
    uint32_t on;                /* (1.2 0x1014d468) */
    uint32_t initPairs[32];     /* (value, value) pairs (1.2 0x1014df20) */
} Emitters;

/* The debris and fade table's bookkeeping (Debris_Alloc, Debris_Step, Fade_Restart, Fade_FinishAll). */
typedef struct DebrisTable {
    uint32_t entryCount;        /* (1.2 0x107c1f38) */
    uint32_t entryBlank[5];     /* the five words a freed entry gets (1.2 0x107c1f40) */
} DebrisTable;

extern EffectView g_effectView;
extern Emitters g_emitters;
extern DebrisTable g_debrisTable;

#endif
