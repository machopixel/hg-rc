#include "../misc/filerec_copy.h"
#include "../data/animplayer.h"
#include "../view/screen_types.h"
#include "../data/units.h"
#include "net_on.h"
#include "animplayer_release.h"
#include "../util/access.h"
#include "../hud/render_submit.h"
#include <stdint.h>
#include "../net/hud_save.h"
#include "../world/str_compare.h"
#include "../crt/crt_f.h"
#include "../files/crt_f.h"
#include "../hud/gfx_draw_2.h"
#include "../world/cache_dump.h"
#include "../data/views.h"
#include "../data/display.h"
#include "../data/menu.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_compare.h"
#include "../files/cache_dump.h"
#include "../files/lang_map.h"
#include "animplayer_play.h"
#include "../gfx/gfx_draw.h"
#include "../gfx/gfx_shape.h"
#include "../hud/hud_save.h"
#include "../net/net_send.h"
static const char g_fmtFmtSFmtS[8] = "%s: %s";  /* %s: %s (was 0x1013b6cc) */
static const double g_gammaSteps[4] = { 0.0625, 0.5, 1.0, 63.0 };

/*
 * Steps the entry `index` of the table g_animPlayers (state +0, frame count +4, ticks per frame +8, start tick
 * +0xc, flags +0x10, offset +0x14, handle +0x18): opens the handle on first use, works out the frame from the
 * tick counter 0x1015dc78 and draws it with 0x100e91dc, or ends the entry (0x100481dd) when flag 8 asks for it.
 * The original's range check of `index` never rejects anything; it is left out.
 */
// FUNCTION: HGSIM 0x10048287
void __cdecl AnimPlayer_Play(void *a, int32_t index, uint32_t c, uint32_t d)
{
    AnimPlayer *e = g_animPlayers[index];
    int32_t t;
    uint16_t frame = 0;

    if (e == 0)
        return;
    if (e->state == 1)
        return;
    if (e->shape == 0) {
        e->shape = Cache_UseItem(g_archiveCache, (int)(e->item + g_language), (const void *)FILE_EXT(FX_SHP));
        if (e->shape == 0) {
            AnimPlayer_ReleaseOne(index);
            return;
        }
        e->frameCount = (int32_t)Gfx_ShapeCount((const uint8_t *)(e->shape));
    }
    if (e->state == 0)
        e->state = 2;
    if (e->start != 0) {
        t = (int32_t)(g_simTime - e->start) / e->frameTime;
        if (t < 0)
            t = 0;
    } else {
        t = 0;
        e->start = g_simTime;
    }
    if (e->flags & 1) {
        if (t >= e->frameCount) {
            if (e->flags & 2) {
                frame = (uint16_t)((uint32_t)e->frameCount - 1);
                e->state = 3;
            } else {
                /* the frame stays unset: the state 1 below never uses it */
                e->state = 1;
            }
        } else {
            frame = (uint16_t)t;
        }
    } else {
        frame = (uint16_t)(t % e->frameCount);
    }
    if (e->state != 1)
        Gfx_DrawShape(a, (const uint8_t *)(e->shape), frame, c, d);
    else if (e->flags & 8)
        AnimPlayer_ReleaseOne(index);
}

#define LINE ((uint8_t *)g_hudLine)
#define LINE_LEN g_chatLineLength
#define CHAT_TARGET g_chatTarget

/*
 * One key of the chat line (text at 0x1015dba0, length at 0x1015f1f4, at most 0x27 characters): backspace,
 * escape (clears the line), return or the keys 'e'/'f' with flag 0x100 in the target -1 mode, flag 0x200 maps
 * the character to upper case and through Lang_MapChar. A finished line (target -2) goes to Net_SendChat, and a
 * line for everybody (a negative target) is also shown as "<own name>: <text>" with Hud_ShowMessage. Returns 1 when
 * the key was used, 0 otherwise.
 */
// FUNCTION: HGSIM 0x10048c84
int __cdecl Chat_HandleKey(uint32_t key)
{
    char text[0x50];
    int32_t target;
    uint8_t c;

    target = ((u32a)g_chatTarget) == g_playerSelf ? -4 : CHAT_TARGET;
    c = (uint8_t)key;
    if (c < 0x7e && (key & 0x400) != 0)
        return 0;
    if (c == 8) {
        if (LINE_LEN > 0)
            LINE_LEN = LINE_LEN - 1;
        LINE[LINE_LEN] = 0;
        return 1;
    }
    if (c == 0x1b) {
        CHAT_TARGET = -2;
        Mem_Fill(LINE, 0, 0x28);
        LINE_LEN = 0;
        return 1;
    }
    if (c == 0xd) {
        if (CHAT_TARGET >= 0) {
            CHAT_TARGET = -2;
        } else if (CHAT_TARGET == -1) {
            target = -1;
            CHAT_TARGET = -2;
        }
    }
    if (key & 0x100) {
        if (CHAT_TARGET != -1)
            return 0;
        if (c == 0x66) {
            target = -2;
            CHAT_TARGET = -2;
        } else if (c == 0x65) {
            target = -3;
            CHAT_TARGET = -2;
        } else if (c < 0x7e) {
            return 0;
        }
    }
    if (key & 0x200) {
        c = (uint8_t)Crt_ToUpper(c);
        Lang_MapChar(&c);
    }
    if (CHAT_TARGET == -2) {
        LINE[LINE_LEN] = 0;
        Net_SendChat(target, (const char *)LINE);
        if (target < 0) {
            Crt_SPrintf(text, (g_fmtFmtSFmtS), UADDR(PTRTAB(g_playerSelf), name), LINE);
            Hud_ShowMessage(text, g_statusText, 0x2d4, 0x32);
        }
        Mem_Fill(LINE, 0, 0x28);
        LINE_LEN = 0;
        return 1;
    }
    if (c < 0x20)
        return 0;
    if (LINE_LEN >= 0x27)
        return 1;
    LINE[LINE_LEN] = c;
    LINE_LEN = LINE_LEN + 1;
    return 1;
}

/*
 * Fills the 16 x 64 byte table at 0x109b9080: row i maps a 6-bit colour value j to
 * trunc(pow(j / 63, 1 / (i / 16 + 0.5)) * 63) (the constants: g_gammaSteps).
 */
// FUNCTION: HGSIM 0x1004b710
void __cdecl Gamma_BuildTable(void)
{
    const double *k = g_gammaSteps;
    double e, x;
    int32_t i, j;

    for (i = 0; i < 0x10; i++) {
        e = (double)i * k[0] + k[1];
        e = k[2] / e;
        for (j = 0; j < 0x40; j++) {
            x = (double)j / k[3];
            g_volumeTables[i][j] = (uint8_t)Render_Ftol(W8V_POW(x, e) * k[3]);
        }
    }
}
