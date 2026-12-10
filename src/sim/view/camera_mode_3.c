#include "../files/camera_mode.h"
#include "../data/units.h"
#include "../misc/fns_1004.h"
#include "camera_path.h"
#include "camera_ground.h"
#include "camera_reset.h"
#include "camera_path_2.h"
#include "camera_mode.h"
#include "../gfx/resource_load.h"
#include "../fx/vec_length.h"
#include "../gear/sound_pan.h"
#include "../world/node_turn.h"
#include "../world/bits_of.h"
#include "../net/net_send.h"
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
#include "../util/math_atan.h"
#include "../util/value_move_2.h"
#include "camera_free.h"
#include "camera_mode_3.h"
#include "state.h"
static const float g_netQuarter = 0.25f;  /* (was 0x10111568) */
static const float g_netMinus90 = -90.0f;  /* (was 0x101115b4) */
static const float g_netMinus45 = -45.0f;  /* (was 0x10111578) */
static const float g_net45 = 45.0f;  /* (was 0x10111574) */
static const float g_net32 = 32.0f;  /* (was 0x101115bc) */
static const float g_net181B = 181.0f;  /* (was 0x10111564) */
static const float g_net16 = 16.0f;  /* (was 0x101115b8) */

#define W8U_TICKS() ((double)((s32a)g_frameTime))

// FUNCTION: HGSIM 0x10043f1a
int __cdecl Camera_PathStep(void)
{
    uint32_t a, b, c, d, e, f;      /* [ebp-0xc], [ebp-0x10], [ebp-0x14], [ebp-0x18], [ebp-4], [ebp-8] */
    float v;

    if (g_cameraState.path.key < 0 || g_cameraState.path.key >= ((int32_t)g_cameraState.keyCount))
        g_cameraState.path.playing = 0;
    if (g_cameraState.path.playing == 0)
        return 0;
    g_cameraState.path.keyTime = (int32_t)((uint32_t)g_cameraState.path.keyTime + g_frameTime);
    if (g_cameraState.path.keyTime >= g_cameraState.path.keys[g_cameraState.path.key].ticks) {
        g_cameraState.path.keyTime = 0;
        g_cameraState.path.key = g_cameraState.path.key + 1;
        if (g_cameraState.path.key < ((int32_t)g_cameraState.keyCount))
            Camera_PathSetKey((int)g_cameraState.path.key);
    }
    Camera_ModeOrbit((float *)&a, (float *)&b, &c, &d, &e, &f);
    v = Value_MoveTimed(&g_cameraState.path.x);
    g_camera->x = (float)((double)v + (double)Float_OfBits(d));
    v = Value_MoveTimed(&g_cameraState.path.y);
    g_camera->y = (float)((double)v + (double)Float_OfBits(e));
    v = Value_MoveTimed(&g_cameraState.path.z);
    g_camera->z = (float)((double)v + (double)Float_OfBits(f));
    v = Value_MoveTimed(&g_cameraState.path.angle1);
    g_camera->rot[1] = (float)((double)v + (double)Float_OfBits(a));
    v = Value_MoveTimed(&g_cameraState.path.angle0);
    g_camera->rot[0] = (float)((double)v + (double)Float_OfBits(b));
    v = Value_MoveTimed(&g_cameraState.path.angle2);
    g_camera->rot[2] = (float)((double)v + (double)Float_OfBits(c));
    return 1;
}

/* (ticks * [rate]) / [0x10111564] as a float, the rate unit of the camera modes. */
static float W8u_Rate(float rate)
{
    return (float)(W8U_TICKS() * (double)rate / (double)g_net181B);
}

// FUNCTION: HGSIM 0x100445d6
void __cdecl Camera_Frame(void)
{
    int mode;

    g_cameraState.zoom = Bits_OfFloat(g_playerControls.zoomFactor);
    Camera_ResetZoom(0);
    g_camMotion.switched = 0;
    g_ownMarkOn = g_camMotion.switched;
    if (((u32a)g_unitCount) == 0) {
        mode = 2;
        Camera_SetMode(2);
        g_selectedUnit = 0;
    } else {
        mode = Camera_Mode();
        if (mode == 0)
            g_selectedUnit = PTRTAB(g_playerSelf);
        if (g_selectedUnit == 0)
            mode = 2;
    }
    g_renderOptions.word00 = 0;
    if (g_cameraState.view == 1 && mode != 1) {
        g_camera->nearRange.u32 = g_camMotion.word3c;
    } else if (g_cameraState.view != 1 && mode == 1) {
        g_camMotion.word3c = g_camera->nearRange.u32;
        g_camera->nearRange.u32 = 0x41000000;     /* 8.0 */
    }
    switch ((uint32_t)mode) {
    case 3:
        Camera_SwitchView();
        break;
    case 1: {
        float a = W8u_Rate(g_playerControls.trackDistanceDelta);
        float c = W8u_Rate(g_playerControls.trackHeightDelta);
        uint32_t b = Bits_OfFloat(g_playerControls.eyepointTilt);
        float d = W8u_Rate(g_playerControls.eyepointPanDelta);

        if (g_missionOver != 0 && g_regenShown == 0)
            d = (float)(W8U_TICKS() * (double)g_netQuarter);
        Camera_FreeStep(Float_OfBits(Bits_OfFloat(a)), Float_OfBits(Bits_OfFloat(c)), Float_OfBits(b), Float_OfBits(Bits_OfFloat(d)));
        break;
    }
    case 0:
    case 6:
        Camera_ModeFree();
        break;
    case 4:
        Camera_ModeChase();
        break;
    default: {
        float fwd = (float)(W8U_TICKS() * (double)g_playerControls.trackHeightDelta / (double)g_net181B * (double)g_netTwo);
        float turn = (float)(W8U_TICKS() * (double)g_playerControls.trackDistanceDelta / (double)g_net181B * (double)g_netTwo);
        float side = W8u_Rate(g_playerControls.eyepointSlideDelta);
        float pitch = W8u_Rate(g_playerControls.eyepointPanDelta);
        float lift;

        if ((double)g_playerControls.eyepointTilt > (double)g_netTinyB)
            lift = W8u_Rate(g_net45);
        else if ((Bits_OfFloat(g_playerControls.eyepointTilt) & 0x80000000u) != 0)
            lift = W8u_Rate(g_netMinus45);
        else
            lift = 0.0f;
        g_playerControls.eyepointTiltReset = 1;
        Camera_ModeMove(Bits_OfFloat(fwd), Bits_OfFloat(turn), Bits_OfFloat(side), Bits_OfFloat(pitch),
                     Bits_OfFloat(lift));
        break;
    }
    }
    g_cameraState.view = (uint32_t)mode;
    Follower_Update();
    View_CollectMarkers();
}

