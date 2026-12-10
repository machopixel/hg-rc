/* A scene node (Node_New): the tree of parent / first child / next sibling, the local 3x4 matrix and quaternion, the
   world matrix and quaternion, the object it carries, its name and flags. A field read two ways is an HgWord union
   (util/access.h); atNNN: meaning not clear yet (the name is the place 1.2 kept it at). The matrices are Mat34. Nothing
   depends on the record's size or on where a field sits. */
#ifndef HG_SIM_DATA_SCENENODE_H
#define HG_SIM_DATA_SCENENODE_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"
#include "matrix.h"

typedef struct HG_MAY_ALIAS SceneNode {
    NodePtr  parent; /* its parent node (0 for a root) */
    NodePtr  firstChild; /* its first child */
    NodePtr  next; /* its next sibling */
    Mat34    local; /* the local 3x4 matrix; its translation m[9..11] is the local position */
    HgWord   localQuat[4]; /* the local quaternion */
    Mat34    world; /* the world 3x4 matrix; its translation m[9..11] is the world position */
    HgWord   worldQuat[4]; /* the world quaternion */
    MdlPtr   object; /* the model object it carries (ModelObject, data/modelobject.h; 0 for none) */
    char *name; /* its name text (Node_SetName: a heap copy) */
    uint32_t flags; /* bit 0 world matrix to rebuild, 0x4000 local matrix to rebuild, 0x8000 world quaternion stale */
    uint32_t at098; /* its shade (Node_New / Node_InitChild: from g_nodeShade) */
    uint32_t at09c;
    uint32_t at0a0;
} SceneNode;

/* the one conversion of a dword (a node held in an untyped record) to a scene node */
#define NPTR(x) ((NodePtr)(uintptr_t)(x))
#define NADDR(p, m) ((uint8_t *)&(p)->m)
#define NADDR32(p, m) ((uint32_t)(uintptr_t)NADDR(p, m))

#endif
