/* The look-up answer for the selected navigation point (g_navAnswer).
 * Target_Relative (1.2 0x100afb55..0x100afb98) writes it from Vec_ToAngles(point - unit): 1.2 reads the distance at +4
 * (fld: 0x10054de9, 0x100552d0, Gear_NavMarks 0x10059b25) and the heading at +0x14 (fsub: Hud_DrawCompass 0x10055abb).
 * Nothing reads the point, the pitch or the selection. */
#ifndef HG_SIM_DATA_NAVANSWER_H
#define HG_SIM_DATA_NAVANSWER_H

#include <stddef.h>
#include <stdint.h>

typedef struct NavAnswer {
    float flatDistance;         /* +0x0: Vec_ToAngles' c, the distance in x / z */
    float distance;             /* +0x4: its b */
    float point[3];             /* +0x8: the navigation point's position */
    float heading;              /* +0x14: its a */
    float pitch;                /* +0x18: its d */
    uint32_t selection;         /* +0x1c: the unit's navSelection */
} NavAnswer;

typedef char NavAnswer_Size[sizeof(NavAnswer) == 0x20 ? 1 : -1];
typedef char NavAnswer_heading_At[offsetof(NavAnswer, heading) == 0x14 ? 1 : -1];

#endif
