#include "../files/draw_alloc.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../data/scene.h"
#include "../gear/heap_alloc.h"
#include "node_first.h"

// FUNCTION: HGSIM 0x100aa7f1
NodePtr __cdecl Node_FirstChild(NodePtr p)
{
    return p->firstChild;
}
