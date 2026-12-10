#include "hud_reset.h"
#include "../data/hudobject.h"
#include "../util/access.h"
#include "../data/netgame.h"
#include "hudobj.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../misc/hudobj.h"

/* Calls the method at +0x11c of panel `panel` (g_hudPanels, data/hud9.h) with 0. */
static void CallMethod(int panel)
{
    HudObj_Method11c(HUD_PANEL(panel), 0);
}

typedef int(__cdecl *ReceiveFn)(uint32_t, uint32_t *, uint32_t *, uint32_t, uint32_t, uint32_t *);
