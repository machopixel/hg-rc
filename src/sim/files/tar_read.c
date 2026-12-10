#include "../ai/ai_entry.h"
#include "../data/records9.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../ai/unit_can_2.h"
#include "../ai/ai_check.h"
#include "../ai/ai_set.h"
#include "../ai/entry_farther.h"
#include "../ai/mono_show.h"
#include "../ai/image_load.h"
#include "../ai/image_free.h"
#include "../ai/entry_nearest.h"
#include "../world/str_compare.h"
#include "../ai/ai_defs.h"
#include "../world/bits_of.h"
#include "../ai/ai_fire.h"
#include "../ai/entry_collect.h"
#include "../ai/ai_state.h"
#include "../hud/hud_draw_7.h"
#include "../ai/ai_state_2.h"
#include "../data/states.h"
#include "../data/sim9.h"
#include "../data/strings9.h"
#include "../crt/str_compare.h"
#include "tar_read.h"
#include "../util/str_parse.h"
static const char g_strUstar[8] = "ustar  ";  /* ustar   (was 0x10151ce8) */

// FUNCTION: HGSIM 0x100c6c39
void __cdecl Tar_ReadHeader(const char *header, void *rec, uint32_t *gnu)
{
    TarStat *out = (TarStat *)rec;

    out->mode = Str_ParseOctal(8, header + 0x64);
    out->mtime = Str_ParseOctal(0xc, header + 0x88);
    out->size = Str_ParseOctal(0xc, header + 0x7c);
    if (Str_Compare(header + 0x101, (g_strUstar)) == 0) {
        *gnu = 1;
        out->gnu0 = 0;
    } else {
        *gnu = 0;
        out->uid = Str_ParseOctal(8, header + 0x6c);
        out->gid = Str_ParseOctal(8, header + 0x74);
        out->gnu0 = 0;
    }
}
