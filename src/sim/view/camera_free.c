#include "../gear/anim_pick.h"
#include "../world/bits_of.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../gear/obj_tree.h"
#include "../files/settings_get.h"
#include "../world/node_clear.h"
#include "../world/node_set_2.h"
#include "camera_ground.h"
#include "camera_reset.h"
#include "../gfx/lzw_alloc.h"
#include "camera_mode.h"
#include "../gfx/resource_load.h"
#include "../ai/ai_state_2.h"
#include "../files/crt_f.h"
#include "../libm/hg_math.h"
#include "detail.h"
#include "../data/camera.h"
#include "../data/view.h"
#include "../data/netconst.h"
#include "../data/renderstate.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../util/angle_move.h"
#include "../util/angle_wrap.h"
#include "../util/math_atan.h"
#include "../util/value_move_2.h"
#include "camera_free.h"
#include "view_is.h"
#include "../util/vec_to.h"
static const float g_netZero = 0.0f;  /* (was 0x10111584) */
static const float g_netTen = 10.0f;  /* (was 0x10111580) */
static const float g_netMinus180 = -180.0f;  /* (was 0x1011159c) */
static const float g_net8 = 8.0f;  /* (was 0x10111594) */
static const float g_net500 = 500.0f;  /* (was 0x10111598) */
static const float g_net5 = 5.0f;  /* (was 0x10111588) */
static const float g_net360 = 360.0f;  /* (was 0x101115a0) */
static const float g_net1Point75 = 1.75f;  /* (was 0x1011158c) */
static const float g_net180 = 180.0f;  /* (was 0x101115a4) */

typedef void(__cdecl *W10_4Fn10087d83)(void *camera);

static uint32_t W10_4Bits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.f = f;
    return v.u;
}

// FUNCTION: HGSIM 0x100456fc
void __cdecl View_CollectMarkers(void)
{
    uint32_t i = 0, kind;
    NodePtr node;
    MdlPtr cell;
    MdlPtr entry;
    float x, y, z;
    uint32_t a, angle;

    View_VisibleCells((const float *)((void *)g_camera));
    for (cell = CELL_MODEL(g_visibleCells[i]); cell != 0; cell = CELL_MODEL(g_visibleCells[i])) {
        i++;
        for (entry = cell->list2Next; entry != 0; entry = entry->list2Next) {
            kind = entry->flags2 & 0xf0u;
            if (kind != 0x10 && kind != 0x60 && kind != 0x20)
                continue;
            if (entry->flags.u16 & 0x1000u)
                continue;
            node = entry->owner;
            if (node == 0)
                continue;
            Node_GetPosition(node, (uint32_t *)&x, (uint32_t *)&y, (uint32_t *)&z);
            if (View_IsMap() != 0) {
                angle = 0x43340000u;       /* 180.0f */
                a = 0xc2340000u;           /* -45.0f */
            } else {
                const float *cam = (const float *)g_camera;

                angle = W10_4Bits(Math_AtanTable(cam[0] - x, cam[2] - z));
                a = 0;
            }
            Node_SetRotation(node, a, angle, 0, 0);
            Node_UpdateTree(node);
        }
    }
}


typedef double(__cdecl *W10_4FmodFn)(double x, double y);

#define W10_4CAM(i) (((float *)g_camera)[i])
/* the original's fcomp tests: "below" holds for an unordered compare, "equal" too */
#define W10_4BELOW(a, b) (!((a) >= (b)))
#define W10_4EQUAL(a, b) (!((a) < (b) || (a) > (b)))

