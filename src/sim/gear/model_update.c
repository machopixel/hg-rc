#include "../ai/cache_clear.h"
#include "../data/modelobject.h"
#include "../sound/mono_clear.h"
#include "../ai/fns.h"
#include "../debug/mono_clear.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../ai/ai_target.h"
#include "../sound/mono_show.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/texts.h"
#include "../data/settings.h"
#include "../data/records9.h"
#include "model_bound.h"
#include "model_update.h"

// FUNCTION: HGSIM 0x100094ba
void __cdecl Model_UpdateCentre(MdlPtr obj)
{
    if (obj->block == 0)
        return;
    Model_BoundCentre(obj);
}
