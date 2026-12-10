/* The in-game menus' routines by name (menucalls.h). */
#include "../menu/menucalls.h"
#include "../data/menus.h"
#include "../routines.h"
#include "../util/access.h"
#include "../core/options_get.h"
#include "../core/options_set.h"
#include "../files/settings_apply_2.h"
#include "../files/settings_get_5.h"
#include "../files/settings_set_3.h"
#include "../gear/model_copy.h"
#include "../hud/hudobj_fill.h"
#include "../hud/hudobj_fill_2.h"
#include "../menu/menu_fill.h"
#include "../menu/menu_key.h"
#include "../menu/menu_on.h"
#include "../menu/menu_set_3.h"
#include "../menu/menu_set_5.h"
#include "../menu/menu_set_7.h"
#include "../menu/menu_slot_2.h"
#include "../menu/menu_unit.h"
#include "menucalls.h"
#include "../mission/mission_clear.h"
#include "../mission/mission_clear_2.h"
#include "../mission/mission_clear_3.h"
#include "../sound/audio_get.h"
#include "../sound/audio_set.h"
#include "../sound/audio_set_2.h"
#include "../sound/audio_volume.h"
#include "../menu/menu_set_6.h"

uint32_t __cdecl Group_OwnProfile(int32_t ignored);
int32_t __cdecl Menu_SlotState(int32_t i);
void __cdecl Menu_SetRecordRoutine(const void *a, const void *b);
int32_t __cdecl Unit_SlotOrder(int32_t value);
uint32_t __cdecl Menu_SetProfile(uint32_t a, uint32_t second);
void __cdecl Model_CopyTag(const Menu *src, MenuOption *dst);
void __cdecl Menu_SetState2D(int index, int unused);
void __cdecl Debug_SlotAttack(int slot, int unused);
void __cdecl Menu_SetMode2(int value, int unused);
void __cdecl Menu_SetState22(int index, int unused);
void __cdecl Debug_SlotState1(int slot, int unused);
void __cdecl Menu_SetMode3(int value, int unused);
void __cdecl Menu_SetState47(int index, int unused);
void __cdecl Debug_SlotState5(int slot, int unused);
void __cdecl Menu_SetMode6(int value, int unused);
void __cdecl HudObj_FillFirst(void *obj, void *rec);
void __cdecl Mission_ClearRow(int arg);
void __cdecl HudObj_FillSecond(void *obj, void *rec);
void __cdecl Mission_ClearObjective(int n);
void __cdecl HudObj_FillThird(void *obj, void *rec);
void __cdecl Mission_ClearRowB(int index);
void *__cdecl Menu_UnitStateText(const void *unused1, const void *arg, uint32_t unused3, uint32_t unused4, uint32_t unused5);
void __cdecl Menu_CycleItem(uint8_t *menu, MenuOption *item, int32_t row, uint32_t x, uint32_t y, Menu *state);

int __cdecl Audio_VolumeScaled(int unused);
int32_t __cdecl Options_Get(uint32_t code);
void __cdecl Options_Set(int option, uint32_t value);
void __cdecl Audio_SetBrightness(int unused, int value);
void __cdecl Audio_SetVolume(int unused, int value);
void __cdecl Audio_ApplyVolume(int unused);
int __cdecl Settings_GetParticles(int unused);
void __cdecl Settings_SetParticles(uint32_t unused, uint32_t value);
int __cdecl Settings_GetLights(int unused);
int __cdecl Settings_SetLights(int unused, int b);
int __cdecl Settings_GetShadows(int unused);
void __cdecl Settings_SetShadows(int unused, int value);
uint32_t __cdecl Settings_GetWord64(uint32_t unused);
void __cdecl Settings_SetWord64(int unused, uint32_t value);
uint32_t __cdecl Audio_GetOption(int which);
void __cdecl Audio_SetOptionLive(int index, uint32_t value);
void __cdecl Audio_SetOption(int32_t which, uint32_t value);
void __cdecl Audio_ApplySavedOption(int32_t which);
uint32_t __cdecl Settings_GetSound3d(uint32_t unused);
void __cdecl Menu_OnKey(const void *a, const void *b, int c, uint32_t d, uint32_t e, Menu *obj);
void __cdecl Menu_KeyMatches(const void *a, const void *b, int value, uint32_t d, uint32_t e, Menu *obj);
void __cdecl Menu_DrawItem(uint8_t *menu, MenuOption *item, int32_t row, int32_t x, int32_t y, Menu *state);
void __cdecl Menu_ChoiceItem(void *panel, MenuOption *item, int32_t row, int32_t x, int32_t y, Menu *menu);
int __cdecl Menu_FillSlotEntry(const void *unused, void *obj);
int __cdecl HudObj_FillAll(const void *a, void *b);
int32_t __cdecl Settings_ApplyAll(const void *unused1, const void *unused2);


/* The menus' check routines (data/menus.c, menus9.c: squad and command point channels, combat variables). The
   original called the word at +0x14 with (entry, menu). */
int __cdecl Menu_Check(MenuCheckRt routine, void *entry, void *menu)
{
    switch (routine.id) {
    case RT_Menu_FillSlotEntry:
        return Menu_FillSlotEntry(entry, menu);
    case RT_HudObj_FillAll:
        return HudObj_FillAll(entry, menu);
    case RT_Settings_ApplyAll:
        return (int)Settings_ApplyAll(entry, menu);
    }
    return 0;
}

void __cdecl MenuOption_Setup(void *option, void *a, void *b)
{
    switch (((const MenuOption *)option)->setup) {
    case RT_Model_CopyTag:
        Model_CopyTag(a, b);
        break;
    case RT_Menu_SetRecordRoutine:
        Menu_SetRecordRoutine(a, b);
        break;
    case RT_HudObj_FillFirst:
        HudObj_FillFirst(a, b);
        break;
    case RT_HudObj_FillSecond:
        HudObj_FillSecond(a, b);
        break;
    case RT_HudObj_FillThird:
        HudObj_FillThird(a, b);
        break;
    }
}

