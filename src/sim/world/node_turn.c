#include "node_turn.h"
#include "../data/shots.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "../data/units.h"
#include "../data/scenenode.h"
#include "../fx/node_set.h"
#include "node_find.h"
#include "node_world.h"
#include "node_set.h"
#include "node_set_2.h"
#include "node_set_3.h"
#include "../util/access.h"
#include "bits_of.h"
#include "../util/util.h"
#include "../view/mat3x4_invert.h"
#include "model_radius.h"
#include "collide_nearest.h"
#include "../weapon/gear_explode.h"
#include "str_compare.h"
#include "../crt/crt_double.h"
#include "matrix_to.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "../gear/model_radius.h"
#include "../misc/matrix_to.h"
#include "../util/mat3_orthonormalise.h"
static const float g_renderTenB = 10.0f;  /* (was 0x1012baa0) */


// FUNCTION: HGSIM 0x100aa64a
void __cdecl Node_UpdateWorld(NodePtr node)
{
    MdlPtr obj;
    NodePtr child;

    node->flags &= ~1u;
    if (node->parent != 0) {
        Node_RebuildLocal(node);
        Mat3x4_Multiply(M34F((node->parent)->world), M34F(node->local), M34F(node->world));
    } else {
        Node_RebuildLocal(node);
        Mem_Move(NADDR(node, world), NADDR(node, local), sizeof(Mat34));
    }
    node->flags |= 0x8000;
    obj = node->object;
    if (obj != 0) {
        Obj_TransformVectors(obj, M34F(node->world));
        obj->owner = node;
    }
    for (child = node->firstChild; child != 0; child = child->next)
        Node_UpdateWorld(child);
}

// FUNCTION: HGSIM 0x100aaa08
void __cdecl Node_Reparent(NodePtr node, NodePtr parent)
{
    float inverse[12];

    if (node->parent != 0)
        Node_Detach(node);
    node->parent = parent;
    node->next = parent->firstChild;
    parent->firstChild = node;
    Node_RebuildWorldOnce(parent);
    Mat3x4_InvertRigid(M34F(parent->world), inverse);
    Node_RebuildLocal(node);
    Mat3x4_Multiply(inverse, M34F(node->world), M34F(node->local));
    Matrix_ToQuat(M34F(node->local), &node->localQuat[0].f32);
    node->flags |= 0x4000;
    node->flags &= ~1u;
    parent->flags |= 1;
    node->object->level = parent->object->level;
    Node_Update(parent);
}

// FUNCTION: HGSIM 0x100aafe4
void __cdecl Node_RemoveKey(NodePtr node, uint32_t key)
{
    if (node == 0)
        return;
    Node_RemoveKey(node->next, key);
    if (node->object != 0 && node->object->key == key) {
        Node_FreeTree(node->firstChild);
        Node_Free(node);
    } else {
        Node_RemoveKey(node->firstChild, key);
    }
}

#define STEP ((int32_t)g_nodeWalk.step)

// FUNCTION: HGSIM 0x100a9300
void __cdecl Follower_Place(NodePtr node)
{
    const MeshBlock *model;
    const SceneVertex *v;
    float minX = Float_OfBits(0x7f7fc99eu), minZ = Float_OfBits(0x7f7fc99eu);
    float maxX = Float_OfBits(0xff7fc99eu), maxZ = Float_OfBits(0xff7fc99eu);
    int32_t n, w, h, q;

    if (node == 0 || node->object == 0)
        return;
    model = node->object->firstBlock;
    if (model == 0)
        return;
    for (n = model->vertexCount.s16, v = MESH_VERTS(model); n-- != 0; v++) {
        if (v->local[0].f32 > maxX)
            maxX = v->local[0].f32;
        if (v->local[2].f32 > maxZ)
            maxZ = v->local[2].f32;
        if (!(v->local[0].f32 >= minX))
            minX = v->local[0].f32;
        if (!(v->local[2].f32 >= minZ))
            minZ = v->local[2].f32;
    }
    w = Render_Ftol((double)maxX - (double)minX);
    h = Render_Ftol((double)maxZ - (double)minZ);
    if (h > w)
        w = h;
    if (w <= 0)
        return;
    q = node->firstChild == 0 ? w / 3 : w;
    g_nodeWalk.step = ((uint32_t)(q / 0x4000) + 1) << 14;
    g_nodeWalk.hasParent = node->firstChild == 0 ? 0 : 1;
    g_nodeWalk.halfStep = (uint32_t)((int32_t)(g_nodeWalk.step + (uint32_t)(STEP >> 3)) >> 1);
    g_nodeRoot = (NodePtr)node;
    g_nodeWalk.walkOn = 1;
    g_nodeTrack = 1;
    g_nodeWalk.walkDone = 0;
    g_nodeWalk.centreZ = 0;
    g_nodeWalk.centreX = 0;
    g_nodeWalk.gridZ = 0;
    g_nodeWalk.gridX = 0;
    Node_UnlinkTree(node);
    Node_UnlinkCellsTree(node);
}

