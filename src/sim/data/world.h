/* The world grid, named (was HGSIM.DLL data 0x1017b988..0x1017c8eb). */
#ifndef HG_SIM_DATA_WORLD_H
#define HG_SIM_DATA_WORLD_H

#include "renderown.h"
#include "worldstate.h"
#include "wtb.h"

#include <stdint.h>

/* A cell: the head of the lists its model objects are chained in. The list code reads it as a model object, so it
   starts with the same fields (checked in data/modelobject.h, CELL_AS_MODEL). */
struct ModelObject;

typedef struct CellHead {
    uint16_t flags;             /* 0x4000 once cleared (World_ResetCells) */
    uint16_t word2;
    struct ModelObject *link4;
    struct ModelObject *objects;           /* the head of its object list */
    struct ModelObject *linkC;
    struct ModelObject *chain;             /* the head of its chain of objects (next at an object's +0x10) */
    struct ModelObject *link14;
    struct ModelObject *list18;            /* a second list (next at +0x18) */
    struct ModelObject *link1c;
    struct ModelObject *link20;
    struct CellHead *entry;  /* (a grid cell) the cell itself, as the visible cells list it */
} CellHead;
/* a cell head held as a dword (g_world.currentCell, g_world.outsideCell, a link of a model) */

/* A cell head stands at the start of the lists its model objects are chained in, and the list code reads it as a model
   object (data/modelobject.h): the flags and the four link pairs must sit at the same place in both. True on every
   platform, since both records start with the same fields. */
#define CELL_AS_MODEL(cellField, modelField) \
    typedef char CellHead_##cellField##_AsModel[offsetof(CellHead, cellField) == offsetof(struct ModelObject, modelField) ? 1 : -1]

/* A cell of the 9 x 9 grid (0x2c bytes). */
typedef struct GridCell {
    CellHead head;
    void *volume;               /* +0x28: its bounding volume for the view's culling, 0 none */
} GridCell;

#define GRID_SIZE 9

/* The grid and its state, in the original's order. */
typedef struct WorldGrid {
    CellHead single;            /* the one cell without a grid (was 0x1017b988) */
    CellHead outside;           /* the objects outside the grid (was 0x1017b9b0) */
    CellHead apart;             /* the objects flagged 0x1000 (was 0x1017b9d8) */
    CellHead extra;             /* (was 0x1017ba00) */
    GridCell cells[GRID_SIZE][GRID_SIZE];   /* [column][row] (was 0x1017ba28) */
    uint32_t unused;
    CellHead last;              /* (was 0x1017c818) */
    int32_t ringOffsets[4][4][2];   /* per quarter of a cell, its 4 neighbours' (column, row) steps (was 0x1017c840) */
    uint32_t drawMarkers;       /* the command line's grid markers (Sim_1008d5f8) (was 0x1017c8c0) */
    uint32_t gridOn;            /* the grid is in use ("nogrid" clears it) (was 0x1017c8c4) */
    CellHead *outsideCell;      /* &outside (was 0x1017c8c8) */
    CellHead *currentCell;      /* &single (was 0x1017c8cc) */
    CellHead *apartCell;        /* &apart (was 0x1017c8d0) */
    CellHead *extraCell;        /* &extra (was 0x1017c8d4) */
    uint32_t countEmpty;        /* Sim_1008c4b8's counts (was 0x1017c8d8, 0x1017c8e0, 0x1017c8e4) */
    uint32_t unusedDC;
    uint32_t countNodes;
    uint32_t countFull;
    uint32_t oneCell;           /* the command line's "one cell" (the view lists only the camera's) (was 0x1017c8e8) */
} WorldGrid;

extern WorldGrid g_world;

/* The view's two rings of neighbour steps and the grid's origin (was 0x1014b898..0x1014b8e7). */
typedef struct GridRings {
    int32_t diagonal[4][2];     /* View_VisibleCellsOriginal's first ring: the 4 diagonal neighbours' (column, row) steps */
    int32_t straight[4][2];     /* its second ring: the 4 side neighbours */
    int32_t diagonalCount;      /* 4 */
    int32_t straightCount;      /* 4 */
    float originX;              /* added to x / z before the grid index (World_SetGridOrigin sets them) */
    float originZ;
} GridRings;

