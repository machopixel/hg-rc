#include "../data/renderstate.h"
#include "../hud/weapon_muzzle.h"
#include "view.h"
#include "../util/access.h"
#include "../world/hud_shake.h"
#include "../util/mat_from.h"
#include "camera_build.h"

// FUNCTION: HGSIM 0x100d255e
void __cdecl Camera_BuildMatrix(void *obj)
{
    Camera *cam = (Camera *)obj;
    uint32_t block[12];

    /* the angles and position as the dwords the original passes */
    Mat_FromAngles((float *)block, *(const u32a *)&cam->rot[1], *(const u32a *)&cam->rot[0], *(const u32a *)&cam->rot[2],
                   *(const u32a *)&cam->x, *(const u32a *)&cam->y, *(const u32a *)&cam->z);
    Mat3_Transpose(block, cam->matrix);
    cam->viewPos[0] = block[9];
    cam->viewPos[1] = block[10];
    cam->viewPos[2] = block[11];
}
