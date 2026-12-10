#ifndef HG_SIM_VIEW_CAMERA_FREE_H
#define HG_SIM_VIEW_CAMERA_FREE_H
#include <stdint.h>
#include "../gear/anim_pick.h"

/* Calls 0x10087d83(camera [0x1014cae0]). For every entry of every listed cell (list at cell+0x20, next at
 * entry+0x20) of kind (word +2 & 0xf0) 0x10, 0x60 or 0x20, without bit 0x1000 in word +0, with a node at +0x28:
 * turns the node with Node_SetRotation(node, 0, Math_AtanTable(camera.x - node.x, camera.z - node.z), 0, 0) (or
 * (-45.0, 180.0) when View_IsMap is set) and calls Node_UpdateTree(node). */
void __cdecl View_CollectMarkers(void);

/* Free camera step (camera = [0x1014cae0], target from Camera_TargetPoint, entity record [[0x109e8b40]+0x28]): unless
 * [g_cameraState.view] is 1, the speed limits 0x1015eeec..0x1015eef8 are set from record+0x53c when 0x1015eeec is at its start
 * value, the five interpolators g_cameraState.modes +0x1c.. are restarted at [0x1015dc78] from the camera's offset and Camera_ResetZoom(0)
 * runs. Then the speed (+ speed, clamped), height (+ lift), heading g_cameraState.orbit (+ turn, fmod 360), the camera's two
 * angles (Vec_ToAngles towards the target, yaw), the position around the target (Math_SinTable of the heading) kept
 * above the ground (Camera_GroundClearance) and the height limits of the record (+0x520, flag 0x20 of +0x560). */
void __cdecl Camera_FreeStep(float speed, float lift, float yaw, float turn);

#endif
