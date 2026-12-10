#include "fx_draw.h"
#include "../data/viewlayout.h"
#include "../view/screen_types.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/targetrecord.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../fx/view_request.h"
#include "../render/render_screen.h"
#include "../misc/fns_1004.h"
#include "../debug/fns.h"
#include "ai_choose.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "cache_load.h"
#include "../ai/ai_state_2.h"
#include "gfx_draw.h"
#include "../data/effects.h"
#include "../data/hud.h"
#include "../data/readout.h"
#include "../data/renderconst.h"
#include "viewcalls.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../ai/group_leader_3.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gear/model_has.h"
#include "../misc/viewcalls.h"
#include "../render/gfx_draw.h"
#include "../world/fields.h"
#include "../util/vec_to.h"
static const float g_renderHundredC = 100.0f;  /* (was 0x1012b9c0) */

typedef int(__cdecl *W8xSeenFn)(uint32_t pane, uint32_t x, uint32_t y);
typedef void(__cdecl *W8xEdgeFn)(uint32_t pane, uint32_t *x, uint32_t *y);

/* The three coordinates the projection works on, also read back as the integers they are turned into. */
union W8xPoint {
    float f[3];
    uint32_t u[3];
};

/* The first 8 characters of a text, terminated (the original writes the end mark at [len + 1], len <= 7). */
static void W8x_Label(char *buf, const void *text)
{
    uint32_t len = Str_Length((const char *)text);

    Str_CopyN(buf, (const char *)text, 8);
    if ((int32_t)len >= 8)
        len = 7;
    buf[len + 1] = 0;
}

static int W8x_Shape(ScreenRect *pane, void *shape, uint32_t x, uint32_t y)
{
    return W30_Shape(pane, (const uint8_t *)(shape), 0, x, y);
}

// FUNCTION: HGSIM 0x1009a282
void __cdecl Hud_Marker(ViewLayout *obj, uint32_t x, uint32_t y, uint32_t z, char *name, int32_t a, int32_t b, uint32_t f)
{
    union W8xPoint p;
    void *pane = obj->pane;
    int seen;
    void *shape;

    p.u[0] = x;
    p.u[1] = y;
    p.u[2] = z;
    seen = Render_ProjectPoint(p.f);
    if (seen != 0 && obj->routines[1] != 0) {
        p.u[0] = (uint32_t)Render_Ftol((double)p.f[0]);
        p.u[1] = (uint32_t)Render_Ftol((double)p.f[1]);
        seen = View_Seen(obj->routines[1], pane, p.u[0], p.u[1]);
    }
    if (seen == 0)
        return;
    if (b > 4)
        b = 4;
    if (b > 0) {
        double limit = (double)Float_OfBits(f) / (double)g_renderHundredC;

        if (!((double)U32(((uint8_t *)g_readoutRanks), (uint32_t)b * 0x1d) >= limit))
            return;
    }
    if (a == 1)
        g_radarKind1 = 1;
    shape = Cache_Load((char *)(name), (char *)((void *)FILE_EXT(FX_SHP)), (uint32_t *)(0));
    if (shape == 0)
        return;
    W8x_Shape(pane, shape, p.u[0], p.u[1]);
    Name_Release((const uint32_t *)name, (const char *)FILE_EXT(FX_SHP));
}

// FUNCTION: HGSIM 0x1009a3b3
void __cdecl Hud_MarkUnits(ViewLayout *obj)
{
    UnitPtr me = PTRTAB(g_playerSelf);
    GearPtr mine = me->gearRec;
    uint32_t pos[3];
    char label[12];
    int32_t i;

    g_radarKind1 = 0;
    for (i = 0; i < g_unitCount; i++) {
        GearPtr other;
        UnitPtr o;
        int16_t flags;
        int k;

        if (i == ((s32a)g_playerSelf))
            continue;
        o = PTRTAB(i);
        other = UNIT(i)->gearRec;
        flags = o->flags.s16;
        if (!(flags & 0x1400) || (flags & 0x800) || (flags & 0x4000) || (flags & 0x16))
            continue;
        pos[0] = o->posX.u32;
        pos[1] = o->posY.u32;
        pos[2] = o->posZ.u32;
        k = Unit_SideOf(i);
        W8x_Label(label, (const void *)obj->labels[k + 3]);
        if (k == 1) {
            uint32_t r0, r1, r2, r3;

            Vec_ToAngles((float)((double)o->posX.f32 - (double)me->posX.f32),
                               (float)((double)o->posY.f32 - (double)me->posY.f32),
                               (float)((double)o->posZ.f32 - (double)me->posZ.f32), (float *)(&r0), (float *)(&r1), (float *)(&r2), (float *)(&r3));
            Hud_Marker(obj, pos[0], pos[1], pos[2], label, k, (int32_t)(other->atbdf.u32 - mine->atbe3.u32), r1);
        } else {
            Hud_Marker(obj, pos[0], pos[1], pos[2], label, k, 0, 0);
        }
    }
    for (i = 0; i < g_slotTableCount; i++) {
        TargetRecord *e = TGT_AT(i);
        int k;

        if (!(e->flags.s16 & 0x1400) || (e->flags.s16 & 0x1e))
            continue;
        SceneObj_GetPosition((int)e->object.u32, &pos[0], &pos[1], &pos[2]);
        k = Target_SideOf(i);
        W8x_Label(label, (const void *)obj->labels[k + 3]);
        Hud_Marker(obj, pos[0], pos[1], pos[2], label, k, 0, 0);
    }
}

