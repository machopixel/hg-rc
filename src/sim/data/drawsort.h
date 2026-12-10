/* The polygon sort: each polygon the 3D pass keeps becomes a DrawRecord (Scene_SortAlloc,
   followed by its `count` projected vertices' pointers) and a SortEntry (the record and its depth bits) in the sort
   list at g_sortListStart (written through g_polyDraw.sortEntry); View_SortByDepth sorts the entries farthest first
   and Render_SubmitPolygon draws the records. Both records are plain typed records: nothing depends on their size or
   on where a field sits. */
#ifndef HG_SIM_DATA_DRAWSORT_H
#define HG_SIM_DATA_DRAWSORT_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"
#include "vertex.h"

struct ModelPoly;

/* `verts` is a C99 flexible array member; MSVC's /W4 calls that an extension (C4200) */
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4200)
#endif
typedef struct DrawRecord {
    HgHalf count;           /* the projected vertices that follow */
    uint16_t flags;         /* Render_PolyEmit's word; its top four bits the kind (0x8000 / 0x9000 special) */
    const struct ModelPoly *poly;   /* the polygon */
    HgWord depth;
    uint32_t object;        /* g_drawObjectWord (bit 0: the spark ring) */
    ProjVertex *verts[];    /* its projected vertices, `count` of them, right after the record in the arena */
} DrawRecord;
#ifdef _MSC_VER
#pragma warning(pop)
#endif

typedef struct SortEntry {
    DrawRecord *record;     /* the DrawRecord, NULL none */
    HgWord depth;           /* its depth (float bits) */
} SortEntry;

#endif
