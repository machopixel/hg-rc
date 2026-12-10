#include "../hud/hudobj_replay.h"
#include "../data/tararchive.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "crt_f.h"
#include "../crt/crt_c.h"
#include "../hud/animplayer_play.h"
#include "../ai/hud_draw_2.h"
#include "../data/game9.h"
#include "../data/hud9.h"
#include "../crt/crt_f_4.h"
#include "tar_close.h"

// FUNCTION: HGSIM 0x100c6e87
void __cdecl Tar_Close(TarArchive *p)
{
    if (p->file != 0)
        Crt_FClose((void *)(p->file));
    Heap_FreeBlock(p);
}
