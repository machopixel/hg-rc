/*
 * The shell's 3D library copy (lib3d.h): scene nodes and models, ported from 1.2 hgshell.dll. Nodes, models and mesh
 * blocks come from the C heap (malloc / free), as in 1.2's copy.
 * Node_Detach is the shell's own form (0x1004acf9): a hidden model (flag 0x1000) is left out of the cell calls, so
 * dropping a copy of a gear model does not show its template's hidden POF_ / EYE_ / SOL_ models.
 */
#include <cmath>
#include <cstdlib>
#include <cstring>

#include "lib3d_internal.h"

namespace Lib3d {

/* ---------------------------------------------------------------- the world's cells (none in the shell) */

/* FUNCTION: HGSHELL 0x1003f866: the object out of its object list */
static void ObjList_Unlink(ModelObject *object)
{
    if (object == nullptr)
        return;
    if (object->listPrev != nullptr)
        object->listPrev->listNext = object->listNext;
    if (object->listNext != nullptr)
        object->listNext->listPrev = object->listPrev;
    object->listNext = nullptr;
    object->listPrev = nullptr;
}

/*
 * FUNCTION: HGSHELL 0x10040c69: the object hidden (flag 0x1000) and out of its object list. Filed in a cell (+4),
 * 1.2 then moved it to the world's "apart" cell; the shell has no world and never files a model in a cell, so that
 * part (0x100410d0 / 0x10041154) is not ported.
 */
static void Cell_Unlink(ModelObject *object)
{
    if (object == nullptr || (object->flags & 0x1000) != 0)
        return;
    ObjList_Unlink(object);
    object->flags = (uint16_t)(object->flags | 0x1000);
    if (object->cellPrev == nullptr)
        return;
}

/*
 * FUNCTION: HGSHELL 0x10040ccd: a hidden object (not of kind 0x70) shown again. Filed in a cell, 1.2 then moved it to
 * the cell of its place; not in the shell (see Cell_Unlink).
 */
static void Cell_RelinkMoved(ModelObject *object)
{
    if (object == nullptr)
        return;
    if ((object->flags & 0x1000) == 0 || (object->flags2 & 0xf0) == 0x70)
        return;
    object->flags = (uint16_t)(object->flags & 0xefff);
    if (object->cellPrev == nullptr)
        return;
}

/* ---------------------------------------------------------------- model objects */

/* 1.2 keeps a block's two offsets (polygons, corner bytes) to 16 bits. With 8-byte pointers the vertex and polygon
   records are larger, so a model that fits 16 bits there can pass them here: the offsets are kept whole. */
static const uint32_t OFFSET_MASK = sizeof(void *) == 4 ? 0xffffu : 0xffffffffu;

/* FUNCTION: HGSHELL 0x100377da */
static void Model_SetBlock(ModelObject *object, MeshBlock *block)
{
    object->block = block;
}

/*
 * FUNCTION: HGSHELL 0x1003782d: a mesh block for n vertices and m polygons (at least one) with extra bytes of corners,
 * zeroed, its LOD range key; made the model's block in use and filed in its chain by range; *end the corners' start
 */
static MeshBlock *Model_NewBlock(ModelObject *object, float key, int n, int m, uint32_t extra, uint8_t **end)
{
    size_t size;
    MeshBlock *block;

    if (object == nullptr)
        return nullptr;
    if (m == 0)
        m = 1;
    size = (size_t)n * sizeof(SceneVertex) + sizeof(MeshBlock) + (size_t)m * sizeof(ModelPoly) + extra;
    block = static_cast<MeshBlock *>(malloc(size));
    if (block == nullptr)
        return nullptr;
    memset(block, 0, size);
    block->range = key;
    block->vertexCount = 0;
    block->polyCount = 0;
    block->stamp = 0;
    block->word14 = 0;
    block->polys = (uint32_t)((size_t)n * sizeof(SceneVertex) + sizeof(MeshBlock)) & OFFSET_MASK;
    *end = reinterpret_cast<uint8_t *>(block) + (size_t)m * sizeof(ModelPoly) + block->polys;
    Model_SetBlock(object, block);
    if (object->firstBlock == nullptr) {
        object->firstBlock = block;
        block->next = nullptr;
    } else {
        MeshBlock *cur = object->firstBlock;

        if (cur->range <= key) {
            while (cur->next != nullptr && cur->next->range <= key)
                cur = cur->next;
            block->next = cur->next;
            cur->next = block;
        } else {
            block->next = cur;
            object->firstBlock = block;
        }
    }
    return block;
}

/* FUNCTION: HGSHELL 0x100379f6: the block in use's LOD range (bits) */
static void Model_SetBlockWord(ModelObject *object, uint32_t value)
{
    if (object->block != nullptr)
        object->block->range = FloatOf(value);
}

/*
 * FUNCTION: HGSHELL 0x10037a87: a model object (0xb4 bytes) with its first block (Model_NewBlock, range 0), its
 * fields cleared, +0x34 4. (The port's: the whole record starts zeroed; 1.2 left the fields it does not set as malloc
 * gave them, and nothing reads them before they are set.)
 */
static ModelObject *Model_NewBlockRecord(int n, int m, uint32_t extra, uint8_t **end)
{
    ModelObject *object = static_cast<ModelObject *>(malloc(sizeof(ModelObject)));

    if (object == nullptr)
        return nullptr;
    memset(object, 0, sizeof(ModelObject));
    object->flags = (uint16_t)(g_l3d.newRecordTag | 0x8000u);
    object->owner = nullptr;
    object->firstBlock = nullptr;
    object->block = nullptr;
    if (Model_NewBlock(object, 0.0f, n, m, extra, end) == nullptr) {
        free(object);
        return nullptr;
    }
    object->flags2 = 0;
    object->key = 0;
    object->level = 0;
    object->at034 = 4;
    object->stamp = 0;
    object->at0b0 = 0;
    return object;
}

/* FUNCTION: HGSHELL 0x10037c96: a vertex added to the block in use (its own and world place, uv, colour, normal) */
static void Model_AddPoint(ModelObject *object, float x, float y, float z, uint32_t u, uint32_t v, float r, float g,
                           float b, float nx, float ny, float nz)
{
    MeshBlock *block = object->block;
    SceneVertex *e;

    if (block == nullptr)
        return;
    e = MeshVerts(block) + block->vertexCount;
    e->local[0] = x;
    e->world[0] = x;
    e->local[1] = y;
    e->world[1] = y;
    e->local[2] = z;
    e->world[2] = z;
    e->uv[0] = u;
    e->uv[1] = v;
    e->colour[0] = r;
    e->colour[1] = g;
    e->colour[2] = b;
    e->normal[0] = nx;
    e->normal[1] = ny;
    e->normal[2] = nz;
    block->vertexCount = (int16_t)(block->vertexCount + 1);
}

/* FUNCTION: HGSHELL 0x10037d57: a polygon of kind value added to the block in use, its corners at corners */
static ModelPoly *Model_AddFace(ModelObject *object, uint16_t value, uint8_t *corners)
{
    MeshBlock *block = object->block;
    ModelPoly *entry;

    if (block == nullptr)
        return nullptr;
    entry = MeshPolys(block) + block->polyCount;
    entry->corners = (uint32_t)(corners - reinterpret_cast<uint8_t *>(entry)) & OFFSET_MASK;
    entry->owner = object;
    entry->kind = value;
    entry->count = 0;
    entry->flags = 0;
    block->polyCount = (int16_t)(block->polyCount + 1);
    return entry;
}

/* FUNCTION: HGSHELL 0x10037dd8: a corner added to the polygon */
static void Model_AddByte(ModelObject *object, ModelPoly *poly, uint8_t corner)
{
    if (object->block == nullptr)
        return;
    PolyCorners(poly)[poly->count] = corner;
    poly->count = (uint16_t)(poly->count + 1);
}

/* FUNCTION: HGSHELL 0x10037e1d */
static void Model_FreeBlock(MeshBlock *block)
{
    if (block != nullptr)
        free(block);
}

/* FUNCTION: HGSHELL 0x10037ec3: the model's blocks and the model freed (the shell's hook 0x10178fe9 between) */
void Obj_FreeBlocks(ModelObject *object)
{
    MeshBlock *block = object->firstBlock;

    while (block != nullptr) {
        MeshBlock *next = block->next;

        Model_FreeBlock(block);
        block = next;
    }
    Hook_10178fe9(object);
    free(object);
}

/*
 * FUNCTION: HGSHELL 0x10037536: the bounds of the first block's world places: their box's middle (+0x44, also
 * +0x38) and the largest distance from it (+0x50), halved for a W object, divided by 1.5 for an ENBP one
 */
static void Model_BoundCentre(ModelObject *object)
{
    MeshBlock *model = object->firstBlock;
    uint32_t k;
    const SceneVertex *p;
    float minx, miny, minz, maxx, maxy, maxz;
    double best = 0.0;

    if (model == nullptr)
        return;
    k = (uint32_t)(model->vertexCount - 1);
    p = MeshVerts(model) + k;
    maxx = minx = p->world[0];
    maxy = miny = p->world[1];
    maxz = minz = p->world[2];
    while (k-- != 0) {
        p = MeshVerts(model) + k;
        if (!(p->world[0] >= minx))
            minx = p->world[0];
        if (!(p->world[1] >= miny))
            miny = p->world[1];
        if (!(p->world[2] >= minz))
            minz = p->world[2];
        if (p->world[0] > maxx)
            maxx = p->world[0];
        if (p->world[1] > maxy)
            maxy = p->world[1];
        if (p->world[2] > maxz)
            maxz = p->world[2];
    }
    object->centre[0] = (float)(((double)maxx + minx) * 0.5);
    object->centre0[0] = object->centre[0];
    object->centre[1] = (float)(((double)maxy + miny) * 0.5);
    object->centre0[1] = object->centre[1];
    object->centre[2] = (float)(((double)maxz + minz) * 0.5);
    object->centre0[2] = object->centre[2];
    k = (uint32_t)(int32_t)model->vertexCount;
    while (k-- != 0) {
        double dx, dy, dz, d;

        p = MeshVerts(model) + k;
        dx = (double)p->world[0] - object->centre[0];
        dy = (double)p->world[1] - object->centre[1];
        dz = (double)p->world[2] - object->centre[2];
        d = dx * dx + dy * dy + dz * dz;
        if (d > best)
            best = d;
    }
    object->radius = (float)std::sqrt(best);
    if (object->name[0] == 'w' || object->name[0] == 'W')
        object->radius = (float)((double)object->radius / 2.0);
    else if (strstr(object->name, "ENBP") != nullptr)
        object->radius = (float)((double)object->radius / 1.5);
}

/* FUNCTION: HGSHELL 0x1003800e */
static void Model_UpdateCentre(ModelObject *object)
{
    if (object->block == nullptr)
        return;
    Model_BoundCentre(object);
}

/* FUNCTION: HGSHELL 0x1003824d */
void Model_SetOwner(ModelObject *object, HgNode *owner)
{
    object->owner = owner;
}

/* FUNCTION: HGSHELL 0x1003826f: the model's depth-mode bits (0x10f) from mask, its tag bit set */
static void Model_SetMaskWord(ModelObject *object, uint32_t mask)
{
    object->flags = (uint16_t)((mask & 0x10f) | (object->flags & 0xfef0u) | 0x8000u);
}

/* ((m0 * x + m1 * y) + m2 * z) + t */
static float Dot3(const float *m, const float *v, double t)
{
    return (float)((((double)m[0] * (double)v[0] + (double)m[1] * (double)v[1]) + (double)m[2] * (double)v[2]) + t);
}

static float Dot3Only(const float *m, const float *v)
{
    return (float)(((double)m[0] * (double)v[0] + (double)m[1] * (double)v[1]) + (double)m[2] * (double)v[2]);
}

/* FUNCTION: HGSHELL 0x100383fa: the block's world places and world normals by the 3x4 matrix m */
void Model_TransformBlock(MeshBlock *block, const float *m)
{
    SceneVertex *v = MeshVerts(block);
    ModelPoly *n = MeshPolys(block);

    for (int count = block->vertexCount; count != 0; count--, v++) {
        v->world[0] = Dot3(m, v->local, (double)m[9]);
        v->world[1] = Dot3(m + 3, v->local, (double)m[10]);
        v->world[2] = Dot3(m + 6, v->local, (double)m[11]);
    }
    for (int count = block->polyCount; count != 0; count--, n++) {
        n->worldNormal[0] = Dot3Only(m, n->normal);
        n->worldNormal[1] = Dot3Only(m + 3, n->normal);
        n->worldNormal[2] = Dot3Only(m + 6, n->normal);
    }
}

/* FUNCTION: HGSHELL 0x10038592: the model's three reference points by m (+0x38 -> +0x44, +0x54 -> +0x60, +0x70 ->
 * +0x7c), its flag 0x200 cleared, its transform stamp on by one */
static void Obj_TransformVectors(ModelObject *object, const float *m)
{
    object->flags &= 0xfdff;
    object->centre[0] = Dot3(m, object->centre0, (double)m[9]);
    object->centre[1] = Dot3(m + 3, object->centre0, (double)m[10]);
    object->centre[2] = Dot3(m + 6, object->centre0, (double)m[11]);
    object->at060[0] = Dot3(m, object->at054, (double)m[9]);
    object->at060[1] = Dot3(m + 3, object->at054, (double)m[10]);
    object->at060[2] = Dot3(m + 6, object->at054, (double)m[11]);
    object->at07c[0] = Dot3(m, object->at070, (double)m[9]);
    object->at07c[1] = Dot3(m + 3, object->at070, (double)m[10]);
    object->at07c[2] = Dot3(m + 6, object->at070, (double)m[11]);
    object->stamp = object->stamp + 1;
}

/* ---------------------------------------------------------------- scene nodes */

/* FUNCTION: HGSHELL 0x1004b03e */
static HgNode *Node_LastChild(HgNode *node)
{
    HgNode *last = nullptr;

    for (HgNode *cur = node->firstChild; cur != nullptr; cur = cur->next)
        last = cur;
    return last;
}

/*
 * FUNCTION: HGSHELL 0x10049ca0: a scene node from the C heap (flags 4; 0 without it), under parent (flags 0x10: as
 * its last child, else its first), its local matrix and quaternion the identity, its world ones its parent's (the
 * identity without one), no object, its world matrix to rebuild, the next shade
 */
HgNode *Node_New(HgNode *parent, uint32_t flags)
{
    HgNode *node;

    if ((flags & 4) == 0)
        return nullptr;
    node = static_cast<HgNode *>(malloc(sizeof(HgNode)));
    if (node == nullptr)
        return nullptr;
    node->flags = 4;
    node->parent = parent;
    node->firstChild = nullptr;
    node->next = nullptr;
    if (parent != nullptr) {
        if ((flags & 0x10) == 0) {
            node->next = parent->firstChild;
            parent->firstChild = node;
        } else {
            HgNode *last = Node_LastChild(parent);

            if (last == nullptr)
                parent->firstChild = node;
            else
                last->next = node;
        }
    }
    Mat3x4_SetIdentity(node->local);
    Quat_FromAxisAngle(0.0f, 0.0f, 0.0f, 0.0f, node->localQuat);
    if (parent == nullptr) {
        Mat3x4_SetIdentity(node->world);
        Quat_FromAxisAngle(0.0f, 0.0f, 0.0f, 0.0f, node->worldQuat);
    } else {
        memcpy(node->world, parent->world, 0x30);
        memcpy(node->worldQuat, parent->worldQuat, 0x10);
    }
    node->at09c = 0;
    node->at0a0 = 0;
    node->object = nullptr;
    node->flags |= 1;
    node->name = 0;
    node->shade = g_l3d.nodeShade;
    g_l3d.nodeShade = ((g_l3d.nodeShade + 7) & 0x7f) + 0x40;
    return node;
}

/* FUNCTION: HGSHELL 0x10049f79 */
void Node_SetObject(HgNode *node, ModelObject *object)
{
    node->object = object;
    node->flags |= 1;
}

/* FUNCTION: HGSHELL 0x10049fd5: the world matrix made from the world quaternion, once (flag 0x8000), its place kept */
void Node_RebuildWorldOnce(HgNode *node)
{
    float x, y, z;

    if ((node->flags & 0x8000) != 0)
        return;
    x = node->world[9];
    y = node->world[10];
    z = node->world[11];
    Quat_ToMatrix(node->worldQuat, node->world);
    node->world[9] = x;
    node->world[10] = y;
    node->world[11] = z;
    node->flags |= 0x8000;
}

/* FUNCTION: HGSHELL 0x1004a053: the local matrix made from the local quaternion, once (flag 0x4000), its place kept */
static void Node_RebuildLocal(HgNode *node)
{
    float x, y, z;

    if ((node->flags & 0x4000) != 0)
        return;
    x = node->local[9];
    y = node->local[10];
    z = node->local[11];
    Quat_ToMatrix(node->localQuat, node->local);
    node->local[9] = x;
    node->local[10] = y;
    node->local[11] = z;
    node->flags |= 0x4000;
}

/* FUNCTION: HGSHELL 0x1004a129: the world place (float bits) */
void Node_GetPosition(HgNode *node, uint32_t *x, uint32_t *y, uint32_t *z)
{
    *x = BitsOf(node->world[9]);
    *y = BitsOf(node->world[10]);
    *z = BitsOf(node->world[11]);
}

/* FUNCTION: HGSHELL 0x1004a175: the local place (float bits) */
void Node_SetLocalPosition(HgNode *node, uint32_t x, uint32_t y, uint32_t z)
{
    node->local[9] = FloatOf(x);
    node->local[10] = FloatOf(y);
    node->local[11] = FloatOf(z);
    node->flags |= 1;
}

/* FUNCTION: HGSHELL 0x1004a508: the local turn set to a, b, c (degrees, float bits) in the order order */
void Node_SetRotation(HgNode *node, uint32_t a, uint32_t b, uint32_t c, uint32_t order)
{
    Quat_FromAxisAngles(FloatOf(a), FloatOf(b), FloatOf(c), (int)order, node->localQuat);
    node->flags &= ~0x4000u;
    node->flags |= 1u;
}

/* FUNCTION: HGSHELL 0x1004a555: the local turn turned on by a, b, c (degrees, float bits) in the order order */
void Node_Rotate(HgNode *node, uint32_t a, uint32_t b, uint32_t c, uint32_t order)
{
    float q[4];

    Quat_FromAxisAngles(FloatOf(a), FloatOf(b), FloatOf(c), (int)order, q);
    Quat_Multiply(q, node->localQuat, node->localQuat);
    node->flags &= 0xffffbfffu;
    node->flags |= 1u;
}

/* FUNCTION: HGSHELL 0x1004a735: the model's block in use moved to its owner's world matrix, stamped */
void Node_TransformMesh(ModelObject *object)
{
    MeshBlock *block = object->block;
    HgNode *owner = object->owner;

    Node_RebuildWorldOnce(owner);
    Model_TransformBlock(block, owner->world);
    block->stamp = object->stamp;
}

/* FUNCTION: HGSHELL 0x1004aa78: the node's and its children's world matrices made again, their models' places too */
static void Node_UpdateWorld(HgNode *node)
{
    node->flags &= ~1u;
    Node_RebuildLocal(node);
    if (node->parent != nullptr)
        Mat3x4_Multiply(node->parent->world, node->local, node->world);
    else
        memmove(node->world, node->local, 0x30);
    node->flags |= 0x8000;
    if (node->object != nullptr) {
        Obj_TransformVectors(node->object, node->world);
        node->object->owner = node;
    }
    for (HgNode *child = node->firstChild; child != nullptr; child = child->next)
        Node_UpdateWorld(child);
}

/* FUNCTION: HGSHELL 0x1004ab70: the first nodes from node down with flag 1 updated (Node_UpdateWorld) */
static void Node_UpdateTree(HgNode *node)
{
    if ((node->flags & 1) != 0) {
        Node_UpdateWorld(node);
        return;
    }
    for (HgNode *child = node->firstChild; child != nullptr; child = child->next)
        Node_UpdateTree(child);
}

/* FUNCTION: HGSHELL 0x1004abc7: the tree updated; a root's model then filed in the world's cells, which the shell
 * never has ([world grid] 0: 0x1003f56e is not ported) */
void Node_Update(HgNode *node)
{
    Node_UpdateTree(node);
    if (g_l3d.worldGridOn != 0 && node->parent == nullptr) {
        /* 0x1003f56e: no world in the shell */
    }
}

/*
 * FUNCTION: HGSHELL 0x1004acf9: the node taken off its parent, its world matrix and quaternion made its local ones,
 * its model's level 0xffff and, unless hidden (flag 0x1000; the shell's own test, 1.2's sim has none), taken out of
 * and back into the cells; then updated
 */
static void Node_Detach(HgNode *node)
{
    HgNode *parent = node->parent;

    if (parent != nullptr) {
        if (parent->firstChild == node) {
            parent->firstChild = node->next;
        } else {
            for (HgNode *p = parent->firstChild; p != nullptr; p = p->next) {
                if (p->next == node) {
                    p->next = node->next;
                    break;
                }
            }
        }
    }
    node->parent = nullptr;
    node->next = nullptr;
    memcpy(node->local, node->world, 0x30);
    memcpy(node->localQuat, node->worldQuat, 0x10);
    node->flags |= 0x4000;
    node->flags &= 0xffff7fffu;
    node->flags |= 1;
    if (node->object != nullptr) {
        node->object->level = 0xffff;
        if ((node->object->flags & 0x1000) == 0) {
            Cell_Unlink(node->object);
            Cell_RelinkMoved(node->object);
        }
    }
    Node_Update(node);
}

/* FUNCTION: HGSHELL 0x1004af49: the tree from node taken apart: each node detached, its model given to callback (when
 * there is one), the node freed when from the heap */
void Node_DetachTree(HgNode *node, void (*callback)(ModelObject *object))
{
    HgNode *child;
    HgNode *next;

    Node_Detach(node);
    for (child = node->firstChild; child != nullptr; child = next) {
        next = child->next;
        Node_DetachTree(child, callback);
    }
    if (node->object != nullptr && callback != nullptr)
        callback(node->object);
    if ((node->flags & 4) != 0)
        free(node);
}

/* ---------------------------------------------------------------- the WTB reader */

#pragma pack(push, 1)
/* a .WTB object's head (0x20 bytes), its vertices (0x2c bytes) and polygons (0x38 bytes, 0x3e past 4 corners) */
struct WtbHeader {
    uint32_t magic;                 /* +0x00: "WTBO" */
    int32_t checksum;               /* +0x04 */
    uint8_t name[0x10];             /* +0x08: negated bytes when the first is above 0x80 */
    int16_t vertexCount;            /* +0x18 */
    int16_t polyCount;              /* +0x1a */
    uint16_t kind;                  /* +0x1c */
    uint16_t at01e;
};
struct WtbVertex {
    float pos[3];                   /* +0x00 */
    double normal[3];               /* +0x0c */
    uint8_t word24[4];              /* +0x24: uv[0]; bytes 1..3 the colour */
    uint8_t word28[4];              /* +0x28: uv[1] */
};
struct WtbPoly {
    char material[0x10];            /* +0x00 */
    uint16_t sum10;                 /* +0x10 */
    uint8_t at012;
    uint8_t rgb[3];                 /* +0x13 */
    double normal[3];               /* +0x16 */
    uint16_t count;                 /* +0x2e */
    uint16_t corners[4];            /* +0x30: 7 past 4 corners */
};
#pragma pack(pop)
static_assert(sizeof(WtbHeader) == 0x20 && sizeof(WtbVertex) == 0x2c && sizeof(WtbPoly) == 0x38, "WTB records");

/* the checksum keeps its sign and the low 20 bits of its size */
static int32_t Fold(int32_t v)
{
    uint32_t a = v < 0 ? 0u - (uint32_t)v : (uint32_t)v;

    a &= 0xfffff;
    return v < 0 ? (int32_t)(0u - a) : (int32_t)a;
}

static uint32_t Word(const uint8_t *p)
{
    uint32_t w;

    memcpy(&w, p, 4);
    return w;
}

/* the polygon's corner k (k may pass 3 in a 0x3e-byte polygon) and its normal's component k */
static uint16_t Corner(const uint8_t *poly, int k)
{
    uint16_t c;

    memcpy(&c, poly + 0x30 + k * 2, 2);
    return c;
}

static double Normal(const uint8_t *poly, int k)
{
    double d;

    memcpy(&d, poly + 0x16 + k * 8, 8);
    return d;
}

static void Upper(char *text)
{
    for (; *text != '\0'; text++)
        if (*text >= 'a' && *text <= 'z')
            *text = (char)(*text - 'a' + 'A');
}

static int CompareNoCase(const char *a, const char *b)
{
    for (;; a++, b++) {
        int ca = (unsigned char)*a, cb = (unsigned char)*b;

        if (ca >= 'A' && ca <= 'Z')
            ca += 'a' - 'A';
        if (cb >= 'A' && cb <= 'Z')
            cb += 'a' - 'A';
        if (ca != cb || ca == 0)
            return ca - cb;
    }
}

LookNode *Look_Find(const char *name, LookNode *const *table);         // lib3d_model.cpp
void NameGroup_Ensure(MltRecord *material, TltRecord *look);           // lib3d_model.cpp

/*
 * FUNCTION: HGSHELL 0x10059083: one object of a .WTB file at base + *offset into *out (a new model when null, else a
 * new block of it), as 1.2's shell had it: unlike the sim's (HGSIM
 * 0x100e2aa3) it has no texture setting (every object textured: NameGroup_Ensure for each new look), no WTB log, and
 * its errors go to the shell's empty error routine (0x10178fee). Each polygon's look found (the three most recent,
 * else the texture look list; the default look for SOL_ / POF_ / EYE_ / DUM_ objects and for a missing one), its
 * material (the material list, else the default material), its kind word from them, its corners; kind-4 materials
 * colour the corners; a textured triangle marks which way its texture table runs. *offset moves past the object;
 * 0, or -1 with the status [0x10248d28] -2 (no object, no memory, a bad checksum) or -9 (no polygon).
 */
static int Wtb_ReadObject(uint8_t *base, uint32_t *offset, ModelObject **out)
{
    char name[17];
    WtbHeader *hdr;
    uint8_t *verts;
    uint8_t *polys;
    uint8_t *poly;
    uint8_t *tail = nullptr;
    uint32_t total = 0;
    uint32_t key;
    int32_t sum = 0;
    int special = 0;
    int32_t skip = 0;
    int k;
    MltRecord *material = g_l3d.listBlockA;
    TltRecord *look = g_l3d.listBlockB;

    name[16] = '\0';    /* the port's: a 16-character name ends there (1.2's strncpy left it open) */
    g_l3d.wtbDefaultMaterial = g_l3d.listBlockB;
    g_l3d.wtbKind2 = 0;
    g_l3d.wtbKind1 = 0;
    hdr = reinterpret_cast<WtbHeader *>(base + *offset);
    if (hdr->magic != 0x4f425457u) {
        g_l3d.wtbStatus = 0xfffffffeu;
        return -1;
    }
    if ((hdr->kind & 0xcfff) == 1) {
        g_l3d.wtbKind2 = 0;
        g_l3d.wtbKind1 = 1;
    } else if ((hdr->kind & 0xcfff) == 2) {
        g_l3d.wtbKind1 = 0;
        g_l3d.wtbKind2 = 1;
    } else {
        g_l3d.wtbKind1 = 0;
        g_l3d.wtbKind2 = 0;
    }
    if (hdr->name[0] > 0x80) {
        for (int i = 0; i < 0x10; i++)
            hdr->name[i] = (uint8_t)(0x100 - (int32_t)(int8_t)hdr->name[i]);
    }
    strncpy(name, reinterpret_cast<const char *>(hdr->name), 0x10);
    Upper(name);
    if (name[3] == '_' && (strncmp(name, "SOL_", 4) == 0 || strncmp(name, "POF_", 4) == 0 ||
                           strncmp(name, "EYE_", 4) == 0 || strncmp(name, "DUM_", 4) == 0))
        special = 1;
    key = g_l3d.wtbKey;
    verts = base + *offset + sizeof(WtbHeader);
    polys = verts + (int32_t)hdr->vertexCount * (int32_t)sizeof(WtbVertex);
    poly = polys;
    for (k = hdr->polyCount; k-- != 0;) {
        uint32_t n = reinterpret_cast<WtbPoly *>(poly)->count;

        total += n * 4;
        poly += n < 5 ? 0x38 : 0x3e;
    }
    if (*out == nullptr) {
        *out = Model_NewBlockRecord(hdr->vertexCount, hdr->polyCount, total, &tail);
        if (*out == nullptr) {
            g_l3d.wtbStatus = 0xfffffffeu;
            return -1;
        }
        strncpy((*out)->name, name, 0x10);
        Model_SetBlockWord(*out, key);
    } else if (Model_NewBlock(*out, FloatOf(g_l3d.wtbKey), hdr->vertexCount, hdr->polyCount, total, &tail) ==
               nullptr) {
        g_l3d.wtbStatus = 0xfffffffeu;
        return -1;
    }
    for (int i = 0; i < hdr->vertexCount; i++) {
        WtbVertex v;
        float pos[3];

        memcpy(&v, verts + i * sizeof(WtbVertex), sizeof(v));
        pos[0] = (float)((double)v.pos[0] * (double)g_l3d.wtbScale[0] + (double)g_l3d.wtbOffset[0]);
        pos[1] = (float)((double)v.pos[1] * (double)g_l3d.wtbScale[1] + (double)g_l3d.wtbOffset[1]);
        pos[2] = (float)((double)v.pos[2] * (double)g_l3d.wtbScale[2] + (double)g_l3d.wtbOffset[2]);
        Model_AddPoint(*out, pos[0], pos[1], pos[2], Word(v.word24), Word(v.word28), (float)v.word24[1],
                       (float)v.word24[2], (float)v.word24[3], -(float)v.normal[0], -(float)v.normal[1],
                       -(float)v.normal[2]);
        sum = Fold((int32_t)((uint32_t)sum + (uint32_t)Ftol(((((double)v.pos[0] + (double)v.pos[1]) +
                                                              (double)v.pos[2]) + (double)FloatOf(Word(v.word24))) +
                                                            (double)FloatOf(Word(v.word28)))));
    }
    poly = polys;
    for (int i = 0; i < hdr->polyCount; i++) {
        WtbPoly *wp = reinterpret_cast<WtbPoly *>(poly);
        uint32_t n = wp->count;
        uint32_t step = n < 5 ? 0x38u : 0x3eu;
        uint32_t flags = 0;
        ModelPoly *made;
        ModelPoly *rec;
        const char *lookName;
        int found;

        if (wp->material[0] != '\0')
            Upper(wp->material);    /* 1.2's _strupr ran on to the polygon's terminating zero */
        if (g_l3d.lookListLoadedB == 0 || g_l3d.lookListLoaded == 0)
            Error_10178fee(3, nullptr);
        if (special == 0) {
            lookName = wp->material;
            found = 0;
            for (k = 0; k < 3; k++) {
                TltRecord *recent = g_l3d.wtbRecent[k];

                if (recent == nullptr)
                    break;
                look = recent;
                if (Word(reinterpret_cast<const uint8_t *>(lookName)) ==
                        Word(reinterpret_cast<const uint8_t *>(recent->name)) &&
                    strcmp(lookName, recent->name) == 0) {
                    g_l3d.wtbRecent[k] = g_l3d.wtbRecent[0];
                    g_l3d.wtbRecent[0] = recent;
                    found = 1;
                    break;
                }
            }
        } else {
            lookName = g_l3d.listBlockB->name;
            found = 1;
            look = g_l3d.listBlockB;
        }
        if (found == 0) {
            LookNode *node = Look_Find(lookName, g_l3d.lookList);

            if (node == nullptr) {
                look = g_l3d.listBlockB;
            } else {
                look = reinterpret_cast<TltRecord *>(node->data);
                g_l3d.wtbRecent[2] = g_l3d.wtbRecent[1];
                g_l3d.wtbRecent[1] = g_l3d.wtbRecent[0];
                g_l3d.wtbRecent[0] = look;
            }
        }
        if (look->mlt == nullptr) {
            LookNode *node = Look_Find(look->material, g_l3d.lookItems);

            if (node != nullptr)
                material = reinterpret_cast<MltRecord *>(node->data);
            look->mlt = material;
        } else {
            material = look->mlt;
        }
        if (look->slot == 0xffffffffu) {
            NameGroup_Ensure(material, look);
            if (g_l3d.testTextureRock == 0x1ff && CompareNoCase(wp->material, "Solid Rock") == 0)
                g_l3d.testTextureRock = look->slot - 0x100;
            if (g_l3d.testTextureSand == 0x1ff && CompareNoCase(wp->material, "Solid Sand") == 0)
                g_l3d.testTextureSand = look->slot - 0x100;
        }
        switch (material->kind) {
        case 0:
        case 1:
        case 4:
            flags |= (uint32_t)material->kind << 12 | material->word44 << 8 | material->word48 << 4;
            break;
        case 2:
        case 5:
        case 6:
        case 7:
            flags |= (uint32_t)material->kind << 12 | material->word44 << 8 | (look->slot - 0x100);
            break;
        case 3:
            flags |= (uint32_t)material->kind << 12 | look->slot << 4;
            break;
        case 8:
            flags |= 0xb000u | material->word44 << 8 | (look->slot - 0x100);
            break;
        case 9:
            flags |= 0xc000u | material->word44 << 8 | (look->slot - 0x100);
            break;
        case 10:
            flags |= 0xd000u | material->word44 << 8 | (look->slot - 0x100);
            break;
        case 11:
            flags |= 0xe000u | material->word44 << 8 | (look->slot - 0x100);
            break;
        default:
            break;
        }
        made = Model_AddFace(*out, (uint16_t)flags, tail);
        if (made == nullptr) {
            g_l3d.wtbStatus = 0xfffffff7u;
            return -1;
        }
        made->worldNormal[0] = -(float)Normal(poly, 0);
        made->normal[0] = made->worldNormal[0];
        made->worldNormal[1] = -(float)Normal(poly, 1);
        made->normal[1] = made->worldNormal[1];
        made->worldNormal[2] = -(float)Normal(poly, 2);
        made->normal[2] = made->worldNormal[2];
        tail += n * 4;
        for (k = 0; k < (int32_t)n; k++) {
            Model_AddByte(*out, made, (uint8_t)Corner(poly, k));
            sum = (int32_t)((uint32_t)sum + Corner(poly, k));
        }
        for (k = (int32_t)n; k < 4; k++)
            sum = (int32_t)((uint32_t)sum + Corner(poly, k));
        sum = Fold((int32_t)((uint32_t)sum + wp->sum10 + n));
        rec = MeshPolys((*out)->block) + i;
        if (material->kind == 4) {
            SceneVertex *meshVerts = MeshVerts((*out)->block);

            for (k = 0; k < (int32_t)rec->count; k++) {
                SceneVertex *vx = meshVerts + PolyCorners(rec)[k];

                vx->colour[0] = (float)((double)material->rgb[0] / 255.0);
                wp->rgb[0] = (uint8_t)Ftol((double)vx->colour[0]);
                vx->colour[1] = (float)((double)material->rgb[1] / 255.0);
                wp->rgb[1] = (uint8_t)Ftol((double)vx->colour[1]);
                vx->colour[2] = (float)((double)material->rgb[2] / 255.0);
                wp->rgb[2] = (uint8_t)Ftol((double)vx->colour[2]);
            }
        } else {
            uint32_t hi = flags & 0xf000;

            if ((hi == 0xb000 || hi == 0xc000 || hi == 0xd000 || hi == 0xe000) && rec->count == 3) {
                SceneVertex *meshVerts = MeshVerts((*out)->block);
                SceneVertex *tri[3];
                int32_t lo = 0x7fffffff, up = (int32_t)0x80000001, atLo = 0, atUp = 0;

                for (k = 0; k < 3; k++)
                    tri[k] = meshVerts + PolyCorners(rec)[k];
                for (k = 0; k < 3; k++) {
                    if ((double)tri[k]->local[2] < (double)lo)
                        lo = Ftol((double)tri[k]->local[2] + 0.5);
                    if ((double)up < (double)tri[k]->local[2])
                        up = Ftol((double)tri[k]->local[2] + 0.5);
                }
                for (k = 0; k < 3; k++) {
                    int32_t t = Ftol((double)tri[k]->local[2] + 0.5);

                    if (t == lo)
                        atLo++;
                    else if (t == up)
                        atUp++;
                }
                if (atLo != atUp && atLo < atUp)
                    rec->flags |= 1;
            }
        }
        skip += (int32_t)step;
        poly += step;
    }
    *offset += sizeof(WtbHeader);
    *offset += (uint32_t)((int32_t)hdr->vertexCount * (int32_t)sizeof(WtbVertex));
    *offset += (uint32_t)skip;
    if (sum != hdr->checksum) {
        g_l3d.wtbStatus = 0xfffffffeu;
        Error_10178fee(0x58, "ReadWTB: Bad Geometry Checksum.");
        return -1;
    }
    Model_UpdateCentre(*out);
    g_l3d.wtbStatus = 0;
    return 0;
}

/* FUNCTION: HGSHELL 0x10059011: an object from the WTB data at *offset (while before size) with the mark mask; the
 * model, null when none was read */
static ModelObject *Wtb_Read(uint8_t *data, uint32_t *offset, uint32_t size)
{
    ModelObject *model = nullptr;

    g_l3d.wtbStatus = 0;
    if ((int32_t)*offset < (int32_t)size) {
        if (Wtb_ReadObject(data, offset, &model) == 0 && model != nullptr)
            Model_SetMaskWord(model, g_l3d.wtbMarkMask);
    }
    g_l3d.wtbKey = 0;
    return model;
}

/* FUNCTION: HGSHELL 0x10058d56: the geometry's scale (a value nearer 0 than 1e-7 counts as 1) */
void Wtb_SetScale(float x, float y, float z)
{
    g_l3d.wtbScale[0] = (float)std::fabs((double)x) >= 1e-07f ? x : 1.0f;
    g_l3d.wtbScale[1] = (float)std::fabs((double)y) >= 1e-07f ? y : 1.0f;
    g_l3d.wtbScale[2] = (float)std::fabs((double)z) >= 1e-07f ? z : 1.0f;
}

/* FUNCTION: HGSHELL 0x1005a068: a model from a whole WTB resource (scale 1, the first object; its flags 0x100);
 * *size the model record's size (0xb4) */
ModelObject *Wtb_LoadModel(void *data, uint32_t *size)
{
    uint32_t offset = 0;
    ModelObject *model;

    Wtb_SetScale(1.0f, 1.0f, 1.0f);
    model = Wtb_Read(static_cast<uint8_t *>(data), &offset, *size);
    if (model != nullptr)
        model->flags = 0x100;
    *size = 0xb4;
    return model;
}

} // namespace Lib3d
