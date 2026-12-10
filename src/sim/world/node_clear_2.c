#include "node_clear.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../crt/crt_ch.h"
#include "node_turn.h"
#include "../hud/gfx_draw.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/screen9.h"

// FUNCTION: HGSIM 0x100aa5e8
void __cdecl Node_ClearFlagsTree(NodePtr node, uint32_t mask)
{
    NodePtr child;

    if (node->object != 0)
        node->object->flags2 = (uint16_t)(node->object->flags2 & ~mask);
    for (child = node->firstChild; child != 0; child = child->next)
        Node_ClearFlagsTree(NPTR(child), mask);
}

// FUNCTION: HGSIM 0x100aa742
void __cdecl Node_UpdateTree(NodePtr node)
{
    NodePtr child;

    if ((node->flags & 1) != 0) {
        Node_UpdateWorld(node);
        return;
    }
    if (node->firstChild == 0)
        return;
    for (child = node->firstChild; child != 0; child = child->next)
        Node_UpdateTree(NPTR(child));
}

// FUNCTION: HGSIM 0x100aacd5
NodePtr __cdecl Node_FindLevel(NodePtr node, uint32_t id)
{
    NodePtr child;
    void *found;

    if (node->object != 0 && node->object->key == id)
        return node;
    for (child = node->firstChild; child != 0; child = child->next) {
        found = Node_FindLevel(NPTR(child), id);
        if (found != 0)
            return found;
    }
    return 0;
}
