/* The HUD objects' methods by name (hudobj.h). */
#include "../hud/hudobj.h"
#include "../data/hudobject.h"
#include "../routines.h"
#include "../util/access.h"
#include "../hud/cockpit_load_2.h"
#include "../hud/hud_draw.h"
#include "../hud/hud_draw_21.h"
#include "../hud/hud_draw_6.h"
#include "../hud/hudobj_hide.h"
#include "../hud/hudobj_init.h"
#include "../hud/hudobj_method108.h"
#include "../hud/hudobj_set_4.h"
#include "../hud/hudobj_set_5.h"
#include "hudobj.h"

void __cdecl HudObj_Init(HudPtr obj);
void __cdecl HudObj_Method108Default(const void *a);
void __cdecl HudObj_SetWord8(HudPtr obj, uint32_t value);
void __cdecl HudObj_SetWordC(HudPtr p, uint32_t value);
void __cdecl HudObj_SetName(HudPtr obj, const char *s);
void __cdecl HudObj_SetRect(HudPtr dst, const void *src);
void __cdecl HudObj_SetWord30(HudPtr p, uint32_t v);
void __cdecl HudObj_SetSelection(HudPtr obj, void *value);
void __cdecl HudObj_SetWordF4(HudPtr obj, void *value);
void __cdecl HudObj_SetWord6(HudPtr obj, int16_t value);
void __cdecl HudObj_Show(HudPtr obj);
void __cdecl HudObj_Hide(HudPtr obj);
void __cdecl Hud_DrawPaneRect(HudPtr p);
void __cdecl Hud_DrawRange(HudPtr p);
void __cdecl Hud_DrawWeaponSlot(HudPtr p);
void __cdecl Hud_DrawViewPane(HudPtr p);
void __cdecl Hud_DrawTargetView(HudPtr p);
void __cdecl Hud_DrawTargetPane(HudPtr p);
void __cdecl Hud_DrawObjectivesScreen(HudPtr p);
void __cdecl Hud_DrawSidePanel(HudPtr p);
void __cdecl Hud_DrawMessageBlock(HudPtr p);
void __cdecl Hud_DrawStatusText(HudPtr p);
void __cdecl Hud_DrawAlarm(HudPtr p);
void __cdecl Hud_DrawScore(HudPtr p);
void __cdecl Hud_DrawWeaponPanel(HudPtr p);
void __cdecl Hud_DrawPanelFrame(HudPtr p);
void __cdecl Hud_DrawRangeAlt(HudPtr p);
void __cdecl HudObj_ReplayIf(HudPtr p);
void __cdecl HudObj_Replay(HudPtr p);

void __cdecl HudObj_Method108(HudPtr obj)
{
    switch (obj->method108) {
    case RT_HudObj_Method108Default:
        HudObj_Method108Default(obj);
        break;
    }
}

void __cdecl HudObj_Method10c(HudPtr obj, uint32_t value)
{
    switch (obj->method10c) {
    case RT_HudObj_SetWord8:
        HudObj_SetWord8(obj, value);
        break;
    }
}

void __cdecl HudObj_Method110(HudPtr obj, uint32_t value)
{
    switch (obj->method110) {
    case RT_HudObj_SetWordC:
        HudObj_SetWordC(obj, value);
        break;
    }
}

void __cdecl HudObj_Method114(HudPtr obj, const char *text)
{
    switch (obj->method114) {
    case RT_HudObj_SetName:
        HudObj_SetName(obj, text);
        break;
    }
}

void __cdecl HudObj_Method118(HudPtr obj, const void *src)
{
    switch (obj->method118) {
    case RT_HudObj_SetRect:
        HudObj_SetRect(obj, src);
        break;
    }
}

void __cdecl HudObj_Method11c(HudPtr obj, uint32_t value)
{
    switch (obj->method11c) {
    case RT_HudObj_SetWord30:
        HudObj_SetWord30(obj, value);
        break;
    }
}

void __cdecl HudObj_Method120(HudPtr obj, void *value)
{
    switch (obj->method120) {
    case RT_HudObj_SetSelection:
        HudObj_SetSelection(obj, value);
        break;
    }
}

void __cdecl HudObj_Method124(HudPtr obj, void *value)
{
    switch (obj->method124) {
    case RT_HudObj_SetWordF4:
        HudObj_SetWordF4(obj, value);
        break;
    }
}

void __cdecl HudObj_Method12c(HudPtr obj, uint32_t value)
{
    switch (obj->method12c) {
    case RT_HudObj_SetWord6:
        HudObj_SetWord6(obj, (int16_t)value);
        break;
    }
}

void __cdecl HudObj_Method130(HudPtr obj)
{
    switch (obj->method130) {
    case RT_HudObj_Show:
        HudObj_Show(obj);
        break;
    }
}

void __cdecl HudObj_Method134(HudPtr obj)
{
    switch (obj->method134) {
    case RT_HudObj_Hide:
        HudObj_Hide(obj);
        break;
    }
}

void __cdecl HudObj_Method138(HudPtr obj)
{
    switch (obj->method138) {
    case RT_Hud_DrawPaneRect:
        Hud_DrawPaneRect(obj);
        break;
    case RT_Hud_DrawRange:
        Hud_DrawRange(obj);
        break;
    case RT_Hud_DrawWeaponSlot:
        Hud_DrawWeaponSlot(obj);
        break;
    }
}

void __cdecl HudObj_Method13c(HudPtr obj)
{
    switch (obj->method13c) {
    case RT_Hud_DrawViewPane:
        Hud_DrawViewPane(obj);
        break;
    case RT_Hud_DrawTargetView:
        Hud_DrawTargetView(obj);
        break;
    case RT_Hud_DrawTargetPane:
        Hud_DrawTargetPane(obj);
        break;
    case RT_Hud_DrawObjectivesScreen:
        Hud_DrawObjectivesScreen(obj);
        break;
    case RT_Hud_DrawSidePanel:
        Hud_DrawSidePanel(obj);
        break;
    case RT_Hud_DrawMessageBlock:
        Hud_DrawMessageBlock(obj);
        break;
    case RT_Hud_DrawStatusText:
        Hud_DrawStatusText(obj);
        break;
    case RT_Hud_DrawAlarm:
        Hud_DrawAlarm(obj);
        break;
    case RT_Hud_DrawScore:
        Hud_DrawScore(obj);
        break;
    case RT_Hud_DrawWeaponPanel:
        Hud_DrawWeaponPanel(obj);
        break;
    }
}

void __cdecl HudObj_Method140(HudPtr obj)
{
    switch (obj->method140) {
    case RT_Hud_DrawPanelFrame:
        Hud_DrawPanelFrame(obj);
        break;
    case RT_Hud_DrawRangeAlt:
        Hud_DrawRangeAlt(obj);
        break;
    }
}

void __cdecl HudObj_Method144(HudPtr obj)
{
    switch (obj->method144) {
    case RT_HudObj_ReplayIf:
        HudObj_ReplayIf(obj);
        break;
    case RT_HudObj_Replay:
        HudObj_Replay(obj);
        break;
    }
}
