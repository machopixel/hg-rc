#include "../mission/objective_condition.h"
#include "../data/menus.h"
#include "../data/textpanels.h"
#include "../util/access.h"
#include "../data/objectives.h"
#include "../data/missions.h"
#include "../data/readout.h"
#include "../data/sim9.h"
#include "menu_pop.h"

/* The maps and rows here are g_missions' sides and objectives (data/missions.h). */

// FUNCTION: HGSIM 0x100765a7
void *__cdecl Menu_Pop(void *stack)
{
    TextPanel *tp = (TextPanel *)stack;
    void *result = 0;

    if (tp->depth > 0) {
        if (tp->depth == 1)
            g_panelSlide.order = 0;
        tp->depth = (int32_t)((uint32_t)tp->depth - 1u);
        result = ((void *const *)tp->values)[tp->depth];
    }
    return result;
}
