#include "../gear/node_rotate.h"
#include "../data/scenenode.h"
#include "../util/quat_multiply.h"
#include "../util/access.h"
#include "node_rotate.h"

// FUNCTION: HGSIM 0x100aa1de
void __cdecl Node_RotateLocalPre(NodePtr obj, const float *q)
{
    float *rot = (float *)(NADDR(obj, localQuat));

    Quat_Multiply(q, rot, rot);
    obj->flags = obj->flags & 0xffffbfffu;
    obj->flags = obj->flags | 1;
}

// FUNCTION: HGSIM 0x100aa227
void __cdecl Node_RotateLocalPost(NodePtr obj, const float *q)
{
    float *rot = (float *)(NADDR(obj, localQuat));

    Quat_Multiply(rot, q, rot);
    obj->flags = obj->flags & 0xffffbfffu;
    obj->flags = obj->flags | 1;
}
