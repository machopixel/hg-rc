#include "animplayer_release.h"
#include "../data/animplayer.h"
#include "../util/access.h"
#include "../files/res_collect.h"
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "../../platform/force.h"
#include "../../platform/plat.h"
#include "../data/force.h"
#include "../data/views.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"

// FUNCTION: HGSIM 0x100481dd
void __cdecl AnimPlayer_ReleaseOne(int index)
{
    if (index >= 0) {
        AnimPlayer_Release(index);
        return;
    }
    for (index = 0; index < 7; index++)
        AnimPlayer_Release(index);
}

// FUNCTION: HGSIM 0x1004821c
void __cdecl AnimPlayer_Release(int index)
{
    AnimPlayer **slot = &g_animPlayers[index];
    AnimPlayer *rec = *slot;

    if (rec != 0) {
        if (rec->shape != 0)
            Res_Unuse((int)(rec->item + g_language), (const void *)FILE_EXT(FX_SHP));
        Hg_HeapFree(g_heapCurrent, 1, rec);
        *slot = 0;
    }
}
