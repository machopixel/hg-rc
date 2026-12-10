#include "../fx/fx_step.h"
#include "../data/settings.h"
#include "../data/units.h"
#include "settings_get.h"
#include "../fx/fx_new.h"
#include "settings_set.h"
#include "../util/access.h"
#include "../gear/sound_pan.h"
#include "../weapon/obj_box.h"
#include "../world/camera_load.h"
#include "../hud/fx_draw.h"
#include "cache_load.h"
#include "../view/detail.h"
#include "../data/effects.h"
#include "../data/views.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "settings_apply_2.h"
#include "settings_set_3.h"

// FUNCTION: HGSIM 0x10098721
int32_t __cdecl Settings_ApplyAll(const void *unused1, const void *unused2)
{
    (void)unused1;
    (void)unused2;
    if (g_settingsRecord != 0) {
        View_SetTextures(1, SETREC->textures);
        View_SetTerrainTextures(1, SETREC->terrainTextures);
        Settings_SetDetail(1, (int)SETREC->detail);
        Settings_SetModel(1, SETREC->model);
        Settings_SetParticles(1, SETREC->particles);
        Settings_SetLights(1, (int)SETREC->lights);
        Settings_SetShadows(1, (int)SETREC->shadows);
    }
    return 1;
}
