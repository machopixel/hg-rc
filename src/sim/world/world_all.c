#include "../view/view.h"
#include "../libm/hg_math.h"
#include "../util/access.h"
#include "bits_of.h"
#include "../hud/render_submit.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"

/* Field of a structure at a byte offset. */

/* Pointers are stored as 32-bit values in the DLL's data. */
#define PTR(v) ((uint8_t *)(uintptr_t)HG_NOT_UNIT(v))

// FUNCTION: HGSIM 0x10087c86
void __cdecl World_AllCells(void)
{
    void **out = g_visibleCells;
    int32_t n = 0;
    int32_t i, j;
    uint8_t *node;

    if (g_world.gridOn == 0) {
        out[0] = g_world.currentCell;
        out[1] = 0;
        return;
    }
    node = PTR(g_world.outsideCell);
    if (node != 0 && ((const CellHead *)node)->objects != 0) {
        out[n] = node;
        out[n + 1] = 0;
        n++;
    }
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            node = PTR(g_world.cells[i][j].head.entry);
            if (node != 0 && ((const CellHead *)node)->objects != 0) {
                out[n] = node;
                out[n + 1] = 0;
                n++;
            }
        }
    }
    out[n] = 0;
}
