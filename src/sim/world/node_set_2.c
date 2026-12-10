#include "../render/node_set.h"
#include "../data/scenenode.h"
#include "../ai/unit_can.h"
#include "../util/access.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "node_set_2.h"

// FUNCTION: HGSIM 0x100a88ff
ProjVertex *__cdecl Poly_PopBlock(void)
{
    ProjVertex *top;

    g_sortTop -= sizeof(ProjVertex);
    top = (ProjVertex *)g_sortTop;     /* the arena hands out its bytes as a vertex */
    top->flags = 0;
    if (g_sortTop - 0xc8 <= g_sortNext)
        g_projOk = 0;
    return top;
}
