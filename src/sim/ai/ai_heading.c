#include "image_free.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "image_load.h"
#include "../util/access.h"
#include "../data/consts9.h"
static const float g_unitKMinus45 = -45.0f;  /* (was 0x10111154) */
static const float g_unitK819Point2 = 819.200012f;  /* (was 0x10111158) */

typedef float HG_MAY_ALIAS w5c_f32;

// FUNCTION: HGSIM 0x100144e9
float __cdecl Ai_HeadingSpeed(UnitPtr obj)
{
    float value = Unit_HeadingError(obj);
    double r = SIM_FMOD((double)value, 360.0);
    CtrlPtr record = obj->control;

    if (r > (double)g_unitK45) {
        record->at00c.u32 = 0x444ccccd;
    } else if (r >= (double)g_unitKMinus45) {
        float scaled = (float)((double)(float)r / (double)g_unitK45);

        *(w5c_f32 *)(CADDR(record, at00c)) = (float)((double)g_unitK819Point2 * (double)scaled);
    } else {
        record->at00c.u32 = 0xc44ccccd;
    }
    return value;
}
