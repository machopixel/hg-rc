#include "camera_ground.h"
#include "../data/units.h"
#include "../misc/fns_1004.h"
#include "camera_path.h"
#include "../ai/ai_fp.h"
#include "../ai/unit_for.h"
#include "../data/camera.h"
#include "../data/input.h"
#include "../data/netconst.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "state.h"
#include "../world/terrain_height.h"
#include "../util/ramp_start.h"
static const float g_net200 = 200.0f;  /* (was 0x1011157c) */

// FUNCTION: HGSIM 0x10044420
void __cdecl Camera_SetupModes(void)
{
    int i;
    int32_t selected;

    Ramp_Start(&g_cameraState.modes.x, 0, 0, 0.5);
    Ramp_Start(&g_cameraState.modes.z, 0, 0, 0.5);
    Ramp_Start(&g_cameraState.modes.y, 0, 0, 0.7);
    Ramp_Start(&g_cameraState.modes.roll, 0, 0, 1.0);
    Ramp_Start(&g_cameraState.modes.offsetB, 0, 0, 0.2);
    Ramp_Start(&g_cameraState.modes.offsetA, 0, 0, 0.2);
    Value_MoveLinearLimited(&g_cameraState.modes.angle0, 0, 0, 0.2, 0x43b40000u);
    Value_MoveLinearLimited(&g_cameraState.modes.angle1, 0, 0, 1.0, 0x43b40000u);
    g_playerControls.zoomFactor = 1.0f;
    for (i = 0; i < 5; i++) {
        CameraSlot *rec = &g_cameraState.modes.slots[i];

        rec->cleared[2] = 0;
        rec->cleared[1] = 0;
        rec->cleared[0] = 0;
        rec->cleared[5] = 0;
        rec->cleared[4] = 0;
        rec->cleared[3] = 0;
        rec->cleared[6] = 0;
    }
    selected = ((s32a)g_playerSelf);
    if (PTRTAB(selected) != 0) {
        g_selectedUnit = PTRTAB(selected);
        g_selectedPlayer = (uint32_t)((s32a)g_playerSelf);
    }
    Camera_PathClearCall();
    Camera_SetMode(g_camMotion.viewSaved);
}

// FUNCTION: HGSIM 0x1004487c
float __cdecl Camera_GroundClearance(const float *p)
{
    float r = Terrain_HeightAt(p[0], p[1], p[2]);

    return (float)((double)r + (double)g_net200);
}

// FUNCTION: HGSIM 0x1004f19d
float *__cdecl Camera_OffsetTo(UnitPtr obj, float *out)
{
    out[0] = (float)((double)g_camera->x - (double)obj->posX.f32);
    out[1] = (float)((double)g_camera->y - (double)obj->posY.f32);
    out[2] = (float)((double)g_camera->z - (double)obj->posZ.f32);
    return out;
}
