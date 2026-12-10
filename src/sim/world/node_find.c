#include "node_find.h"
#include "../data/mesh.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../util/quat_multiply.h"
#include "../util/access.h"
#include "../files/crt_str.h"
#include "bits_of.h"
#include "../gear/flashtext_start.h"
#include "matrix_to.h"
#include "../render/archive_item.h"
#include "node_set_3.h"
#include "../data/records9.h"
#include "../crt/crt_str_2.h"
#include "../misc/matrix_to.h"
#include "../util/quat_from.h"


// FUNCTION: HGSIM 0x100a6414
int __cdecl Poly_FacesCamera(const ModelPoly *a, const SceneVertex *table)
{
    const ModelPoly *poly = a;
    const SceneVertex *entry = &table[POLY_CORNERS(poly)[0]];
    uint32_t v1 = poly->normal[0].u32;
    uint32_t v2 = poly->normal[1].u32;
    uint32_t v3 = poly->normal[2].u32;
    uint32_t e0 = entry->local[0].u32;
    uint32_t e1 = entry->local[1].u32;
    uint32_t e2 = entry->local[2].u32;

    return Render_PlaneTest(Float_OfBits(e0), Float_OfBits(e1), Float_OfBits(e2), Float_OfBits(v1), Float_OfBits(v2), Float_OfBits(v3));
}

// FUNCTION: HGSIM 0x100a9ba7
void __cdecl Node_RebuildWorldOnce(NodePtr obj)
{
    uint32_t save0;
    uint32_t save1;
    uint32_t save2;

    if ((obj->flags & 0x8000) != 0)
        return;
    save0 = obj->world.m[9].u32;
    save1 = obj->world.m[10].u32;
    save2 = obj->world.m[11].u32;
    Quat_ToMatrix((const float *)(NADDR(obj, worldQuat)), (float *)(NADDR(obj, world)));
    obj->world.m[9].u32 = save0;
    obj->world.m[10].u32 = save1;
    obj->world.m[11].u32 = save2;
    obj->flags = obj->flags | 0x8000;
}

// FUNCTION: HGSIM 0x100aa127
void __cdecl Node_Rotate(NodePtr obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    float q[4];

    Quat_FromAxisAngles(Float_OfBits(a), Float_OfBits(b), Float_OfBits(c), d, q);
    Quat_Multiply(q, (const float *)(NADDR(obj, localQuat)), (float *)(NADDR(obj, localQuat)));
    obj->flags = obj->flags & 0xffffbfffu;
    obj->flags = obj->flags | 1u;
}

// FUNCTION: HGSIM 0x100aae0f
NodePtr __cdecl Node_FindByNameNoCase(NodePtr node, const char *name)
{
    void *found = 0;

    if (node != 0) {
        if (Crt_StrStr(node->name, name) != 0) {
            found = node;
        } else {
            found = Node_FindByNameNoCase(node->firstChild, name);
            if (found == 0)
                found = Node_FindByNameNoCase(node->next, name);
        }
    }
    return found;
}

// FUNCTION: HGSIM 0x100aadaa
NodePtr __cdecl Node_FindByKeyName(NodePtr node, const char *key)
{
    void *found = 0;

    if (node != 0) {
        if (U32(node->name, 4) == U32(key, 0)) {
            found = node;
        } else {
            found = Node_FindByNameNoCase(node->firstChild, key);
            if (found == 0)
                found = Node_FindByNameNoCase(node->next, key);
        }
    }
    return found;
}

// FUNCTION: HGSIM 0x100ab0d6
void __cdecl Node_FindLevelReverse(NodePtr node, int level)
{
    if (node == 0 || level < 1)
        return;
    Node_FindLevelReverse(node->next, level);
    if (node->object != 0 && node->object->key == (uint32_t)level) {
        g_levelNodes.object = node->parent;
        Node_Detach(node);
        g_levelNodes.published = node;
        return;
    }
    Node_FindLevelReverse(node->firstChild, level);
}
