#include "camera_mode.h"
#include "../world/bits_of.h"
#include "../data/units.h"
#include "camera_reset.h"
#include "camera_path.h"
#include "camera_path_2.h"
#include "camera_ground.h"
#include "../misc/fns_1004.h"
#include "../ai/clock_aux.h"
#include "../core/clock_reset.h"
#include "../gear/sound_play.h"
#include "../net/hud_save.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "mat3x4_invert.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../world/collide_segment.h"
#include "../ai/entry_collect.h"
#include "../world/keyboard_flush.h"
#include "../data/camera.h"
#include "../data/debug.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"

typedef uint32_t(__cdecl *W6eCall3Fn)(uint32_t, uint32_t, uint32_t);
typedef uint32_t(__cdecl *W6eCall1Fn)(uint32_t);

// FUNCTION: HGSIM 0x10044a69
void __cdecl Camera_StepTarget(int forward, int reset)
{
    uint32_t step = 0xffffffffu;

    if (((u32a)g_unitCount) == 0)
        return;
    if (reset != 0) {
        g_selectedPlayer = g_playerSelf;
        step = 0;
    } else if (forward != 0) {
        step = 1;
    }
    g_selectedPlayer = g_selectedPlayer + step;
    if (((s32a)g_selectedPlayer) < 0)
        g_selectedPlayer = ((u32a)g_unitCount) - 1;
    else if (((s32a)g_selectedPlayer) >= g_unitCount)
        g_selectedPlayer = 0;
    g_selectedUnit = PTRTAB(((s32a)g_selectedPlayer));
    if ((g_selectedUnit->flags.s16 & 0x4800) != 0)
        Camera_StepTarget(forward, reset);
    g_cameraState.view = 0xffffffffu;
}

// FUNCTION: HGSIM 0x10044b2c
void __cdecl Camera_TargetPoint(uint32_t *x, uint32_t *y, uint32_t *z, uint32_t *a, uint32_t *b, uint32_t *c)
{
    UnitPtr entry;
    uint32_t px, py, pz;

    *(u32a *)c = 0;
    *(u32a *)b = 0;
    *(u32a *)a = 0;
    *(u32a *)z = 0;
    *(u32a *)y = 0;
    *(u32a *)x = 0;
    entry = g_selectedUnit;
    if (entry == 0)
        return;
    *x = entry->at064.u32;
    *y = entry->heading.u32;
    *z = entry->at06c.u32;
    if (entry->at04c != 0) {
        if (g_widgetsLeft != 0)
            *b = Bits_OfFloat(Float_OfBits(*b) + *(const float *)g_widgetsLeft);
        Mat3x4_TransformPoint(Node_WorldMatrix(entry->at04c), (float *)a, (float *)b, (float *)c);
        Node_WorldPoint(entry->at04c, (float *)&px, (float *)&py,
                     (float *)&pz);
        if (g_missionOver != 0) {
            *x = px;
            *y = py;
            *z = pz;
        } else {
            *x = Bits_OfFloat(Float_OfBits(*x) + entry->at070.f32);
            *y = Bits_OfFloat(Float_OfBits(*y) + entry->at074.f32);
            *z = Bits_OfFloat(W6e_Float(pz) / 10.0f);
        }
    } else {
        *(u32a *)a = entry->posX.u32;
        *(u32a *)b = entry->posY.u32;
        *(u32a *)c = entry->posZ.u32;
    }
}

// FUNCTION: HGSIM 0x100453a3
void __cdecl Camera_ModeChase(void)
{
    uint32_t x, y, z, a, b, c;
    int32_t ticks;
    double product;
    float step;

    Camera_TargetPoint(&x, &y, &z, &a, &b, &c);
    if (g_cameraState.view != 4) {
        g_camMotion.lift = Float_OfBits((uint32_t)(u32a)(0));
        *(u32a *)&g_camera->rot[1] = 0x42b40000; /* 90.0f */
        g_camMotion.liftTime = g_simTime;
        Camera_ResetZoom(0);
    }
    ticks = ((s32a)g_frameTime);
    /* the original keeps the unrounded product on the FPU stack and also stores it rounded to a float */
    product = (double)ticks * (double)CAMERA_F(g_cameraState.dropRate);
    step = (float)product;
    g_camera->y =
        (float)((product * 0.5 + (double)g_camMotion.lift) * (double)ticks + (double)g_camera->y);
    g_camMotion.lift = g_camMotion.lift + step;
    *(u32a *)&g_camera->x = a;
    *(u32a *)&g_camera->z = c;
    g_camera->rot[0] =
        (float)((double)(int32_t)(g_simTime - g_camMotion.liftTime) * (double)0.007f +
                (double)g_camera->rot[0]);
}
