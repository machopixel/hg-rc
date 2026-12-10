#include "settings_apply.h"
#include "../data/settings.h"
#include "../util/access.h"
#include "cell_relink.h"
#include "../fx/fx_step.h"
#include "../data/state9.h"
#include "settings_apply_2.h"

typedef uint32_t(__cdecl *Fn10098721)(uint32_t a, uint32_t b);
typedef void(__cdecl *Fn1008a94d)(uint32_t v);

// FUNCTION: HGSIM 0x10098710
uint32_t __cdecl Settings_Apply(void)
{
    return Settings_ApplyAll(0, 0);
}
