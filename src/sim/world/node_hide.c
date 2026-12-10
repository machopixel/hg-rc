#include "node_hide.h"
#include "node_world.h"
#include "node_set.h"
#include "node_set_2.h"

// FUNCTION: HGSIM 0x10029b1f
void __cdecl Node_Hide(NodePtr node)
{
    if (node == 0)
        return;
    Node_UnlinkTree(node);
    Node_UnlinkCellsTree(node);
    Node_Update(node);
}
