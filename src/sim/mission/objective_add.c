#include "../menu/objective_add.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../data/missions.h"
#include "../menu/menucalls.h"
#include "../net/hud_save.h"
#include "../misc/misc_defs_3.h"
#include "../menu/panel_open.h"
#include "panel_close.h"
#include "../gear/sound_pan.h"
#include "../hud/hudobj_set_2.h"
#include "../fx/shot_unwatch.h"
#include "../misc/fns_1004.h"
#include "weapon_selected.h"
#include "../ai/weapon_select_2.h"
#include "../world/str_compare.h"
#include "../crt/crt_c.h"
#include "../view/view.h"
#include "../world/cell_insert.h"
#include "../world/bits_of.h"
#include "../files/crt_f.h"
#include "../ai/group_place.h"
#include "mercs_load.h"
#include "../hud/hud_draw_3.h"
#include "../world/keyboard_flush.h"
#include "../data/objectives.h"
#include "../data/views.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/str_compare.h"
#include "../debug/error_system.h"
#include "objective_add.h"
static const char g_strTooManyProjectFileEntries[32] = "Too many project file entries";  /* Too many project file entries (was 0x10149dd0) */

#define GROUP_NAME(i, j) ((const char *)(g_missionSides.table[i] + (uint32_t)(j) * 0x97u + 0x70u))

// FUNCTION: HGSIM 0x1007950a
uint32_t __cdecl Objective_MarkAll(const char *name)
{
    uint32_t mask = 0;
    int i, j;

    if (*name == 0)
        return 0;
    for (i = 0; i < g_missions.sideCount; i++) {
        if (g_missionSides.table[i] == 0)
            continue;
        for (j = 0; j < g_missions.sides[i].rowCount; j++) {
            uint8_t state = g_missions.sides[i].rows[j].state;

            if (state != 0 && state != 1 && state != 7)
                continue;
            if (Str_CompareNoCase(name, GROUP_NAME(i, j)) != 0)
                continue;
            mask |= 1u << (j & 31);
            mask |= (1u << (i & 31)) << 16;
            g_missions.sides[i].rows[j].state = 7;
        }
    }
    return mask;
}

// FUNCTION: HGSIM 0x10079664
void __cdecl Objective_AddIds(const char *name, uint32_t bits, uint32_t value)
{
    int i, j;

    for (i = 0; i < g_missions.sideCount; i++) {
        if (g_missionSides.table[i] == 0)
            continue;
        for (j = 0; j < 0x400; j++) {
            MissionRow *rec = &g_missions.sides[i].rows[j];
            uint32_t n;

            if (rec->state != 7)
                continue;
            if (Str_CompareNoCase(name, GROUP_NAME(i, j)) != 0)
                continue;
            if ((rec->type & bits) == 0)
                continue;
            n = rec->idCount;
            if (n >= MISSION_IDS)
                continue;
            rec->idCount = (uint8_t)(rec->idCount + 1);
            rec->ids[n] = (uint16_t)value;
            Objective_IdAdded();
        }
    }
}

// FUNCTION: HGSIM 0x10079b68
int __cdecl Objective_Start(MissionSide *obj, uint32_t a)
{
    int found = 0;
    uint32_t e0 = 0, e4 = 0, e8 = 0, ec = 0;

    g_objectiveTime = ((s32a)g_simTime) / 0xb5;
    /* the first row's first id: its index (low byte) and kind (high byte, 1) */
    if (obj->rows[0].idCount != 0 && obj->rows[0].ids[0] >> 8 == 1) {
        uint32_t index = (uint8_t)obj->rows[0].ids[0];

        if ((int32_t)index < ((int32_t)g_nav.count)) {
            e4 = g_nav.points[index].pos[0];
            e8 = g_nav.points[index].pos[1];
            ec = g_nav.points[index].pos[2];
            e0 = g_nav.points[index].value14;
            found = 1;
        }
    }
    Group_PlaceLeader(a, e4, e8, ec, e0);
    obj->startTime = g_objectiveTime;
    obj->rows[0].startTime = g_objectiveTime;
    return found;
}

// FUNCTION: HGSIM 0x1007e570
uint8_t *__cdecl ProjFile_FindEntry(const char *name, int create)
{
    const uint8_t *p = (const uint8_t *)name;
    uint32_t hash = 0;
    uint32_t chain;
    ProjFileEntry *e;

    while (*p != 0) {
        uint32_t low;

        hash += (uint32_t)(*p | 0x20);
        p++;
        low = hash & 0xffffu;
        hash = (hash & 0xffff0000u) | (((low << 1) | (low >> 15)) & 0xffffu);
    }
    chain = hash % 0x65u;
    for (e = g_projFileChains[chain]; e != 0; e = e->next) {
        if (Str_CompareNoCase(e->name, name) == 0)
            return (uint8_t *)e;
    }
    if (create == 0)
        return 0;
    if (g_projFileCount >= 0xc8)
        Error_System(0x23, (g_strTooManyProjectFileEntries), 0);
    e = &g_projectFiles[g_projFileCount];   /* g_projectFiles' byte block holds the entries */
    g_projFileCount = (int32_t)(u32a)(((u32a)g_projFileCount) + 1);
    Str_Copy(e->name, name);
    e->next = g_projFileChains[chain];
    g_projFileChains[chain] = e;
    return (uint8_t *)e;
}
