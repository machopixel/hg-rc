/* the scene's state: sky images, fog colour, the sort list, the node walk, the object lists, the deferred tables,
   named. */
#ifndef HG_SIM_DATA_SCENE_H
#define HG_SIM_DATA_SCENE_H

#include "renderown.h"
#include "worldstate.h"

#include <stdint.h>

#include "../util/access.h"

/* An entry of g_modelPairs.table (Model_AddPair / Model_PairFind): an object key and its model object (8 bytes on 32-bit). */
typedef struct ModelPair {
    uint32_t key;
    MdlPtr   model;
} ModelPair;

/* The table of object keys and their models (Model_AllocBuffers, Model_AddPair, Model_PairFind; were 1.2
   0x1014ba74..0x1014ba7c). */
typedef struct ModelPairs {
    uint32_t next;              /* the next free entry */
    uint32_t count;             /* entries allocated */
    ModelPair *table;
} ModelPairs;
extern ModelPairs g_modelPairs;

extern int32_t g_fogColourA;  /* (was 0x1017d0f0) */
extern int32_t g_fogColourB;  /* (was 0x1017d0f4) */
extern int32_t g_fogColourC;  /* (was 0x1017d0f8) */
extern int32_t g_fogSwitch;  /* (was 0x1017d108) */
extern uint32_t g_skyVertexTurn;  /* (was 0x1017d110) */
extern uint32_t g_drawObjectWord;  /* (was 0x1017d12c) */
extern uint32_t g_polyLimit;  /* (was 0x1017d140) */
extern uint32_t g_insetOn;  /* (was 0x1017d14c) */
struct TarArchive;
extern struct TarArchive * g_archiveTable;  /* (was 0x1017d158) */
extern struct SortEntry * g_sortListStart;  /* (was 0x1017d168) */
extern uint8_t * g_sortBase;  /* (was 0x1017d170) */
extern uint8_t * g_sortTop;  /* (was 0x1017d174) */
extern uint8_t * g_sortNext;  /* (was 0x1017d178) */
extern uint32_t g_sortCapacity;  /* (was 0x1017d17c) */
extern uint32_t g_nodeTrack;  /* (was 0x1017d1b0) */
struct SceneNode;
extern struct SceneNode * g_nodeRoot;  /* (was 0x1017d1b8) */
extern uint32_t g_listCount;  /* (was 0x1017d1c8) */
extern uint32_t * g_deferredKeys;  /* (was 0x1017d1f4) */
extern uint32_t * g_deferredIds;  /* (was 0x1017d1f8) */
extern uint32_t * g_nodeIndexTable;  /* (was 0x1017d204) */
extern uint32_t * g_nodeValueTable;  /* (was 0x1017d208) */
extern uint32_t g_slotValue;  /* (was 0x1017d220) */
extern uint32_t g_slotCount;  /* (was 0x1017d224) */

/* the sky's and the horizon's texture names (the sky file; written in place by the loaders) and the sky's scroll */
extern char g_skyTextureName[0x20];  /* (was 0x1017d0b0) */
extern char g_horizonTextureName[0x20];  /* (was 0x1017d0d0) */

/* the sky's scroll */

/* an empty text key (zero), looked up in the text table (was 0x1017d1f0) */
extern char g_textKeyEmpty[4];

#endif