uint32_t __cdecl MenuOption_Get(void *option, uint32_t arg)
{
    switch (((const MenuOption *)option)->get) {
    case RT_Options_Get:
        return (uint32_t)Options_Get(arg);
    case RT_Menu_SlotState:
        return (uint32_t)Menu_SlotState((int32_t)arg);
    case RT_Group_OwnProfile:
        return Group_OwnProfile((int32_t)arg);
    case RT_Unit_SlotOrder:
        return (uint32_t)Unit_SlotOrder((int32_t)arg);
    case RT_Audio_VolumeScaled:
        return (uint32_t)Audio_VolumeScaled((int)arg);
    case RT_Settings_GetParticles:
        return (uint32_t)Settings_GetParticles((int)arg);
    case RT_Settings_GetLights:
        return (uint32_t)Settings_GetLights((int)arg);
    case RT_Settings_GetShadows:
        return (uint32_t)Settings_GetShadows((int)arg);
    case RT_Settings_GetWord64:
        return Settings_GetWord64(arg);
    case RT_Audio_GetOption:
        return Audio_GetOption((int)arg);
    case RT_Settings_GetSound3d:
        return Settings_GetSound3d(arg);
    }
    return 0;
}

void __cdecl MenuOption_Set(void *option, uint32_t arg, uint32_t value)
{
    switch (((const MenuOption *)option)->set) {
    case RT_Audio_SetBrightness:
        Audio_SetBrightness((int)arg, (int)value);
        break;
    case RT_Audio_SetOptionLive:
        Audio_SetOptionLive((int)arg, value);
        break;
    }
}

uint32_t __cdecl MenuOption_Index(void *option, uint32_t arg, uint32_t value)
{
    switch (((const MenuOption *)option)->index) {
    case RT_Options_Set:
        Options_Set((int)arg, value);
        break;
    case RT_Menu_SetProfile:
        return Menu_SetProfile(arg, value);
    case RT_Menu_SetState2D:
        Menu_SetState2D((int)arg, (int)value);
        break;
    case RT_Debug_SlotAttack:
        Debug_SlotAttack((int)arg, (int)value);
        break;
    case RT_Menu_SetMode2:
        Menu_SetMode2((int)arg, (int)value);
        break;
    case RT_Menu_SetState22:
        Menu_SetState22((int)arg, (int)value);
        break;
    case RT_Debug_SlotState1:
        Debug_SlotState1((int)arg, (int)value);
        break;
    case RT_Menu_SetMode3:
        Menu_SetMode3((int)arg, (int)value);
        break;
    case RT_Menu_SetState47:
        Menu_SetState47((int)arg, (int)value);
        break;
    case RT_Debug_SlotState5:
        Debug_SlotState5((int)arg, (int)value);
        break;
    case RT_Menu_SetMode6:
        Menu_SetMode6((int)arg, (int)value);
        break;
    case RT_Mission_ClearRow:
        Mission_ClearRow((int)arg);
        break;
    case RT_Mission_ClearObjective:
        Mission_ClearObjective((int)arg);
        break;
    case RT_Mission_ClearRowB:
        Mission_ClearRowB((int)arg);
        break;
    case RT_Audio_SetVolume:
        Audio_SetVolume((int)arg, (int)value);
        break;
    case RT_Settings_SetParticles:
        Settings_SetParticles(arg, value);
        break;
    case RT_Settings_SetLights:
        return (uint32_t)Settings_SetLights((int)arg, (int)value);
    case RT_Settings_SetShadows:
        Settings_SetShadows((int)arg, (int)value);
        break;
    case RT_Settings_SetWord64:
        Settings_SetWord64((int)arg, value);
        break;
    case RT_Audio_SetOption:
        Audio_SetOption((int32_t)arg, value);
        break;
    }
    return 0;
}

void __cdecl MenuOption_Ctx(void *option, uint32_t arg)
{
    switch (((const MenuOption *)option)->ctx) {
    case RT_Audio_ApplyVolume:
        Audio_ApplyVolume((int)arg);
        break;
    case RT_Audio_ApplySavedOption:
        Audio_ApplySavedOption((int32_t)arg);
        break;
    }
}

const char *__cdecl MenuList_Text(void *list, uint8_t *menu, MenuOption *item, int32_t row, uint32_t x, uint32_t y,
                                  Menu *state)
{
    switch (((const MenuList0 *)list)->routine) {
    case RT_Menu_UnitStateText:
        return (const char *)Menu_UnitStateText(menu, item, (uint32_t)row, x, y);
    }
    (void)state;
    return 0;
}

void __cdecl MenuItem_Draw(void *item, uint8_t *s, void *arg, int32_t row, int32_t x, int32_t y, Menu *menu)
{
    switch (((const MenuItem *)item)->draw) {
    case RT_Menu_CycleItem:
        Menu_CycleItem(s, (MenuOption *)arg, row, (uint32_t)x, (uint32_t)y, menu);
        break;
    case RT_Menu_OnKey:
        Menu_OnKey(s, arg, row, (uint32_t)x, (uint32_t)y, menu);
        break;
    case RT_Menu_KeyMatches:
        Menu_KeyMatches(s, arg, row, (uint32_t)x, (uint32_t)y, menu);
        break;
    case RT_Menu_DrawItem:
        Menu_DrawItem(s, (MenuOption *)arg, row, x, y, menu);
        break;
    case RT_Menu_ChoiceItem:
        Menu_ChoiceItem(s, arg, row, x, y, menu);
        break;
    }
}
