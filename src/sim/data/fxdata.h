/* The effects' shade and size ramps, frame rows, list and state, named. */
#ifndef HG_SIM_DATA_FXDATA_H
#define HG_SIM_DATA_FXDATA_H


#include <stdint.h>

/* the ramps Fx_BuildTables fills, by an effect's age (were 0x101d09c0, 0x10215bb0, 0x10215bc0, 0x10215bd0, 0x10217b20) */
/* two rows of 16 frame words, a particle's row picked at random, and the 16 bytes after them, which a particle's
   frame index past its row reads (was 0x10215b20..0x10215baf) */
typedef struct FxFrameRows {
    uint32_t rows[2][0x10];
} FxFrameRows;

/* The pool of effect objects (Fx_FillPool, Fx_Take, Fx_Free, Fx_Switch, Fx_UpdateAll;
   were single globals of 1.2's data). */
typedef struct FxPool {
    uint32_t limit;             /* starts as 1 (1.2 0x1011ea30) */
    uint32_t capacity;          /* (1.2 0x1014b590) */
    struct FxRecord *first;      /* the list of live effects: first and last */
    struct FxRecord *last;
    uint32_t list[1000];        /* the effects alive (1.2 0x1018f040) */
    uint32_t listCount;         /* (1.2 0x10191040) */
    int32_t freeList[1000];     /* the free objects (1.2 0x1018ffe0) */
} FxPool;

/* The shade, shrink and fade tables Fx_BuildTables fills once; the step functions of the effects read them. */
typedef struct FxTables {
    uint8_t smokeShade[0x10];   /* (1.2 0x1018ef20) */
    FxFrameRows frameRows;      /* (1.2 0x1018ef80) */
    uint8_t shrinkA[0x10];      /* (1.2 0x1018f000) */
    uint8_t shadeB[0x10];       /* only the first 4 are filled */
    uint8_t shadeC[0x10];
    uint8_t shrinkB[0x10];      /* (1.2 0x10190f80) */
    uint8_t fadeF0[16];         /* (1.2 0x10190ff0) */
    uint32_t cubes[16];         /* (1.2 0x10191000) */
    uint8_t fade1f[4];          /* (1.2 0x1028c7d0) */
} FxTables;
extern FxPool g_fxPool;
extern FxTables g_fxTables;
/* the records the effects pass walks this frame: their count and indices (were 0x10217c00, 0x10215be0) */
/* the effect limit Fx_Switch sets, its format and text (were 0x1014b9b8, 0x1014b9bc, 0x10217b40) */
extern char g_fxText[0x50];
/* the effects' sound name (two copies) (were 0x1014b9c4, 0x1014b9d0) */
extern const char g_sndFxWllc[12];
extern const char g_sndFxWllcB[12];
/* a pane point in 16.16 (was 0x1014b9a8) and the flash colour (was 0x1014b9b0) */
extern int32_t g_fxPanePoint[2];

/* the effect pool: 1000 records, for both effect sets. Cleared by Data_ResetAll. */
#include "fxrecord.h"
#define FX_POOL_RECORDS 1000
extern FxRecord g_fxRecords[FX_POOL_RECORDS];

#endif
