#include "../ai/image_free.h"
#include "../data/animslot.h"
#include "../ai/image_load.h"
#include "../world/str_compare.h"
#include "../crt/heap_free.h"
#include "../util/access.h"
#include "../ai/anim_record.h"
#include "../ai/unit_pick.h"
#include "../ai/unit_anim.h"
#include "../hud/ai_choose.h"
#include "../world/keyboard_flush.h"
#include "../ai/target_step.h"
#include "../data/radio.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"
#include "image_free.h"
#include "image_load.h"
#include "lang_key.h"
#include "../gear/anim_parse_2.h"
#include "../gear/anim_record.h"
static const char g_str3DI[4] = "3DI";  /* 3DI (was 0x10131fd0) */

// FUNCTION: HGSIM 0x1001bb1f
void __cdecl Image_LoadById(const char *name, int id, int reload)
{
    AnimEntry *rec;
    void *data;

    if (name == 0)
        return;
    rec = (Anim_RecordOfId(id));
    if (rec == 0 || rec->loaded == 1)
        return;
    data = Image_Load(name);
    if (data == 0)
        return;
    rec->loaded = 1;
    rec->slot = (AnimSlot *)data;
    Str_Copy(rec->name, name);
    if (reload != 0)
        Anim_BindKeyNodes(id);
}

// FUNCTION: HGSIM 0x1001dcff
void __cdecl Image_FreeAll(void)
{
    int i;

    for (i = 0; i < 0x80; i++) {
        if (ANIM_SLOT_AT(i)->loaded != 0) {
            Name_Release((const uint32_t *)(const void *)ANIM_SLOT_AT(i)->name, (const char *)((g_str3DI)));
            ANIM_SLOT_AT(i)->loaded = 0;
        }
    }
}
