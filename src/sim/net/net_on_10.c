#include "../view/camera_reset.h"
#include "../misc/fns_1004.h"
#include "../gfx/lzw_add.h"
#include "../gear/sound_pan.h"
#include "../fx/shot_unwatch.h"
#include "hud_save.h"
#include "../util/access.h"
#include "net_send.h"
#include "../files/crt_f.h"
#include "../ai/audio_get.h"
#include "../ai/group_give.h"
#include "../data/camera.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/units.h"
#include "../crt/crt_f_4.h"
#include "../hud/hud_save.h"
#include "net_on_10.h"
#include "../data/matchstats.h"
static const char g_netFmtNameText6[8] = "'%s' %s";  /* "'%s' %s" (was 0x1013ae1c) */

// FUNCTION: HGSIM 0x10040a37
void __cdecl Net_OnGroupOrder(const uint8_t *p)
{
    int16_t kind = S16(p, 3);
    uint32_t byteValue = U8(p, 2);
    uint16_t word = U16(p, 5);

    if (g_w34NetOver != 0)          /* 1.2 (0x10034682): ignored once the game is over */
        return;

    if (kind != 0) {
        if (kind == 7)
            Group_GiveOrder(byteValue, word);
    } else {
        Group_ApplySelection(byteValue);
    }
}

// FUNCTION: HGSIM 0x10041c4c
void __cdecl Net_OnSuccess(int idx)
{
    char text[0x50];

    if (((s32a)g_playerSelf) == idx)
        return;
    Crt_SPrintf(text, g_netFmtNameText6, UNIT(idx)->name, (char *)g_text.successful2);
    Hud_ShowMessage(text, g_statusText, 0x712, 0x50);
    g_matchStats.scorer.u32 = (uint32_t)idx & 0xff;
    if (g_netSuSent == 0)
        g_netSuSent = 1;
}