extern GridRings g_gridRings;

/* the sky layer (the sky file's horizontile, skycolor, skyspeed) */

/* the player being placed (-1 none), the fourth fogcolor value, the detail word */
extern uint32_t g_spawnPlayer;  /* (was 0x1014c99c) */
extern int32_t g_fogColourD;  /* (was 0x1014c9ec) */
extern uint32_t g_detailWord;  /* (was 0x1014c9fc) */

/* the name parts Node_FindKey looks for in an object's name */

/* the world loader's names and messages: grid and SDF checks, the gear part names */
extern char g_typeSdf[4];  /* "SDF" (was 0x101524ec) */
extern char g_typeSdfC[4];  /* "SDF" (was 0x101524fc) */
extern char g_textWorldTrackName[4];  /* "$" (was 0x1015253c) */
extern char g_typeSdfD[4];  /* "SDF" (was 0x10152540) */
/* the gear part names: writable, as in the DLL's data: the part lookup Tree_FindByNameUpper upper-cases its name
   in place (as const they sit in read-only memory and the first lookup crashes the game) */
extern char g_partSol[8];             /* "sol_" (was 0x10152548) */
extern char g_partBarl[8];            /* "barl" (was 0x10152550) */
extern char g_partTurt[8];            /* "turt" (was 0x10152558) */
extern char g_partEye[8];             /* "eye_" (was 0x10152560) */
extern char g_partDumHdhd[12];         /* "dum_hdhd" (was 0x10152568) */
extern char g_part1Hdhd[8];           /* "1hdhd" (was 0x10152574) */
extern char g_part2Hdhd[8];           /* "2hdhd" (was 0x1015257c) */
extern char g_partSolLlft[12];         /* "sol_llft" (was 0x10152584) */
extern char g_partSolRlft[12];         /* "sol_rlft" (was 0x10152590) */
extern char g_partEyeHdhd[12];         /* "eye_hdhd" (was 0x1015259c) */
extern char g_partLash[8];            /* "lash" (was 0x101525a8) */
extern char g_partDumRash[12];         /* "dum_rash" (was 0x101525b0) */
extern char g_partRash[8];            /* "rash" (was 0x101525bc) */
extern char g_partDumTrso[12];         /* "dum_trso" (was 0x101525c4) */
extern char g_partSn[4];              /* "sn" (was 0x101525d0) */
extern char g_partTrso[8];            /* "trso" (was 0x101525d4) */
extern char g_partV13[4];             /* "v13" (was 0x101525dc) */
extern char g_partV63[4];             /* "v63" (was 0x101525e0) */
extern char g_partSolB[8];            /* "sol_" (was 0x101525e4) */
extern char g_partEyeB[8];            /* "eye_" (was 0x101525ec) */
extern char g_partTurtB[8];           /* "turt" (was 0x101525f4) */
extern char g_partBarlB[8];           /* "barl" (was 0x101525fc) */
extern char g_partSolC[8];            /* "sol_" (was 0x10152604) */
extern char g_partEyeC[8];            /* "eye_" (was 0x1015260c) */

/* the mission's gear kinds, the loader's next slots, the WTB reader's state, the deferred list */
extern uint32_t g_missionHasV63;  /* (was 0x1017e7ec) */
extern uint32_t g_missionHasV13;  /* (was 0x1017e7f0) */
extern uint32_t g_missionHasGearD;  /* (was 0x1017e7f4) */
extern uint32_t g_missionHasGearSA;  /* (was 0x1017e7f8) */
extern uint32_t g_missionHasGearSN;  /* (was 0x1017e7fc) */
extern uint32_t g_missionHasGearG;  /* (was 0x1017e800) */
extern uint32_t g_wtbKey;  /* (was 0x1017e858) */
extern uint32_t g_deferredCount;  /* (was 0x101c42a0) */
extern uint32_t g_deferredMax;  /* (was 0x101c42a4) */
extern void * g_textTally;  /* (was 0x101c42a8) */

/* the WTB reader's offset (Wtb_SetOffset sets it) */

/* the mission's track name and the gear model slots */
extern char g_worldTrackName[0x10];  /* (was 0x1017e808) */

#endif
