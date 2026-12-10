/* A scene object entry (0x88 bytes, g_treeRecords; SceneObj_*): its parent index, flags, target record, object and
   node. Every field sits at the offset the code read it at (checked below) with the type it was read with; an
   offset read two ways is an HgWord union (util/access.h); atNNN: read there, meaning not clear yet. Many readers
   still reach these entries through per-file macros with a base moved into the entry (g_treeRecords + 0x28 + i *
   0x88 ...) and read by offset. Layout unchanged. */
#ifndef HG_SIM_DATA_SCENEOBJECT_H
#define HG_SIM_DATA_SCENEOBJECT_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

typedef struct HG_MAY_ALIAS SceneObject {
    char     name[0x10]; /* +0x0: its model's name (SceneObj_Load loads <name>.WTB); empty: a free entry */
    uint32_t value; /* +0x10: the value SceneObj_LoadModel is given */
    HgWord   parentIndex; /* +0x14: the index of its parent entry (-1 for none) */
    uint32_t flags; /* +0x18: 0x200 hidden, 0x400 linked to a target record, 0x800 no list, bits 12..15 its level */
    uint32_t at01c; /* +0x1c */
    uint32_t at020; /* +0x20 */
    HgWord   recordIndex; /* +0x24: its record of the 0x50-byte target table (-1 for none) */
    MdlPtr   object; /* +0x28: its model object (ModelObject, data/modelobject.h) */
    NodePtr  node; /* +0x2c: its scene node (SceneNode, data/scenenode.h; SceneObj_Value2c) */
    HgWord   at030; /* +0x30 */
    HgWord   at034; /* +0x34 */
    HgWord   at038; /* +0x38 */
    uint32_t at03c; /* +0x3c */
    HgWord   at040; /* +0x40: read as a float and as a word (SceneObj_Load) */
    uint32_t at044; /* +0x44 */
    HgWord   at048; /* +0x48: read as a float and as a word (SceneObj_Load) */
    HgWord   at04c; /* +0x4c: read as a float and as a word (SceneObj_Load) */
    HgWord   at050; /* +0x50: read as a float and as a word (SceneObj_Load) */
    uint32_t at054[0xc]; /* +0x54: a 3x4 matrix (Node_AddNamed: Mat_FromAngles; SceneObj_Load: multiplied with the scene's) */
    struct TimerNode *at084; /* +0x84: the head of its timer list (Timer_Add) */
} SceneObject;


/* the scene object entry at the address p */
/* entry i of g_treeRecords (0x402 entries; data/records9.h) */
#define SOBJ_AT(i) ((SObjPtr)&g_treeRecords[(i)])
/* the one conversion of a dword to a scene object entry */
#define SOPTR(x) ((SObjPtr)(uintptr_t)(x))
#define SOADDR(p, m) ((uint8_t *)&(p)->m)
#define SOADDR32(p, m) ((uint32_t)(uintptr_t)SOADDR(p, m))
/* the index of entry p in g_treeRecords */
#define SOBJ_INDEX(p) ((int32_t)((p) - &g_treeRecords[0]))

extern SceneObject g_treeRecords[0x402];  /* 0x402 records of 0x88 bytes (1.2 0x10164d40) (was 0x101a2100) */
#endif
