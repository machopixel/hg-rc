#include "node_set_2.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../files/res_collect.h"
#include "model_radius.h"
#include "../fx/data_unscramble.h"
#include "camera_load.h"
#include "../crt/crt_f_2.h"
#include "bits_of.h"
#include "../gear/flashtext_start.h"
#include "node_find.h"
#include "../fx/node_set.h"
#include "../hud/cache_load.h"
#include "../hud/ai_choose.h"
#include "cache_dump.h"
#include "node_turn.h"
#include "world_interp.h"
#include "../data/records10.h"
#include "../gear/model_radius.h"
#include "../util/quat_from.h"
#include "node_set_3.h"

typedef uint32_t(__cdecl *Fn100a7c4c)(uint32_t a);
typedef uint32_t(__cdecl *Fn100282d4)(uint32_t a, int key, const void *name, uint32_t d);
typedef uint32_t(__cdecl *Fn100ba7d5)(uint32_t a, uint32_t b, uint32_t c);
typedef void(__cdecl *Fn100bb2b0)(uint32_t a, uint32_t b);
typedef void(__cdecl *Fn100a9c25)(void *obj);
typedef uint32_t(__cdecl *Fn10060681)(void *p, uint32_t a, uint32_t b, uint32_t c);
typedef void(__cdecl *Fn1006123b)(uint32_t a, uint32_t b, uint32_t c, uint32_t d, void *p);
typedef void(__cdecl *Fn100a9ba7)(uint32_t t);
typedef uint32_t(__cdecl *Fn100fe830)(void *buf, uint32_t size, uint32_t count, uint32_t handle);

// FUNCTION: HGSIM 0x100a9ccf
uint32_t __cdecl Node_LocalPoint(NodePtr obj, float *a, float *b, float *c)
{
    Node_RebuildLocal(obj);
    Mat3_ToAngles((const float *)(NADDR(obj, local)), a, b, c);
    return 0;   /* the callee is void; the original gave back its leftover eax, which nothing reads */
}

// FUNCTION: HGSIM 0x100aa0da
void __cdecl Node_SetRotation(NodePtr obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    Quat_FromAxisAngles(Float_OfBits(a), Float_OfBits(b), Float_OfBits(c), d, (float *)(NADDR(obj, localQuat)));
    obj->flags &= ~0x4000u;
    obj->flags |= 1u;
}

// FUNCTION: HGSIM 0x100aa307
void __cdecl Node_TransformMesh(MdlPtr obj)
{
    MeshBlock *blk = obj->block;
    NodePtr t = obj->owner;

    Node_RebuildWorldOnce(t);
    Model_TransformBlock(blk, (const float *)NADDR(t, world));   /* the owner's world matrix */
    blk->stamp = obj->at09c.u32;
}

// FUNCTION: HGSIM 0x100aa406
void __cdecl Node_UnlinkCellsTree(NodePtr obj)
{
    NodePtr child;

    if (obj->object != 0)
        Cell_Hide(obj->object);
    for (child = obj->firstChild; child != 0; child = child->next)
        Node_UnlinkCellsTree(NPTR(child));
}

// FUNCTION: HGSIM 0x100aa541
void __cdecl Node_SetKeyTree(NodePtr obj, uint32_t v)
{
    NodePtr child;

    if (obj->object != 0)
        obj->object->level = (uint16_t)v;
    for (child = obj->firstChild; child != 0; child = child->next)
        Node_SetKeyTree(NPTR(child), v);
}
