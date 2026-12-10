/* The fall check of a unit (game logic, bit exact). */
#include "ai_state.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../util/util.h"
#include "debug_file.h"
#include "../files/crt_f.h"
#include "../data/states.h"
#include "../data/orders.h"
#include "../data/sim9.h"
#include "unit_set_6.h"
#include "../crt/crt_f_4.h"
#include "../debug/debug_file.h"
static const char g_fallLogSpeed[52] = "%6ld : %2d Mech %2d has exceded fall damage speed.\n";  /* "%6ld : %2d Mech %2d has exceded fall damage speed." (was 0x10151b90) */
static const float g_stateMinus16Point1538 = -16.1538391f;  /* (was 0x1012bb80) */
static const double g_stateMinus13Point7308 = -13.730763244628905;  /* (was 0x1012bb70) */
static const double g_stateMinus12Point1154 = -12.115379333496094;  /* (was 0x1012bb78) */
static const float g_state20000 = 20000.0f;  /* (was 0x1012bb68) */

#ifdef __GNUC__
typedef float __attribute__((may_alias)) w7p_f32f;
#else
typedef float w7p_f32f;
#endif

#define RECORD(unit) (unit)->control

// FUNCTION: HGSIM 0x100c264a
uint32_t __cdecl Unit_FallCheck(UnitPtr unit)
{
    GearPtr block = unit->gearRec;
    int16_t flag;

    if (block->at510.s32 < 0 || !(block->at540.f32 < g_stateZero || block->at540.f32 > g_stateZero))
        return unit->at080;
    flag = (int16_t)(int8_t)(RECORD(unit))->jumpjetEnabled;
    if (!(unit->posY.f32 >= g_state20000)) {
        if (!((double)block->at54c.f32 >= g_stateMinus13Point7308))
            flag = 1;
        else if ((double)block->at54c.f32 > g_stateMinus12Point1154)
            flag = 0;
    }
    Unit_SetJumpjetEnabled(unit, (unsigned char)flag);
    if (!(block->at54c.f32 >= g_stateMinus16Point1538)) {
        char text[0x50];

        Crt_SPrintf(text, g_fallLogSpeed, g_simTime, unit->group.u32, unit->number.u32);
        Debug_FileText(text);
    }
    return unit->at080;
}
