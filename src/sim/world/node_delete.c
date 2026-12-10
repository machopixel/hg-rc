#include "node_delete.h"
#include "../util/util.h"
#include "model_get.h"
#include "../fx/node_set.h"

// FUNCTION: HGSIM 0x100b5b76
void __cdecl Node_DeleteTree(NodePtr obj)
{
    void *callback = 0;

    if (obj == 0)
        return;
    if (Node_Object(obj) != 0)
        callback = ((uint8_t *)(uintptr_t)Obj_Delete);
    Node_DetachTree(obj, (void(__cdecl *)(void *))(callback));
}
