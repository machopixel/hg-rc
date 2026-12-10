#include "../hud/fx_draw.h"
#include "../data/nodecopy.h"
#include "../data/scenenode.h"
#include "node_set_2.h"
#include "../crt/crt_ld12.h"
#include "../crt/crt_control.h"
#include "../util/access.h"
#include "../util/util.h"
#include "bits_of.h"
#include "../crt/hg_winheap.h"
#include "../data/renderconst.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "node_copy.h"

// FUNCTION: HGSIM 0x1009db70
NodeCopy *__cdecl Node_CopyTree(NodePtr node)
{
    NodeCopy *copy;

    if (node == 0)
        return 0;
    copy = (NodeCopy *)Hg_HeapAlloc(g_heapCurrent, 1, sizeof(NodeCopy));
    if (copy == 0)
        return 0;
    copy->node = node;
    copy->parent = node->parent;
    copy->child = Node_CopyTree(node->firstChild);
    copy->next = Node_CopyTree(node->next);
    Node_GetLocalPosition(node, &copy->pos[0], &copy->pos[1], &copy->pos[2]);
    Node_LocalPoint(node, (float *)&copy->turn[0], (float *)&copy->turn[1],
                 (float *)&copy->turn[2]);
    return copy;
}
