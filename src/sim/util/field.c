#include "util.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "access.h"
#include "../data/readout.h"

// FUNCTION: HGSIM 0x100a9b4c
void __cdecl Node_SetObject(NodePtr obj, MdlPtr value)
{
    obj->object = value;
    obj->flags |= 1;
}

// FUNCTION: HGSIM 0x100a9b71
MdlPtr __cdecl Node_Object(NodePtr obj)
{
    return obj->object;
}

// FUNCTION: HGSIM 0x100a9cfb
void __cdecl Node_GetPosition(NodePtr obj, uint32_t *a, uint32_t *b, uint32_t *c)
{
    *(u32a *)a = obj->world.m[9].u32;
    *(u32a *)b = obj->world.m[10].u32;
    *(u32a *)c = obj->world.m[11].u32;
}

// FUNCTION: HGSIM 0x100a9d21
void __cdecl Node_GetLocalPosition(NodePtr obj, uint32_t *a, uint32_t *b, uint32_t *c)
{
    *(u32a *)a = obj->local.m[9].u32;
    *(u32a *)b = obj->local.m[10].u32;
    *(u32a *)c = obj->local.m[11].u32;
}

// FUNCTION: HGSIM 0x100a9d47
void __cdecl Node_SetLocalPosition(NodePtr obj, uint32_t a, uint32_t b, uint32_t c)
{
    obj->local.m[9].u32 = a;
    obj->local.m[10].u32 = b;
    obj->local.m[11].u32 = c;
    obj->flags |= 1;
}
