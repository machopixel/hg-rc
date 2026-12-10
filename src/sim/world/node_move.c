#include "../gear/camera_set.h"
#include "../data/scenenode.h"
#include "../ai/ai_defs.h"
#include "../data/renderstate.h"
#include "../data/records9.h"
#include "node_move.h"

// FUNCTION: HGSIM 0x100a9d7c
void __cdecl Node_MoveLocal(NodePtr obj, float dx, float dy, float dz)
{
    obj->local.m[9].f32 = (float)((double)obj->local.m[9].f32 + (double)dx);
    obj->local.m[10].f32 = (float)((double)obj->local.m[10].f32 + (double)dy);
    obj->local.m[11].f32 = (float)((double)obj->local.m[11].f32 + (double)dz);
    obj->flags = obj->flags | 1u;
}
