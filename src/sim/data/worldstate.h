/* State of the world code that only src/sim/world uses: were single globals of 1.2's data (1.2 addresses in the
   comments). Put back to their starting values by Data_ResetAll. */
#ifndef HG_SIM_DATA_WORLDSTATE_H
#define HG_SIM_DATA_WORLDSTATE_H

#include <stdint.h>

struct Unit;
struct SceneNode;
struct SlotImage;

/* The walk of a follower node over the terrain grid (Follower_Place, Follower_Update). */
typedef struct FollowerWalk {
    uint32_t gridX;             /* (1.2 0x1014ba08) */
    uint32_t gridZ;
    uint32_t centreX;
    uint32_t centreZ;
    uint32_t halfStep;
    uint32_t step;
    uint32_t walkOn;
    uint32_t walkDone;
    uint32_t hasParent;         /* (1.2 0x1014ba2c) */
} FollowerWalk;

/* The list of attached nodes (Attach_Take, Attach_Free, Attach_UpdateAll, Shadow_Build). */
struct AttachItem;
typedef struct AttachList {
    uint32_t current;           /* (1.2 0x1014ba34) */
    uint32_t markC;
    struct AttachItem *first;
    struct AttachItem *last;
    uint32_t markA;
    uint32_t markB;
    uint32_t removed[64];       /* (1.2 0x10187c40) */
    uint32_t indexes[64];       /* (1.2 0x10187d40) */
} AttachList;

/* What the world file reader keeps while it reads the chunks (World_ReadFile's chunk functions, World_Reset). */
typedef struct WorldLoad {
    uint32_t gearKind;          /* (1.2 0x1014ba64) */
    uint32_t gearWord;
    int32_t gearModelCount;     /* (1.2 0x1014d488) */
    int32_t gearModelAt;
    uint32_t stamp;             /* (1.2 0x1014d494) */
    struct Unit *gear;        /* the gear being read (1.2 0x1014d4a0) */
    uint32_t ownGearPending;    /* (1.2 0x1014d598) */
    uint32_t shotSlotNext;      /* (1.2 0x1014d5c8) */
    uint32_t effectSlotNext;
    uint32_t lastGearModel;
    uint32_t gearModelSlots[0x96];  /* -1 free (1.2 0x1014dcc0) */
} WorldLoad;

/* The scene objects' bookkeeping (SceneObj_Add, SceneObj_ResetAll, SceneObj_FrameUpdate). */
typedef struct SceneObjs {
    uint32_t fieldCount;        /* (1.2 0x1014ba80) */
    uint32_t recordsReady;
    uint32_t entryFlag;         /* (1.2 0x1014ba90) */
    uint32_t loadPending;       /* (1.2 0x10163d0c) */
} SceneObjs;

/* The level node published for Node_FindLevelReverse (Node_PublishLevel). */
typedef struct LevelNodes {
    struct SceneNode *published;   /* (1.2 0x10188b48) */
    struct SceneNode *object;
} LevelNodes;

/* The list of part objects (Part_ListInit, Part_Find, Part_FindOrAdd). */
typedef struct PartList {
    struct SlotImage *list;     /* the objects, next at +0x690 (1.2 0x107edf40) */
    struct SlotImage *first;
} PartList;

/* The polygon sort buffer (Poly_AllocBuffers, Poly_FreeBuffers). */
typedef struct PolySort {
    struct SortEntry *listEnd;         /* (1.2 0x1014b9f0) */
    uint8_t *buffer;            /* (1.2 0x1014ba04) */
} PolySort;

extern FollowerWalk g_nodeWalk;
extern AttachList g_attachList;
extern WorldLoad g_worldLoad;
extern SceneObjs g_sceneObjs;
extern LevelNodes g_levelNodes;
extern PartList g_partList;
extern PolySort g_polySort;

#endif
