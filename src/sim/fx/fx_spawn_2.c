#include "../misc/fx_spawn.h"
#include "../data/fadeslot.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../world/bits_of.h"
#include "../ai/unit_pick.h"
#include "../ai/image_free.h"
#include "../weapon/blast_damage.h"
#include "../weapon/obj_box.h"
#include "../world/grid_quad.h"
#include "../files/camera_mode.h"
#include <string.h>
#include "../data/shots.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "fx_spawn.h"
#include "fx_spawn_2.h"

typedef void(__cdecl *Call12Fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                uint32_t, uint32_t, uint32_t, uint32_t);

// FUNCTION: HGSIM 0x10024684
void __cdecl Fx_SpawnShake(uint32_t a1, UnitPtr a2)
{
    g_effectView.blastObject = a2;
    Fx_SpawnEffect((uint32_t)-2, 0, a1, Float_OfBits(0), Float_OfBits(0), Float_OfBits(0), 0, 0, 0, 0, 0, 0);
}
