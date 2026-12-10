#include "../ai/hudobj_fill.h"
#include "../data/soundnames.h"
#include "../ai/nav_remove.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "sound_build.h"

// FUNCTION: HGSIM 0x1001f6c0
void __cdecl Sound_BuildNameTable(void)
{
    const SoundNameSrc *src = SOUND_NAME_SRC(0);
    unsigned i;

    Mem_Fill(SOUND_NAME(0), -1, sizeof(SoundName) * SOUND_NAMES);
    for (i = 0; i < 0x2c; i++, src++) {
        int key = src->key;

        if (key < 1 || key >= 0x4b0)
            continue;
        SOUND_NAME(key)->prio = src->prio;
        SOUND_NAME(key)->limit = src->limit;
        SOUND_NAME(key)->at4 = src->at6;
        SOUND_NAME(key)->at6 = 0;
    }
}
