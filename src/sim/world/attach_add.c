#include "node_set_3.h"
#include "../data/shots.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "attach_list.h"
#include "../fx/node_set.h"
#include "node_set.h"
#include "../util/util.h"
#include "bits_of.h"
#include "collide_nearest.h"
#include "../view/detail.h"
#include "../data/scene.h"
#include "../data/records10.h"


static float Float_FromBits(uint32_t u)
{
    union { uint32_t u; float f; } v;
    v.u = u;
    return v.f;
}

// FUNCTION: HGSIM 0x100ac21a
int __cdecl Attach_Add(int kind, void *src)
{
    uint32_t result = 0xffffffffu;
    AttachItem *entry;
    NodePtr node;
    MdlPtr obj;

    if (kind >= 0x40 || kind <= 0)
        return -1;
    switch (kind) {
    case 1:
        if (src == 0)
            return -1;
        entry = Attach_Take();
        if (entry == 0)
            break;
        entry->kind = (uint32_t)kind;
        entry->source = src;
        entry->range = 0x447a0000u;           /* 1000.0f */
        result = entry->index;
        node = entry->node;
        obj = node->object;
        obj->bounds[0].radius.u32 = obj->bounds[0].radius.u32;          /* the original reads and rewrites the dword */
        entry->pos[0] = ((UnitPtr)src)->posX.u32;      /* kind 1: a unit */
        obj->bounds[0].world[0].u32 = entry->pos[0];
        entry->pos[1] = ((UnitPtr)src)->at07c.u32;
        obj->bounds[0].world[1].u32 = entry->pos[1];
        entry->pos[2] = ((UnitPtr)src)->posZ.u32;
        obj->bounds[0].world[2].u32 = entry->pos[2];
        obj->bounds[0].local[0].u32 = 0;
        obj->bounds[0].local[1].u32 = 0;
        obj->bounds[0].local[2].u32 = 0;
        Node_RelinkMovedTree(node);
        Node_SetLocalPosition(node, entry->pos[0], entry->pos[1], entry->pos[2]);
        Node_Update(node);
        break;
    case 2: {
        uint32_t x, y, z;

        if (View_SetLights(-1) == 0 || src == 0)
            return -1;
        entry = Attach_Take();
        if (entry == 0)
            break;
        entry->kind = (uint32_t)kind;
        entry->source = src;
        entry->range = 0x44fa0000u;           /* 2000.0f */
        result = entry->index;
        Node_GetPosition(((const ShotRecord *)src)->node, &x, &y, &z);   /* kind 2: a shot */
        node = entry->node;
        obj = node->object;
        obj->bounds[0].radius.u32 = obj->bounds[0].radius.u32;
        entry->pos[0] = x;
        obj->bounds[0].world[0].u32 = x;
        entry->pos[1] = Bits_OfFloat((float)Cell_TestPoint(Float_FromBits(x), 0.0f, Float_FromBits(z)));
        obj->bounds[0].world[1].u32 = entry->pos[1];
        entry->pos[2] = z;
        obj->bounds[0].world[2].u32 = z;
        obj->bounds[0].local[0].u32 = 0;
        obj->bounds[0].local[1].u32 = 0;
        obj->bounds[0].local[2].u32 = 0;
        Node_RelinkMovedTree(node);
        Node_SetLocalPosition(node, entry->pos[0], entry->pos[1], entry->pos[2]);
        Node_Update(node);
        break;
    }
    case 6:
        if (View_SetLights(-1) == 0)
            return -1;
        entry = Attach_Take();
        if (entry == 0)
            break;
        entry->kind = (uint32_t)kind;
        entry->source = 0;
        entry->range = 0x3f800000u;           /* 1.0f */
        result = entry->index;
        node = entry->node;
        obj = node->object;
        obj->bounds[0].radius.u32 = obj->bounds[0].radius.u32;
        entry->pos[0] = 0;
        obj->bounds[0].world[0].u32 = 0;
        entry->pos[1] = 0;
        obj->bounds[0].world[1].u32 = 0;
        entry->pos[2] = 0;
        obj->bounds[0].world[2].u32 = 0;
        obj->bounds[0].local[0].u32 = 0;
        obj->bounds[0].local[1].u32 = 0;
        obj->bounds[0].local[2].u32 = 0;
        Node_RelinkMovedTree(node);
        Node_Update(node);
        break;
    }
    return (int)result;
}

// FUNCTION: HGSIM 0x100ac620
void __cdecl Attach_Set(int index, uint32_t flags, const uint32_t *vals)
{
    AttachItem *rec;

    if (index < 0 || index >= ((int32_t)g_listCount))
        return;
    rec = &g_listItems[index];
    if ((flags & 1) != 0) {
        NodePtr node;

        rec->pos[0] = vals[0];
        rec->pos[1] = vals[1];
        rec->pos[2] = vals[2];
        node = rec->node;
        if (node != 0) {
            MdlPtr obj = node->object;

            if (obj != 0) {
                obj->bounds[0].world[0].u32 = vals[0];
                obj->bounds[0].world[1].u32 = vals[1];
                obj->bounds[0].world[2].u32 = vals[2];
            }
            Node_SetLocalPosition(node, rec->pos[0], rec->pos[1], rec->pos[2]);
            Node_Update(node);
        }
    }
    if ((flags & 2) != 0) {
        rec->value20 = vals[3];
        rec->value28 = 0;
    }
    if ((flags & 4) != 0) {
        rec->value24 = vals[4];
        rec->range = 0x3f800000u;           /* 1.0f */
    }
}
