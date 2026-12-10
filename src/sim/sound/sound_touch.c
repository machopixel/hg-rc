#include "../render/render_defs.h"
#include "../data/unitparts.h"
#include "../world/model_get.h"
#include "../util/access.h"
#include "../data/weapons.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "sound_touch.h"

// FUNCTION: HGSIM 0x1000ede4
void __cdecl Sound_TouchStates(void)
{
    SoundState *table = g_soundState;
    int i;

    if (table == 0)
        return;
    /* The loop of the original tests each dword and does nothing either way; the reads are kept so a bad pointer faults as before. */
    for (i = 0; i < 0x10; i++)
        (void)*(volatile uint32_t *)&table->state[i];
}
