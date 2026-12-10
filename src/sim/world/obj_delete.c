#include "model_get.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../util/util.h"
#include "cell_insert.h"
#include "../data/records10.h"
#include "../gear/model_set_3.h"

// FUNCTION: HGSIM 0x10009764
void __cdecl Obj_Remove(MdlPtr obj)
{
    if (obj == 0)
        return;
    Cell_Remove(obj);
    Cell_InsertExtra(obj);
}

// FUNCTION: HGSIM 0x10009787
void __cdecl Obj_Delete(MdlPtr obj)
{
    NodePtr owner = Model_Owner(obj);

    if (owner != 0)
        Node_SetObject(NPTR(owner), 0);
    if (g_lookObject == obj)
        g_lookObject = 0;
    Obj_Remove(obj);
}