/* (v + half) / step with half = step / 2 toward the sign of v: the nearest cell. */
static int32_t NearestCell(int32_t v)
{
    int32_t half = v >= 0 ? STEP >> 1 : (int32_t)(0u - (uint32_t)STEP) >> 1;

    return (int32_t)((uint32_t)v + (uint32_t)half) / STEP;
}

// FUNCTION: HGSIM 0x100a94fa
void __cdecl Follower_Update(void)
{
    int32_t cx, cz, gx, gz;
    NodePtr node;

    if (g_nodeTrack == 0 || g_nodeWalk.walkOn == 0)
        return;
    cx = Render_Ftol(g_camera->x);
    cz = Render_Ftol(g_camera->z);
    if (g_nodeWalk.hasParent != 0) {
        int32_t dx = Math_AbsInt_101003d0((int)((uint32_t)cx - g_nodeWalk.centreX));
        int32_t dz = Math_AbsInt_101003d0((int)((uint32_t)cz - g_nodeWalk.centreZ));

        if (dx > ((int32_t)g_nodeWalk.halfStep) || dz > ((int32_t)g_nodeWalk.halfStep)) {
            gx = NearestCell(cx);
            gz = NearestCell(cz);
        } else {
            gx = ((int32_t)g_nodeWalk.gridX);
            gz = ((int32_t)g_nodeWalk.gridZ);
        }
    } else {
        gx = cx / STEP;
        gz = cz / STEP;
    }
    if (g_nodeWalk.walkDone == 0) {
        Node_RelinkMovedTree(g_nodeRoot);
        g_nodeWalk.walkDone = 1;
    }
    if (gx != ((int32_t)g_nodeWalk.gridX) || gz != ((int32_t)g_nodeWalk.gridZ)) {
        g_nodeWalk.centreX = (uint32_t)gx * (uint32_t)STEP;
        g_nodeWalk.centreZ = (uint32_t)gz * (uint32_t)STEP;
        node = g_nodeRoot;
        if (node != 0) {
            Node_RelinkMovedTree(node);
            Node_SetLocalPosition(g_nodeRoot, Bits_OfFloat((float)((int32_t)g_nodeWalk.centreX)), 0,
                         Bits_OfFloat((float)((int32_t)g_nodeWalk.centreZ)));
            Node_Update(g_nodeRoot);
        }
    }
    g_nodeWalk.gridX = (uint32_t)gx;
    g_nodeWalk.gridZ = (uint32_t)gz;
}

// FUNCTION: HGSIM 0x100ac001
void __cdecl Attach_UpdateAll(void)
{
    int32_t removed = 0;
    AttachItem *e;
    int32_t i;

    if (g_attachList.first == 0 || g_attachList.last == 0 || g_listCount == 0)
        return;
    for (e = g_attachList.first; e != 0; e = e->next) {
        switch (e->kind) {
        case 1: {
            UnitPtr src = UPTR(e->source);   /* kind 1: the entry holds a unit */

            e->pos[0] = src->posX.u32;
            e->pos[1] = Bits_OfFloat((float)((double)src->at07c.f32 + (double)g_renderTenB));
            e->pos[2] = src->posZ.u32;
            Node_SetLocalPosition(e->node, e->pos[0], e->pos[1], e->pos[2]);
            Node_Update(e->node);
            break;
        }
        case 2: {
            const void *src = e->source;
            uint32_t x, y, z;

            Node_GetPosition(((const ShotRecord *)src)->node, &x, &y, &z);   /* kind 2: a shot (Weapon_LaunchMissile) */
            e->pos[0] = x;
            e->pos[1] = Bits_OfFloat((float)Cell_TestPoint(Float_OfBits(x), 0.0f, Float_OfBits(z)));
            e->pos[2] = z;
            Node_SetLocalPosition(e->node, e->pos[0], e->pos[1], e->pos[2]);
            Node_Update(e->node);
            break;
        }
        case 6:
            e->value28 += g_frameTime;
            if ((int32_t)e->value28 >= (int32_t)e->value20) {
                if (removed < 0x40) {
                    ((u32a *)g_attachList.removed)[removed] = e->index;
                    removed++;
                }
            } else {
                int32_t left = (int32_t)(e->value20 - e->value28 * 2u);
                double v = W7O_CALL_100fcb70_A((double)left * (double)Float_OfBits(e->value24) /
                                               (double)(int32_t)e->value20);

                e->range = Bits_OfFloat((float)((double)Float_OfBits(e->value24) - v));
            }
            break;
        default:
            break;
        }
    }
    for (i = 0; i < removed; i++)
        Attach_Unlink((int)((u32a *)g_attachList.removed)[i]);
}
