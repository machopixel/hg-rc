#include "../util/hudobj_init.h"
#include "../data/hudobject.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../fx/shot_unwatch.h"
#include "hudobj_set_3.h"
#include "../world/debris_find.h"
#include "hudobj_set_2.h"
#include "hudobj_set.h"
#include "../files/res_collect.h"
#include "../world/hudobj_hide.h"
#include "../routines.h"
#include "../crt/str_compare.h"
#include "hudobj_init.h"

/* A function of the DLL, as the 32-bit address it is stored under. */

// FUNCTION: HGSIM 0x10028810
void __cdecl HudObj_Init(HudPtr obj)
{
    obj->self = obj;
    obj->word6.u16 = 0;
    obj->at008.u32 = 0;
    obj->view.u32 = 0xFFFFFFFFu;
    Mem_Fill(obj->name, 0, sizeof(obj->name));
    obj->left.u16 = 0;
    obj->top.u16 = 0;
    obj->width.u16 = 0;
    obj->height.u16 = 0;
    obj->method104 = RT_HudObj_Init;
    obj->method108 = RT_HudObj_Method108Default;
    obj->method10c = RT_HudObj_SetWord8;
    obj->method110 = RT_HudObj_SetWordC;
    obj->method114 = RT_HudObj_SetName;
    obj->method118 = RT_HudObj_SetRect;
    obj->method11c = RT_HudObj_SetWord30;
    obj->method120 = RT_HudObj_SetSelection;
    obj->method124 = RT_HudObj_SetWordF4;
    obj->method128 = RT_HudObj_SetBounds;
    obj->method12c = RT_HudObj_SetWord6;
    obj->method130 = RT_HudObj_Show;
    obj->method134 = RT_HudObj_Hide;
    obj->method138 = 0;
    obj->method13c = 0;
    obj->method140 = 0;
    obj->method144 = 0;
}

// FUNCTION: HGSIM 0x10028981
void __cdecl HudObj_SetName(HudPtr obj, const char *s)
{
    Str_CopyN(obj->name, s, 0x20);
    obj->name[0x1f] = 0;
}
