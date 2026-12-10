#include "../ai/hudobj_fill.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/menus.h"
#include "../data/missions.h"
#include "../data/hud.h"
#include "../data/texts.h"
#include "../crt/str_compare.h"
#include "hudobj_fill.h"

/*
 * Shared body of the three routines, over the objectives of the side [g_ownSide] (g_missions). obj is the menu
 * (Menu, data/menus.h) and item the one whose text and option it fills (+0x1c / +0x24 for item 0, +0x44 / +0x4c
 * for 2, +0x6c / +0x74 for 4); rec is that item's MenuOption; code is the objective type looked for. The objective is found afresh from [g_ownSide]
 * on every pass, as the original does.
 */
static void Fill(Menu *obj, void *rec, int item, uint32_t code)
{
    MissionSide *block = &g_missions.sides[g_ownSide];
    int i;

    if (obj == 0)
        return;
    if (rec == 0)
        return;
    if (((MenuOption *)rec)->list == 0)
        return;
    MENU_ITEMS(obj)[item].option->arg = 0;
    Str_Copy((char *)MENU_ITEMS(obj)[item].text, g_text.noMessage);
    for (i = 0; i < block->rowCount; i++) {
        const MissionRow *entry = &g_missions.sides[g_ownSide].rows[i];

        if (entry->visible != 0 && entry->type == code) {
            Str_Copy((char *)MENU_ITEMS(obj)[item].text, entry->text);
            MENU_ITEMS(obj)[item].option->arg = (uint32_t)i;
        }
    }
}

// FUNCTION: HGSIM 0x10010183
void __cdecl HudObj_FillFirst(void *obj, void *rec)
{
    Fill(obj, rec, 0, 0x8000);
}

// FUNCTION: HGSIM 0x10010267
void __cdecl HudObj_FillSecond(void *obj, void *rec)
{
    Fill(obj, rec, 2, 0x8001);
}

// FUNCTION: HGSIM 0x1001034b
void __cdecl HudObj_FillThird(void *obj, void *rec)
{
    Fill(obj, rec, 4, 0x8002);
}
