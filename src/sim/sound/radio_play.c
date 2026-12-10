#include "../ai/unit_pick.h"
#include "../data/soundnames.h"
#include "../data/radio.h"
#include "../data/state9.h"
#include "mono_clear.h"
#include "mono_show.h"
#include "../net/hud_save.h"
#include "../hud/ai_choose.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "../util/access.h"
#include "../hud/cache_load.h"
#include "../data/debug.h"
#include "../data/radio.h"
#include "../data/settings.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../hud/hud_save.h"
#include "radio_play.h"
static const char g_radioTextEnd[4] = ".";
static const char g_radioTextJoin[4] = " ";

/* The word of table 0x109f1520 (8 bytes per entry) at byte offset off of entry k. */

// FUNCTION: HGSIM 0x1001f790
int __cdecl Radio_Queue(uint8_t *recA, uint8_t *recB, int32_t prio)
{
    RadioRecord *a = (RadioRecord *)(void *)recA, *b = (RadioRecord *)(void *)recB;
    RadioRequest *slot = 0;
    int i;

    if (g_soundSetupDone != 0)
        return 0;
    if (a == 0)
        return 0;
    if (a->data != 0)
        a->sound[0] = 0;
    if (a->text != 0 && (uint8_t)a->text[0] == 0)
        a->text = 0;
    if (b != 0) {
        if (b->data != 0) {
            b = 0;
        } else if (b->text != 0 && (uint8_t)b->text[0] == 0) {
            b->text = 0;
        }
    }
    for (i = 0; i < 8 && slot == 0; i++) {
        if (RADIOREQ_AT(i)->inUse == 0)
            slot = RADIOREQ_AT(i);
    }
    if (slot == 0)
        return 0;
    Mem_Fill(slot, 0, sizeof(RadioRequest));
    slot->inUse = 1;
    Str_Copy(slot->first, a->sound);
    slot->firstData = a->data;
    if (b != 0) {
        Str_Copy(slot->second, b->sound);
        slot->secondData = b->data;
    }
    if (a->text != 0)
        Str_NCat(slot->text, a->text, 0x33);
    if (b != 0 && b->text != 0) {
        Str_NCat(slot->text, g_radioTextJoin, 0x33 - Str_Length(slot->text));
        Str_NCat(slot->text, b->text,
                 0x33 - Str_Length(slot->text));
    }
    if ((uint8_t)slot->text[0] != 0)
        Str_NCat(slot->text, g_radioTextEnd, 0x33 - Str_Length(slot->text));
    if (prio == -1 && (uint8_t)slot->first[0] != 0)
        slot->prio = (int32_t)SOUND_NAME(Sound_NameIndex(slot->first))->prio;
    else
        slot->prio = prio;
    if (g_radioQueue.setup != 0) {
        RadioRequest *prev = g_radioQueue.setup;
        RadioRequest *cur = prev->next;
        int32_t same = 0;

        while (cur != 0) {
            if (cur->firstData != 0) {
                if (Str_Compare(cur->first, slot->first) == 0)
                    return 0;
            } else {
                if (Str_Compare(cur->first, slot->first) == 0 &&
                    Str_Compare(cur->second, slot->second) == 0) {
                    int k = Sound_NameIndex(slot->first);

                    /* a text-only message (no sound name): its repeat is dropped, like a sound without limit data
                       (1.2 took the limit of whichever entry was free) */
                    if (k == SOUND_NONE || SOUND_NAME(k)->limit == -1)
                        return 0;
                    same++;
                    if (!(same < (int32_t)SOUND_NAME(k)->limit))
                        return 0;
                }
                if (slot->prio > cur->prio) {
                    prev->next = slot;
                    slot->next = cur;
                    break;
                }
            }
            prev = cur;
            cur = cur->next;
        }
        prev->next = slot;
    } else if (Radio_PlaySlot((uint8_t *)slot) >= 0) {
        g_radioQueue.setup = slot;
    } else {
        slot->inUse = 0;
        slot = 0;
    }
    return slot != 0;
}

// FUNCTION: HGSIM 0x1001fc18
int32_t __cdecl Radio_PlaySlot(uint8_t *request)
{
    RadioRequest *slot = (RadioRequest *)(void *)request;
    const char *first, *second;
    int32_t result = -1;

    if (g_soundState == 0 || (g_settings.audioFlags & 2) == 0) {
        if ((uint8_t)slot->text[0] != 0) {
            Hud_ShowMessage(slot->text, 0, 0x712, 0x32);
            slot->until.u32 = g_simTime + 0x712;
            return 1;
        }
        return 0;
    }
    first = slot->first;
    second = slot->second;
    slot->until.u32 = 0;
    if (first[0] == 0 && second[0] != 0) {
        first = second;
        second = 0;
    }
    if (first[0] == 0) {
        if (slot->firstData == 0)
            return 0;
        first = 0;
    }
    /* second is null here when only it had a name: the original reads through it (and faults) all the same */
    if (*(const volatile char *)second != 0) {
        if (Cache_Load((char *)(second), (char *)FILE_EXT(FX_WAV), (uint32_t *)(0)) != 0) {
            if (Cache_Load((char *)(first), (char *)FILE_EXT(FX_WAV), (uint32_t *)(0)) == 0) {
                Name_Release((const uint32_t *)second, (const char *)FILE_EXT(FX_WAV));
            } else {
                int k2 = Sound_NameIndex(second);
                int k1 = Sound_NameIndex(first);

                result = Sound_StartSlot(0, 0, k1, 0, 0, (int32_t)g_settings.voiceVolume, 0, 0x5622, k2, 0x150, 1, 0);
            }
        }
    } else if (first != 0) {
        int k = Sound_NameIndex(first);

        result = Sound_StartSlot(0, 0, k, 0, 0, (int32_t)g_settings.voiceVolume, 0, 0x2b11, -1, 0x150, 1, 0);
    } else if ((uint8_t)slot->text[0] != 0) {
        Hud_ShowMessage(slot->text, 0, 0x712, 0x32);
    }
    if (result >= 0)
        g_radioQueue.busy = 1;
    return result;
}
