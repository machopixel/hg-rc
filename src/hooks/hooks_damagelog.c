/*
 * Damage log (always on; observation only). The game's own debug print 0x10083495 was empty in the shipped DLL. The
 * damage routine (Damage_Apply) still calls it after every hit with "ARMOR:%f INTERNAL:%f POWER:%d DAMAGE:%ld
 * TYPE:%d GP_ID:%d" (0x10145344): the hit part's armour and internal points left, the shot's power, the damage
 * done, the part number and the target unit's id. Debug_DamageLogPrint (src/platform/damagelog.c) writes exactly
 * that message to debug.log and ignores every other one, so the log stays small.
 *
 * The hit that destroys a part returns before that print, so every part destruction (Gear_OnPartEvent, from any caller)
 * is logged too, through the observer the sim leaves for it (src/sim/hud/hud_draw_9.h): "DESTROYED GP_ID:%d
 * TYPE:%d BY:%d POWER:%d" with the unit's id, the part (code), the killer as the game passes it (-2 none, -1 the
 * network) and the destroying shot's power (-1 when it was not a hit, e.g. a collision or the self-destruct).
 */
#include "../sim/data/strings9.h"
#include <stdarg.h>
#include <stdio.h>

#include <windows.h>

#include "../launcher/debug.h"
#include "../platform/damagelog.h"
#include "../sim/util/access.h"
#include "../sim/hud/hud_draw_9.h"
#include "../sim/gear/gear_close_2.h"
#include "hook.h"


static DWORD g_destroyLines;

static void __cdecl DamageLogDestroyed(uint32_t killer, int32_t unitId, int32_t code, int32_t power)
{
    g_destroyLines++;
    DebugPrintf("damage: DESTROYED GP_ID:%d TYPE:%d BY:%d POWER:%d\n", unitId, code, (int)killer, power);
}

/* a weapon switched off because the part it sits on was destroyed */
static void __cdecl DamageLogWeaponOff(int32_t unitId, int32_t slotIndex, int32_t part)
{
    DebugPrintf("damage: WEAPON OFF GP_ID:%d SLOT:%d PART:%d\n", unitId, slotIndex, part);
}

/* The damage routine calls Debug_DamageLogPrint by name. */
void HooksDamageLog_OnSimLoaded(void)
{
    /* the C's own copy of the format text: the damage routine passes that one */
    Debug_DamageLogSetFormat(g_soundARMORFmtFINTERNALFmtFPOWERFmtDDAMAGEFmtL);
    g_simDestroyObserver = DamageLogDestroyed;
    g_simWeaponOffObserver = DamageLogWeaponOff;
    DebugPrintf("sim: damage log on\n");
}

void HooksDamageLog_OnSimExit(void)
{
    g_simDestroyObserver = NULL;
    g_simWeaponOffObserver = NULL;
    DebugPrintf("damage log: %lu hit(s), %lu part destruction(s) logged\n", g_damageLines, g_destroyLines);
}
