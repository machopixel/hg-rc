#include "../gfx/resource_load.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "camera_ground.h"
#include "camera_mode.h"
#include "../misc/fns.h"
#include "../net/net_dp.h"
#include "../world/node_set_3.h"
#include "../world/str_compare.h"
#include "../net/net_send.h"
#include "../ai/unit_pick.h"
#include "../hud/hud_draw_9.h"
#include "../weapon/damage_part.h"
#include "../data/camera.h"
#include "../data/input.h"
#include "../world/bits_of.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../util/value_move_2.h"
#include "../util/ramp_start.h"

// FUNCTION: HGSIM 0x10045308
void __cdecl Camera_ModeOrbit(float *a, float *b, uint32_t *c, uint32_t *d, uint32_t *e, uint32_t *f)
{
    float x, y;

    Camera_TargetPoint((uint32_t *)a, (uint32_t *)b, c, d, e, f);
    if (g_missionOver == 0) {
        g_cameraState.modes.offsetB.target = Bits_OfFloat(g_playerControls.pilotPan);
        x = Value_MoveTimed(&g_cameraState.modes.offsetB);
        g_cameraState.modes.offsetA.target = Bits_OfFloat(g_playerControls.pilotTilt);
        y = Value_MoveTimed(&g_cameraState.modes.offsetA);
        *(w7m_f32 *)b = (float)((double)*(w7m_f32 *)b + (double)x);
        *(w7m_f32 *)a = (float)((double)*(w7m_f32 *)a + (double)y);
    }
    g_camMotion.switched = 1;
}

// FUNCTION: HGSIM 0x1004409f
void __cdecl Camera_PathSetKey(int index)
{
    /* v: 0 = [ebp-0x24], 1 = [ebp-4], 2 = [ebp-0xc], 3 = [ebp-0x10], 4 = [ebp-0x14], 5 = [ebp-0x18] */
    uint32_t v[6];
    const CameraKey *rec;
    double d;
    int i;
    static const uint8_t from[6] = {0, 1, 2, 4, 3, 5};

    if (index >= ((int32_t)g_cameraState.keyCount) || index >= 10 || index < 0)
        return;
    if (index == 0) {
        Camera_ModeOrbit((float *)&v[3], (float *)&v[4], &v[5], &v[0], &v[1], &v[2]);
        for (i = 0; i < 6; i++)
            v[i] = W7m_Bits((float)((double)W7M_F(g_camera, 4 * from[i]) - (double)W7m_Float(v[i])));
    } else {
        v[0] = g_cameraState.path.x.value;
        v[1] = g_cameraState.path.y.value;
        v[2] = g_cameraState.path.z.value;
        v[3] = g_cameraState.path.angle1.value;
        v[4] = g_cameraState.path.angle0.value;
        v[5] = g_cameraState.path.angle2.value;
    }
    rec = &g_cameraState.path.keys[index];
    d = (double)rec->ticks / g_net181;
    Ramp_Start(&g_cameraState.path.x, rec->x, v[0], d);
    Ramp_Start(&g_cameraState.path.y, rec->y, v[1], d);
    Ramp_Start(&g_cameraState.path.z, rec->z, v[2], d);
    Ramp_Start(&g_cameraState.path.angle1, rec->angle1, v[3], d);
    Ramp_Start(&g_cameraState.path.angle0, rec->angle0, v[4], d);
    Ramp_Start(&g_cameraState.path.angle2, rec->angle2, v[5], d);
}
