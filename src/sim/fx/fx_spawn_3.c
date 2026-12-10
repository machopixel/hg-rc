#include "../weapon/cache_use.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../world/collide_segment.h"
#include "../world/obj_bounds.h"
#include "../world/cache_dump.h"
#include "../weapon/blast_damage.h"
#include "../weapon/shot_add.h"
#include "../data/records9.h"
#include "fx_spawn.h"
#include "fx_spawn_3.h"

// FUNCTION: HGSIM 0x10024616
uint32_t __cdecl Fx_SpawnSimple(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
    Fx_SpawnEffect(a0, 0, (int32_t)a1, Float_OfBits(a2), Float_OfBits(a3), Float_OfBits(a4), a5, a6, a7, 0, 0, 0);
    return 0;   /* the callee is void; the original gave back its leftover eax, which nothing reads */
}
