#include "settings_set.h"
#include "../data/settings.h"
#include "../util/access.h"
#include "../fx/fx_step.h"
#include "../hud/fx_draw.h"
#include "../view/detail.h"
#include "../data/mono.h"
#include "../data/state9.h"

// FUNCTION: HGSIM 0x10098826
void __cdecl Settings_SetParticles(uint32_t unused, uint32_t value)
{
    (void)unused;
    View_SetParticles(value);
    SETREC->particles = value;
}