// FUNCTION: HGSIM 0x10044d0b
void __cdecl Camera_FreeStep(float speed, float lift, float yaw, float turn)
{
    GearPtr rec = UNIT(0)->gearRec;
    float tx, ty, tz, ta, tb, tc;       /* Camera_TargetPoint's results: tx, ty, tz at ebp-0x54, -4, -0xc; ta, tb, tc at -0x2c, -0x38, -0x40 */
    float a1, a2, a3, a4;               /* Vec_ToAngles's four angles (ebp-0x1c, -0x58, -0x44, -0x20) */
    float h, head, c, sn, fx, fz, rise, ground;
    double t, sum;

    Camera_TargetPoint((uint32_t *)&ta, (uint32_t *)&tb, (uint32_t *)&tc, (uint32_t *)&tx, (uint32_t *)&ty,
                 (uint32_t *)&tz);
    if (g_cameraState.view != 1) {
        if (W10_4EQUAL(g_camMotion.speedMax, g_netZero)) {
            /* float * float is exact in the 53-bit register; the division uses that unrounded product */
            t = (double)rec->radius.f32 * (double)g_net5;
            g_camMotion.speedMax = (float)t;
            g_camMotion.speedMin = (float)(t / (double)g_net1Point75);
            g_fxScale = (float)((double)g_camMotion.speedMax * (double)g_netFourB);
            g_camMotion.speedStep = (float)((double)g_camMotion.speedMax / (double)g_net8);
            g_cameraState.modes.heightMax = ((u32a)Bits_OfFloat(g_fxScale));
            g_cameraState.modes.heightMin = -rec->speedLimit.f32;
            g_cameraState.modes.heightMinFlag20 = (float)(-(double)rec->speedLimit.f32 + (double)g_net500);
        }
        g_cameraState.modes.x.start = g_simTime;
        g_cameraState.modes.y.start = g_simTime;
        g_cameraState.modes.z.start = g_simTime;
        g_cameraState.modes.angle0.ramp.start = g_simTime;
        g_cameraState.modes.angle1.ramp.start = g_simTime;
        CAMERA_F(g_cameraState.modes.x.value) = (float)((double)W10_4CAM(0) - (double)tx);
        CAMERA_F(g_cameraState.modes.y.value) = (float)((double)W10_4CAM(1) - (double)ty);
        CAMERA_F(g_cameraState.modes.z.value) = (float)((double)W10_4CAM(2) - (double)tz);
        g_cameraState.modes.angle0.ramp.value = *(u32a *)&g_camera->rot[0];
        g_cameraState.modes.angle1.ramp.value = *(u32a *)&g_camera->rot[1];
        *(u32a *)&g_camera->rot[2] = 0;
        if (W10_4BELOW(hg_fabs((double)W10_4CAM(0) - (double)tx), (double)g_netTinyB))
            W10_4CAM(0) = (float)((double)W10_4CAM(0) + (double)g_netTen);
        g_cameraState.zoomAlt = 0x3f800000;
        Camera_ResetZoom(0);
    }
    sum = (double)g_camMotion.speedMax + (double)speed;
    g_camMotion.speedMax = (float)sum;
    if (sum > (double)g_fxScale)
        g_camMotion.speedMax = Float_OfBits((uint32_t)(u32a)(((u32a)Bits_OfFloat(g_fxScale))));
    else if (W10_4BELOW(g_camMotion.speedMax, g_camMotion.speedMin))
        g_camMotion.speedMax = Float_OfBits((uint32_t)(u32a)(((u32a)Bits_OfFloat(g_camMotion.speedMin))));
    h = (float)((double)g_camMotion.speedStep + (double)lift);
    g_cameraState.orbit = (float)((double)g_cameraState.orbit + (double)turn);
    g_cameraState.orbit = (float)hg_fmod((double)g_cameraState.orbit, 360.0);
    Vec_ToAngles((float)((double)tx - (double)W10_4CAM(0)), (float)((double)ty - (double)W10_4CAM(1)),
                 (float)((double)tz - (double)W10_4CAM(2)), &a1, &a2, &a3, &a4);
    Angle_WrapPeriod(&g_cameraState.modes.angle1, (float)(-(double)a4 - (double)yaw / (double)g_netTwo));
    W10_4CAM(4) = Angle_MoveTimed(&g_cameraState.modes.angle1);
    Angle_WrapPeriod(&g_cameraState.modes.angle0, a1);
    W10_4CAM(3) = Angle_MoveTimed(&g_cameraState.modes.angle0);
    t = hg_fmod((double)(float)((double)tb - (double)g_cameraState.orbit), 360.0);
    head = (float)t;
    if (W10_4BELOW(t, (double)g_netMinus180))
        head = (float)((double)head + (double)g_net360);
    else if ((double)head > (double)g_net180)
        head = (float)((double)head - (double)g_net360);
    c = Math_SinTable((float)((double)head + (double)g_net90));
    sn = Math_SinTable(head);
    fx = (float)((double)g_camMotion.speedMax * (double)sn);
    fz = (float)((double)g_camMotion.speedMax * (double)c);
    rise = h;
    CAMERA_F(g_cameraState.modes.x.target) = fx;
    W10_4CAM(0) = (float)((double)Value_MoveTimed(&g_cameraState.modes.x) + (double)tx);
    CAMERA_F(g_cameraState.modes.z.target) = fz;
    W10_4CAM(2) = (float)((double)Value_MoveTimed(&g_cameraState.modes.z) + (double)tz);
    ground = Camera_GroundClearance((const float *)g_camera);
    if (W10_4BELOW((double)ty + (double)rise, (double)ground))
        rise = (float)((double)ground - (double)ty);
    g_camMotion.speedStep = h;
    if (g_camMotion.speedStep > CAMERA_F(g_cameraState.modes.heightMax))
        g_camMotion.speedStep = Float_OfBits((uint32_t)(u32a)(g_cameraState.modes.heightMax));
    else if ((rec->stateFlags & 0x20) != 0 && W10_4BELOW(g_camMotion.speedStep, g_cameraState.modes.heightMinFlag20))
        g_camMotion.speedStep = Float_OfBits((uint32_t)(u32a)(*(uint32_t *)&g_cameraState.modes.heightMinFlag20));
    else if (W10_4BELOW(g_camMotion.speedStep, g_cameraState.modes.heightMin))
        g_camMotion.speedStep = Float_OfBits((uint32_t)(u32a)(*(uint32_t *)&g_cameraState.modes.heightMin));
    CAMERA_F(g_cameraState.modes.y.target) = rise;
    W10_4CAM(1) = (float)((double)Value_MoveTimed(&g_cameraState.modes.y) + (double)ty);
}