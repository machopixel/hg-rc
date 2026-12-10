#include "grid_tree.h"
#include "../util/access.h"
#include "../data/quadnode.h"

// FUNCTION: HGSIM 0x1003218b
int __cdecl Grid_TreeSize(QuadNode *node)
{
    uint32_t size;
    int i;

    if (node == 0)
        return 0;
    size = (uint32_t)node->count * (uint32_t)sizeof(void *) + (uint32_t)sizeof(QuadNode);
    for (i = 0; i < 4; i++)
        size += (uint32_t)Grid_TreeSize(node->children[i]);
    return (int)size;
}
