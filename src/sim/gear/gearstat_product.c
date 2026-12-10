#include "camera_path.h"
#include "../misc/fns_1004.h"
#include "../world/bits_of.h"
#include "../data/camera.h"
#include "../data/netconst.h"
#include "../data/gear.h"
#include "gearword_field0.h"

// FUNCTION: HGSIM 0x1004c965
int __cdecl GearStat_Product(int a, int b)
{
    uint32_t sum = g_gearTypes[a].at02e;
    uint32_t k[5];
    float value;

    k[0] = (uint32_t)GearWord_Field0Plus18((unsigned)b);
    sum += g_gearOptionTable.rows[k[0]].at018;
    k[1] = (uint32_t)GearWord_Field1Plus18(b);
    sum += g_gearOptionTable.rows[k[1]].at018;
    k[2] = (uint32_t)GearWord_Field2Plus18(b);
    sum += g_gearOptionTable.rows[k[2]].at018;
    k[3] = (uint32_t)GearWord_Field3Plus1D(b);
    sum += g_gearOptionTable.rows[k[3]].at018;
    k[4] = (uint32_t)GearWord_Field4Plus20(b);
    sum += g_gearOptionTable.rows[k[4]].at018;
    value = (float)(int32_t)sum;
    k[0] = (uint32_t)GearWord_Field0Plus18((unsigned)b);
    value = (float)((double)value * g_gearOptionTable.rows[k[0]].at01c);
    k[1] = (uint32_t)GearWord_Field1Plus18(b);
    value = (float)((double)value * g_gearOptionTable.rows[k[1]].at01c);
    k[2] = (uint32_t)GearWord_Field2Plus18(b);
    value = (float)((double)value * g_gearOptionTable.rows[k[2]].at01c);
    k[3] = (uint32_t)GearWord_Field3Plus1D(b);
    value = (float)((double)value * g_gearOptionTable.rows[k[3]].at01c);
    k[4] = (uint32_t)GearWord_Field4Plus20(b);
    return Render_Ftol((double)value * g_gearOptionTable.rows[k[4]].at01c);
}
