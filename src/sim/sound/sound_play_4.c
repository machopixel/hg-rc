#include "obj_free.h"
#include "../util/access.h"
#include "../crt/heap_alloc.h"
#include "../world/cell_insert.h"
#include "../world/node_set_2.h"
#include "../crt/hg_winheap.h"
#include "mono_show.h"
#include "../ai/ai_pick.h"
#include "../weapon/obj_box.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "sound_set.h"

// FUNCTION: HGSIM 0x1000ed25
uint32_t __cdecl Sound_PlayAt3D(uint32_t a0, uint32_t a1, const void *a2, uint32_t a3, uint32_t a4, uint16_t a5, UnitPtr a6)
{
    return Sound_StartNamed(a0, a1, (const char *)(a2), a3, a4, (uint32_t)(a5), a6);
}
