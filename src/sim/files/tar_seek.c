#include "../ai/ai_aim_2.h"
#include "../data/tararchive.h"
#include "../data/crtstream.h"
#include "../data/units.h"
#include "../ai/image_load.h"
#include "../ai/audio_mission.h"
#include "../util/access.h"
#include "../crt/crt_f_2.h"
#include "../ai/ai_check.h"
#include "../world/bits_of.h"
#include "../ai/mono_show.h"
#include "../ai/hud_draw_2.h"
#include "../data/game9.h"
#include "tar_seek.h"

// FUNCTION: HGSIM 0x100c6f39
int __cdecl Tar_SeekEntry(TarArchive *obj, int idx)
{
    const TarEntry *record;

    if (idx == -1)
        return -1;
    record = &obj->entries[idx];
    if (Crt_FSeek((obj->file), record->offset, 0) != 0)
        return -1;
    return (int)record->size;
}

