/* A model object (Model_NewBlockRecord, 1.0 0x10008f1c / 1.2 0x1000387c): the object a scene node carries
   (SceneNode.object), with its blocks, bounds and box. The code holds one as a MdlPtr and reads it only through
   p->field. A field read
   two ways is an HgWord / HgHalf union; atNNN: meaning not clear yet (the name is the place 1.2 kept it at). Nothing
   depends on the record's size or on where a field sits, except that it starts with the same fields as a cell head
   (checked at the end of this file). */
#ifndef HG_SIM_DATA_MODELOBJECT_H
#define HG_SIM_DATA_MODELOBJECT_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

/* A centre and a radius of a model object: the centre in the model's own space and in the world. */
typedef struct HG_MAY_ALIAS ModelBounds {
    HgWord local[3];
    HgWord world[3];
    HgWord radius;
} ModelBounds;

/* the three sets a model object keeps: its own (Model_Bounds), and the two the walks over its node's children fill
   (Obj_TreeBoundsAlt / Obj_TreeRadius2: flag 0x800; Obj_TreeCentre / Obj_TreeRadius: flag 0x1000) */
enum {
    MODEL_BOUNDS_OWN = 0,
    MODEL_BOUNDS_ALT = 1,
    MODEL_BOUNDS_TREE = 2
};

typedef struct HG_MAY_ALIAS ModelObject {
    HgHalf   flags; /* the record tag | 0x8000 (Model_NewBlockRecord); 0x1000 tested by the cells and render code */
    uint16_t flags2; /* Model_SetFlags2 / Model_Flags2 */
    struct ModelObject *cellPrev; /* its cell's object list (Cell_InsertAfter; a cell head's +8 is the first), prev */
    struct ModelObject *cellNext; /* and next (Cell_UnlinkNode) */
    struct ModelObject *chainPrev; /* its cell's chain (Cell_FileObject; a cell head's +0x10 is the first), prev */
    struct ModelObject *chainNext; /* and next (Cell_Remove, Cell_Hide) */
    struct ModelObject *listNext; /* the object list of List_InsertBefore / ObjList_Unlink, next */
    struct ModelObject *listPrev; /* and prev (a cell head's +0x18 is the last inserted) */
    struct ModelObject *list2Prev; /* the second list (ObjList2_InsertAfter / ObjList2_Unlink), prev */
    struct ModelObject *list2Next; /* and next */
    uint16_t level; /* Model_SetLevel / Model_GetLevel */
    uint16_t key; /* Model_SetKey / Model_GetKey */
    NodePtr  owner; /* the scene node that carries it (Model_SetOwner / Model_Owner) */
    struct MeshBlock *firstBlock; /* its first block (Model_NewBlock links them) */
    struct MeshBlock *block; /* its current block (Model_SetBlock) */
    HgWord   at034;
    ModelBounds bounds[3]; /* its own centre and radius, then the two its node tree gives it
                              (MODEL_BOUNDS_OWN / _ALT / _TREE) */
    int32_t  column; /* its grid cell's first index (9999: not filed) */
    int32_t  row; /* its grid cell's second index (9999: not filed) */
    HgWord   at094;
    void    *box; /* its box record (Obj_EnsureBox), 0 none */
    HgWord   at09c;
    char     name[0x10]; /* its name (the .WTB object's) */
    HgWord   at0b0;
} ModelObject;

/* The four link pairs chain models and cell heads (data/world.h, starting with the same fields) together; the list
   code reads a cell head through the model object's fields: CELL_MODEL(cell) is that one deliberate view. */
#define CELL_MODEL(cell) ((ModelObject *)(void *)(cell))

#include "world.h"
CELL_AS_MODEL(flags, flags);
CELL_AS_MODEL(word2, flags2);
CELL_AS_MODEL(link4, cellPrev);
CELL_AS_MODEL(objects, cellNext);
CELL_AS_MODEL(linkC, chainPrev);
CELL_AS_MODEL(chain, chainNext);
CELL_AS_MODEL(link14, listNext);
CELL_AS_MODEL(list18, listPrev);
CELL_AS_MODEL(link1c, list2Prev);
CELL_AS_MODEL(link20, list2Next);
/* the one conversion of a dword (a model held in an untyped record) to a model object */
#define MDLPTR(x) ((MdlPtr)(uintptr_t)(x))

#endif