// FUNCTION: HGSIM 0x1009a6f3
void __cdecl Hud_MarkTarget(ViewLayout *obj)
{
    union W8xPoint p;
    void *pane = obj->pane;
    uint32_t target;
    UnitPtr me;
    char label[12];
    int left = 2, seen;

    if (g_radarPane != 0)
        pane = g_radarPane;
    me = PTRTAB(g_playerSelf);
    p.u[0] = me->at0dc.u32;
    p.u[1] = me->at0e0.u32;
    p.u[2] = me->at0e4.u32;
    seen = Render_ProjectPoint(p.f);
    p.u[0] = (uint32_t)Render_Ftol((double)p.f[0]);
    p.u[1] = (uint32_t)Render_Ftol((double)p.f[1]);
    if (seen != 0 && obj->routines[1] != 0)
        seen = View_Seen(obj->routines[1], pane, p.u[0], p.u[1]);
    target = me->selection.u32;
    while (left != 0) {
        if (target != 0 && !(target & 0x1000)) {
            uint32_t idx = target & 0xff;
            const char *text;
            int sel, row;
            void *shape;

            switch (target & 0xf00) {
            case 0x200:
                sel = Unit_SideOf((int)idx);
                row = ((UNIT(idx)->flags.s16 & 0x1400) && !(UNIT(idx)->flags.s16 & 0x800)) ? 2 : 3;
                break;
            case 0x400:
                sel = Target_SideOf((int)idx);
                row = (TGT_AT(idx)->flags.s16 & 0x1400) ? 2 : 3;
                break;
            case 0x100:
                if (seen != 0)
                    sel = Model_HasBit(&g_nav.points[me->navSelection.u32], (int)g_ownSide) ? 1 : 0;
                else
                    sel = 0;
                row = 5;
                break;
            default:
                return;
            }
            if (seen == 0)
                row = 6;
            text = obj->labels[row * 3 + sel];
            if (text == 0)
                return;
            W8x_Label(label, text);
            shape = Cache_Load((char *)(label), (char *)((void *)FILE_EXT(FX_SHP)), (uint32_t *)(0));
            if (shape != 0) {
                if (seen != 0) {
                    W8x_Shape(pane, shape, p.u[0], p.u[1]);
                } else if (obj->routines[2] != 0) {
                    View_Edge(obj->routines[2], pane, &p.u[0], &p.u[0]);
                    W8x_Shape(pane, shape, p.u[0], p.u[1]);
                }
                Name_Release((const uint32_t *)label, (const char *)FILE_EXT(FX_SHP));
            }
        }
        /* the second marker: its point is handed on as the projected floats, not truncated */
        p.u[0] = Bits_OfFloat(me->at104);
        p.u[1] = Bits_OfFloat(me->at108);
        p.u[2] = Bits_OfFloat(me->at10c);
        seen = Render_ProjectPoint(p.f);
        if (seen != 0 && obj->routines[1] != 0)
            seen = View_Seen(obj->routines[1], pane, p.u[0], p.u[1]);
        target = me->navSelection.u32;
        left--;
    }
}

// FUNCTION: HGSIM 0x1009aac9
void __cdecl Hud_MarkNavPoints(ViewLayout *obj)
{
    void *pane = obj->pane;
    char label[12];
    int32_t i;

    if (g_radarPane != 0)
        pane = g_radarPane;
    for (i = 0; i < ((int32_t)g_nav.count); i++) {
        NavPoint *e = &g_nav.points[i];
        union W8xPoint p;
        const char *text;
        void *shape;
        int seen;

        if ((uint32_t)e->group != g_ownSide || e->state == 0 || ((int16_t)e->flags & 1))
            continue;
        if (e->node != 0) {
            Node_GetPosition(e->node, &p.u[0], &p.u[1], &p.u[2]);
        } else {
            p.u[0] = e->pos[0];
            p.u[1] = e->pos[1];
            p.u[2] = e->pos[2];
        }
        seen = Render_ProjectPoint(p.f);
        p.u[0] = (uint32_t)Render_Ftol((double)p.f[0]);
        p.u[1] = (uint32_t)Render_Ftol((double)p.f[1]);
        if (seen != 0 && obj->routines[1] != 0)
            seen = View_Seen(obj->routines[1], pane, p.u[0], p.u[1]);
        if (seen == 0)
            continue;
        if (Model_HasBit(e, (int)g_ownSide) != 0)
            text = obj->labels[13];
        else
            text = obj->labels[12];
        W8x_Label(label, text);
        shape = Cache_Load((char *)(label), (char *)((void *)FILE_EXT(FX_SHP)), (uint32_t *)(0));
        if (shape == 0)
            continue;
        W8x_Shape(pane, shape, p.u[0], p.u[1]);
        Name_Release((const uint32_t *)label, (const char *)FILE_EXT(FX_SHP));
    }
}
