#include "../ai/unit_pick.h"
#include "../data/animslot.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../ai/fns_1001.h"
#include "../ai/hudobj_fill.h"
#include "../ai/image_load.h"
#include "../ai/unit_anim.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_f.h"
#include "../world/bits_of.h"
#include "../ai/anim_record.h"
#include "../files/crt_f.h"
#include "../ai/group_give.h"
#include "../ai/anim_step.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "../gear/anim_record.h"
#include "radio_reset.h"
static const char g_strZafjbhmleJh8000[20] = "zafjbhmle`jh8000";  /* zafjbhmle`jh8000 (was 0x10131f9c) */
static const char g_strMlyeBlzyMmGn[16] = "mlye`blzy|mm`gn";  /* mlye`blzy|mm`gn (was 0x10131fc0) */
static const char g_strKlmfGyGjl[16] = "klmf|`gy{`gjl";  /* klmf|`gy{`gjl (was 0x10131f60) */
static const char g_strKhjalefGDklD[20] = "khjalef{g|dkl{:}`d";  /* khjalef{g|dkl{:}`d (was 0x10131f88) */
static const char g_strJaljbdhLG[16] = "jaljbdh}l`g;";  /* jaljbdh}l`g; (was 0x10131fb0) */
static const char g_strAlzkhjbhgmalznfHnG[24] = "alzkhjbhgmalznf}hn|g";  /* alzkhjbhgmalznf}hn|g (was 0x10131f70) */

// FUNCTION: HGSIM 0x1001db6f
void __cdecl Radio_Reset(void)
{
    int i;

    Str_Copy((char *)(uintptr_t)CHEAT(0)->code, (const char *)((uint8_t *)g_strKlmfGyGjl));
    Str_Copy((char *)(uintptr_t)CHEAT(1)->code, (const char *)((uint8_t *)g_strAlzkhjbhgmalznfHnG));
    Str_Copy((char *)(uintptr_t)CHEAT(2)->code, (const char *)((uint8_t *)g_strKhjalefGDklD));
    Str_Copy((char *)(uintptr_t)CHEAT(15)->code, (const char *)((uint8_t *)g_strZafjbhmleJh8000));
    Str_Copy((char *)(uintptr_t)CHEAT(7)->code, (const char *)((uint8_t *)g_strJaljbdhLG));
    Str_Copy((char *)(uintptr_t)CHEAT(11)->code, (const char *)((uint8_t *)g_strMlyeBlzyMmGn));
    g_animBoneKeys[0] = (*(u32a *)(g_animBoneIds[0] + 4));   /* text read as a number: letters 4..7 of the name */
    g_animBoneKeys[1] = (*(u32a *)(g_animBoneIds[1] + 4));   /* text read as a number: letters 4..7 of the name */
    g_animBoneKeys[2] = (*(u32a *)(g_animBoneIds[2] + 4));   /* text read as a number: letters 4..7 of the name */
    g_animBoneKeys[3] = (*(u32a *)(g_animBoneIds[3] + 4));   /* text read as a number: letters 4..7 of the name */
    Mem_Fill(((uint8_t *)g_loaderSlots), 0, 0x80 * sizeof(AnimSlot));
    Mem_Fill(((uint8_t *)g_frameSteps), 0, 0x19 * sizeof(AnimStep));
    Mem_Fill(((uint8_t *)g_recordsA), 0, sizeof(g_recordsA));
    Mem_Fill(((uint8_t *)g_scratch750), 0, sizeof(g_scratch750));
    Mem_Fill(((uint8_t *)g_recordsB), 0, sizeof(g_recordsB));
    Mem_Fill(((uint8_t *)g_recordsC), 0, sizeof(g_recordsC));
    Anim_RegisterNames();
    for (i = 0; i < 0x19; i++) {
        AnimEntry *rec = Anim_RecordOfId(0);

        if (rec != 0)
            ANIM_STEP_AT(i)->entry = rec->slot;
        *(u32a *)&ANIM_STEP_AT(i)->lift = 0;
    }
    ANIM_STEP_AT(g_playerSelf)->own = 1;
}
