#include "../ai/unit_anim.h"
#include "../data/gearblock.h"
#include "../ai/unit_can.h"
#include "../ai/hudobj_fill.h"
#include "../ai/audio_mission.h"
#include "../sound/music_resume.h"
#include "../ai/radio_expire.h"
#include "../render/model_get.h"
#include "../world/model_get.h"
#include "mono_clear.h"
#include "../misc/fns_1004.h"
#include "../ai/group_profile.h"
#include "../util/quat_multiply.h"
#include "../fx/vec_length.h"
#include "../fx/fx_free.h"
#include "../misc/fns_100d.h"
#include "../world/str_compare.h"
#include "../misc/math_abs.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "../sound/gdi_set.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../../platform/music.h"
#include "../crt/hg_winheap.h"
#include "../ai/anim_record.h"
#include "../files/crt_f.h"
#include "../ai/unit_pick.h"
#include "../ai/entry_collect.h"
#include "../world/world_interp.h"
#include "../mission/objective_evaluate.h"
#include "../ai/ai_state_2.h"
#include "../ai/cache_clear.h"
#include "../ai/win_aux.h"
#include "../data/shots.h"
#include "../data/mono.h"
#include "../data/netgame.h"
#include "../data/settings.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/units.h"
#include "../crt/crt_f_4.h"
#include "mono_show_6.h"
static const char g_strGPPGName[84] = " GP   P-G                                                                Name   ";  /*  GP   P-G                                          (was 0x10131104) */
static const char g_fmtFmtCFmt22dFmt11dFmt11dFmt11dFmt6710s[36] = "%c%2.2d/%1.1d %1.1d-%1.1d%67.10s";  /* %c%2.2d/%1.1d %1.1d-%1.1d%67.10s (was 0x10131158) */

// FUNCTION: HGSIM 0x10012970
void __cdecl Mono_ShowUnits(void)
{
    char text[0x64];
    int i;

    if (g_monoEnabled != 0)
        Mono_PutText((const char *)((uint8_t *)g_strGPPGName), 0, 3, 0x78);
    for (i = 0; i < g_unitCount; i++) {
        const Unit *u = UNIT(i);
        uint32_t attr;

        Crt_SPrintf(text, (const char *)((uint8_t *)g_fmtFmtCFmt22dFmt11dFmt11dFmt11dFmt6710s), (UnitPtr)(uintptr_t)u != g_selectedUnit ? 0x20 : 0x3e,
                         u->number.s32, u->group.s32, (int)u->byte1b7, (int)u->byte1b6, u->name);
        attr = 7;
        if ((u->gearRec->mode.u32 & 4) == 0)
            attr |= 8;
        if ((int32_t)((uint32_t)u->number.s32 + 4u) < 0x19 && g_monoEnabled != 0)
            Mono_PutText(text, 0, (short)(u->number.s32 + 4), (short)attr);
    }
}
