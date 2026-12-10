#include "../ai/radio_expire.h"
#include "../data/radio.h"
#include "../data/state9.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../debug/debug_fix.h"
#include "menu_set.h"
#include "../ai/image_free.h"
#include "../ai/image_load.h"
#include "mono_clear.h"
#include "../menu/menu_set_2.h"
#include "../fx/fx_free.h"
#include "../world/node_find.h"
#include "../world/node_world.h"
#include "../debug/fns.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../view/mat3x4_invert.h"
#include "gdi_set.h"
#include "../util/access.h"
#include "../../platform/music.h"
#include "mono_show.h"
#include "../ai/unit_pick.h"
#include "../files/camera_mode.h"
#include "../fx/fx_step.h"
#include "../ai/ai_state_2.h"
#include "../files/crt_str.h"
#include "../data/mono.h"
#include "../data/readout.h"
#include "../data/radio.h"
#include "../data/settings.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/crt_str_2.h"
#include "../gear/anim_load.h"
#include "radio_expire.h"
#include "radio_free.h"
#include "radio_play.h"
static const char g_strFmtD[4] = "%d";  /* %d (was 0x1013221c) */

static uint32_t FloatBits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.f = f;
    return v.u;
}

static float BitsFloat(uint32_t u)
{
    union {
        uint32_t u;
        float f;
    } v;

    v.u = u;
    return v.f;
}

// FUNCTION: HGSIM 0x10019cc0
int __cdecl Sound_PairLookup(int16_t *key)
{
    int result = 0;
    int32_t k = key[0];
    int i;

    for (i = 0; i < g_soundPairs.count; i++) {
        if (g_soundPairs.pairs[i].key == k)
            break;
    }
    if (i < g_soundPairs.count) {
        g_soundPairs.next = g_soundPairs.pairs[i].next;
        return -1;
    }
    if (g_soundPairs.count < 0x19) {
        if (g_soundPairs.first > 0)
            g_soundPairs.next = ((u32a)g_soundPairs.first) + 1;
        result = Anim_LoadRecords((const void *)(key));
        g_soundPairs.pairs[g_soundPairs.count].next = g_soundPairs.next;
        g_soundPairs.pairs[g_soundPairs.count].key = k;
        g_soundPairs.count = (int32_t)(u32a)(((u32a)g_soundPairs.count) + 1);
    }
    return result;
}

// FUNCTION: HGSIM 0x1001f26e
void __cdecl Music_ReadTrack(void)
{
    if (g_cdTrackRead == 0) {
        g_cdTrackRead = 1;
        Crt_SScanF((&g_cdTitle[5]), (g_strFmtD), ((uint32_t *)&g_music.cdTrack));
    }
    /* 1.2's WAV music start (1.2 0x10015e83), with the Ogg files of platform/music.h and no CD: a track past the
     * last file is -1; otherwise, with music on, it plays from its start and the music is not paused. */
    if (g_music.cdTrack < 0 || g_music.cdTrack > Music_LastTrack()) {
        g_music.cdTrack = (int32_t)(u32a)(0xffffffffu);
    } else if ((g_settings.audioFlags & 8) != 0) {
        Music_Play(g_music.cdTrack);
        g_music.paused = 0;
    }
}

// FUNCTION: HGSIM 0x1001fb6d
void __cdecl Radio_ExpireHead(void)
{
    int go = 0;
    int done = 0;

    if (g_radioQueue.setup == 0)
        return;
    if (g_radioQueue.setup->until.u32 != 0) {
        if (g_radioQueue.setup->until.s32 > ((s32a)g_simTime))
            go = 1;
    } else if (g_radioQueue.busy == 0) {
        go = 1;
    }
    if (!go)
        return;
    do {
        g_radioQueue.setup->inUse = 0;
        g_radioQueue.setup = g_radioQueue.setup->next;
        if (g_radioQueue.setup != 0 && Radio_PlaySlot((uint8_t *)(g_radioQueue.setup)) >= 0)
            done = 1;
    } while (g_radioQueue.setup != 0 && !done);
}

// FUNCTION: HGSIM 0x1001fe29
int __cdecl Radio_PlayVoice(void)
{
    GearPtr block = UNIT(g_playerSelf)->gearRec;
    int index;

    if ((g_settings.audioFlags & 2) != 0) {
        index = Sound_NameIndex((const char *)g_radioOrders[1].sound + block->cockpitLayout.u32 * (4 * sizeof(RadioRecord)));
        return Sound_StartSlot(0, 0, (uint32_t)index, 0, 0, g_settings.voiceVolume, 0, 0x5622, 0xffffffffu, 0x250, 1, 0);
    }
    index = Sound_NameIndex((const char *)g_radioOrders[0].sound + block->cockpitLayout.u32 * (4 * sizeof(RadioRecord)));
    return Sound_StartSlot(0, 0, (uint32_t)index, 0, 0, 0x10000, 0, 0x89d, 0xffffffffu, 0x250, 1, 0);
}

// FUNCTION: HGSIM 0x1001fee5
void __cdecl Radio_FreeExpired(int flag)
{
    RadioRequest *prev;
    RadioRequest *cur;

    if (g_radioQueue.setup == 0 || g_soundSetupDone != 0)
        return;
    /* the original tests the address of the field +4, which is never 0 for a real element */
    if (&g_radioQueue.setup->first[0] != 0 && g_radioQueue.setup->prio < 0x50) {
        g_radioQueue.setup = Radio_FreeEntry(g_radioQueue.setup);
        if (g_radioQueue.setup == 0)
            return;
    }
    prev = g_radioQueue.setup;
    cur = g_radioQueue.setup->next;
    while (cur != 0) {
        int drop = 1;

        if (flag != 0) {
            if (cur->firstData != 0)
                drop = 0;
            else if (&cur->first[0] != 0 && cur->prio >= 0x50)
                drop = 0;
        }
        if (drop) {
            prev->next = Radio_FreeEntry(cur);
            cur = prev->next;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
    g_soundSetupDone = 1;
}
