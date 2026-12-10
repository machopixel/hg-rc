#include "../gear/model_alloc.h"
#include "../crt/heap_alloc.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "../crt/hg_winheap.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "pack_unload.h"

// FUNCTION: HGSIM 0x100bd1b6
void __cdecl Pack_UnloadUnpackers(void)
{
    /* the original freed the archive's unpacker DLLs here (FreeLibrary of each handle g_pack.unpackers[i].library); the
     * unpackers are ours now and hold nothing (Pack_SetupUnpackers) */
}