// FUNCTION: HGSIM 0x100451a2
void __cdecl Camera_ModeFree(void)
{

    if (g_cameraState.view != 0) {
        g_cameraState.modes.offsetB.start = g_simTime;
        g_cameraState.modes.offsetB.value = 0;
        g_cameraState.modes.offsetA.start = g_simTime;
        g_cameraState.modes.offsetA.value = 0;
        Camera_PathClear();
        Camera_ResetZoom(0);
    }
    g_ownMarkOn = 1;
    g_camMotion.switched = 0;
    if (g_playerControls.glanceLeft != 0)
        g_playerControls.pilotPan = -70.0f;
    else if (g_playerControls.glanceRight != 0)
        g_playerControls.pilotPan = 70.0f;
    else if (g_playerControls.glanceUp != 0)
        g_playerControls.pilotTilt = -50.0f;
    else if (g_playerControls.glanceDown != 0)
        g_playerControls.pilotTilt = 40.0f;
    else if (g_camMotion.glanceOff == 0) {
        g_playerControls.pilotPan = 0.0f;
        g_playerControls.pilotTilt = 0.0f;
    }
    g_camMotion.glanceOff = (g_playerControls.glanceRight == 0 && g_playerControls.glanceLeft == 0 && g_playerControls.glanceUp == 0 &&
                           g_playerControls.glanceDown == 0) ? 1 : 0;
    if (Camera_PathStep() == 0) {
        Camera_ModeOrbit(&g_camera->rot[1], &g_camera->rot[0], (uint32_t *)&g_camera->rot[2], (uint32_t *)&g_camera->x,
                         (uint32_t *)&g_camera->y, (uint32_t *)&g_camera->z);
    }
}

// FUNCTION: HGSIM 0x1004548f
void __cdecl Camera_ModeMove(uint32_t f8, uint32_t fc, uint32_t f10, uint32_t f14, uint32_t f18)
{
    float s4, s8, sc, s18, s14, h, top;
    double r;

    s4 = (float)((double)Math_SinTable(g_camera->rot[0]));
    s8 = (float)((double)Math_SinTable(Float_OfBits(Bits_OfFloat((float)((double)g_camera->rot[0] + (double)g_net90)))));
    sc = (float)((double)Math_SinTable(g_camera->rot[1]));
    s18 = (float)((double)Math_SinTable(Float_OfBits(Bits_OfFloat((float)((double)g_camera->rot[1] + (double)g_net90)))));
    (void)sc;
    if (g_cameraState.view != 2) {
        if (g_missionOver != 0) {
            g_camera->x = (float)((double)g_camera->x - (double)g_camMotion.speedMax * (double)s4);
            g_camera->z = (float)((double)g_camera->z - (double)g_camMotion.speedMax * (double)s8);
        }
        *(u32a *)&g_camera->rot[2] = 0;
        g_cameraState.modes.roll.value = 0;
        g_cameraState.modes.roll.start = g_simTime;
        g_cameraState.zoomAlt = g_cameraState.zoom;
        Camera_ResetZoom(0);
    }
    g_camera->x = (float)((double)Float_OfBits(f10) * (double)s8 + (double)g_camera->x);
    g_camera->z = (float)((double)g_camera->z - (double)Float_OfBits(f10) * (double)s4);
    g_camera->rot[1] = (float)((double)g_camera->rot[1] - (double)Float_OfBits(f18));
    if ((double)g_camera->rot[1] > (double)g_net90)
        *(u32a *)&g_camera->rot[1] = 0x42b40000;     /* 90.0 */
    else if (!((double)g_camera->rot[1] >= (double)g_netMinus90))
        *(u32a *)&g_camera->rot[1] = 0xc2b40000;     /* -90.0 */
    g_camera->y = (float)((double)Float_OfBits(f8) * (double)g_netFourB + (double)g_camera->y);
    CAMERA_F(g_cameraState.modes.roll.target) = (float)((double)Float_OfBits(fc) * (double)g_net16);
    s14 = Value_MoveTimed(&g_cameraState.modes.roll);
    r = W8U_FABS_1004((double)s14);
    if (!(r >= (double)g_net32))
        s14 = 0.0f;
    g_camera->rot[0] = (float)((double)g_camera->rot[0] + (double)Float_OfBits(f14));
    g_camera->x = (float)((double)g_camera->x - (double)s14 * (double)s4 * (double)s18);
    g_camera->z = (float)((double)g_camera->z - (double)s14 * (double)s8 * (double)s18);
    h = Camera_GroundClearance(&g_camera->x);
    if ((double)h > (double)g_camera->y) {
        if (!((double)g_camera->y >= (double)h))
            top = h;
        else
            top = g_camera->y;
        g_camera->y = top;
    }
}
