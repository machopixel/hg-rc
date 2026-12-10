#include "../files/camera_mode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../misc/fns_1004.h"
#include "../view/camera_path.h"
#include "../view/camera_ground.h"
#include "../view/camera_reset.h"
#include "../view/camera_path_2.h"
#include "../view/camera_mode.h"
#include "../gfx/resource_load.h"
#include "../fx/vec_length.h"
#include "../gear/sound_pan.h"
#include "../world/node_turn.h"
#include "../world/bits_of.h"
#include "net_send.h"
#include "../gear/anim_pick.h"
#include "../ai/damage_object.h"
#include "../gear/obj_tree.h"
#include "../data/camera.h"
#include "../data/collide.h"
#include "../data/input.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "net_on_9.h"
#include "../sound/sound_pan.h"
#include "../util/vec_length.h"
#include "../weapon/damage_object.h"
static const char g_sndNameAfxHgCoo[12] = "AFXHGCOO";  /* "AFXHGCOO" (was 0x1013adf8) */
static const float g_netMinus10000 = -10000.0f;  /* (was 0x1011153c) */
static const float g_net6 = 6.0f;  /* (was 0x10111544) */
static const float g_net25 = 25.0f;  /* (was 0x10111538) */
static const float g_net150 = 150.0f;  /* (was 0x10111540) */

// FUNCTION: HGSIM 0x1004170e
void __cdecl Net_OnPosition(const uint8_t *pkt, int index)
{
    GearPtr unit;
    double len;
    float vol;

    if (g_w34NetOver != 0)          /* 1.2 (0x100354eb): ignored once the game is over */
        return;

    if (((s32a)g_playerSelf) == index)
        return;
    if (PTRTAB(index) == 0)
        return;
    unit = UNIT(index)->gearRec;
    g_collide.push[0].f = (float)((double)S32(pkt, 2) * (double)g_netOneOver65536);
    g_collide.push[1].f = (float)((double)S32(pkt, 6) * (double)g_netOneOver65536);
    g_collide.push[2].f = (float)((double)S32(pkt, 0xa) * (double)g_netOneOver65536);
    unit->at554[0] = (float)((double)S32(pkt, 0xe) * (double)g_netOneOver65536);
    unit->at554[1] = (float)((double)S32(pkt, 0x12) * (double)g_netOneOver65536);
    unit->at554[2] = (float)((double)S32(pkt, 0x16) * (double)g_netOneOver65536);
    len = Vec_Length(unit->at554[0], unit->at554[1], unit->at554[2]);
    vol = (float)len;
    if (len > (double)g_net25)
        vol = 25.0f;
    vol = (float)((double)g_netMinus10000 * (double)vol / (double)g_net150 / (double)g_net6);
    Sound_PlayNamedSlot(g_sndNameAfxHgCoo, (uint32_t)Render_Ftol(vol), 0, 5, 0x32);   /* "AFXHGCOO" */
    Damage_UnitCollision(UNIT(g_playerSelf)->gearRec, UNIT(index)->gearRec);
}
