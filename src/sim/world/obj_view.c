#include "../debug/camera_update.h"
#include "../data/vertex.h"
#include "../data/modelobject.h"
#include "../data/mesh.h"
#include "../render/render_defs.h"
#include "../hud/render_submit.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../gear/model_point.h"
#include "node_turn.h"
#include "../misc/fns_100d.h"
#include "../hud/weapon_muzzle.h"
#include "bits_of.h"
#include "../gear/light_shade.h"
#include "../render/render_draw_2.h"
#include "../view/detail.h"
#include "../data/collide.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../render/plugin.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../render/light_shade.h"
#include "obj_view.h"

#define W9H_FLAGS(obj) ((uint32_t)obj->owner->flags2)

#define W9H_LEVEL(obj) ((int32_t)(obj->owner->flags.u16 & 0xf0) >> 4)

// FUNCTION: HGSIM 0x10032a10
uint32_t __cdecl Obj_ViewColour(const ModelPoly *obj, const SceneVertex *b, uint32_t colour, uint32_t d)
{
    uint32_t hi = 0, lo = 0, mid = 0;
    int32_t shade = 0;
    uint32_t kind = colour & 0xf000;
    uint32_t flags = W9H_FLAGS(obj);
    ProjVertex *const *list = g_projList;
    int32_t level, i, t;

    if (g_renderOptions.drawMode != 0) {
        if (g_renderOptions.viewMode == 1) {
            switch (obj->owner->at034.u32) {
            case 0:
                return 0xa;
            case 1:
                return 0x1f;
            case 2:
                return 0x14;
            case 3:
                return 0x18;
            case 5:
                return 1;
            case 6:
                return 0x17;
            case 7:
                return 0xf;
            default:
                return 0xfe;
            }
        }
        if (g_renderOptions.viewMode == 2) {
            uint32_t v = obj->owner->flags.u16 & 0x10f;

            if ((int32_t)v > 0x100) {
                if (v == 0x101)
                    return 0x17;
                if (v == 0x102)
                    return 7;
                if (v == 0x104)
                    return 0x1f;
                return 0xfe;
            }
            if (v == 0x100)
                return 0xf;
            switch (v) {
            case 0:
                return 0xa;
            case 1:
                return 0x14;
            case 2:
                return 1;
            case 4:
                return 0x1c;
            default:
                return 0xfe;
            }
        }
        if (g_renderOptions.drawMode == 1 && kind != 0x3000) {
            if (kind == 0x8000 || kind == 0x9000)
                return colour;
            if ((flags & 0x200) != 0)
                return 0x17;
            if ((flags & 0x400) != 0)
                return (kind == 0x1000 || kind == 0 || kind == 0x4000) ? 7 : colour;
            if ((flags & 0x100) != 0 || (flags & 0x50) != 0) {
                level = W9H_LEVEL(obj);
                if (level < 1)
                    return 0x17;
                return level < 8 ? 0x1f : 4;
            }
            if ((flags & 0x20) == 0 && (flags & 0x60) == 0 && (flags & 0x10) == 0)
                return 1;
        } else if (g_renderOptions.drawMode == 3) {
            if ((flags & 0x200) != 0)
                return 0x17;
            if ((flags & 0x400) != 0)
                return 7;
            if ((flags & 0x100) != 0) {
                level = W9H_LEVEL(obj);
                colour = level < 1 ? 0x10 : level < 8 ? 0x1f : 4;
                shade = Light_ShadeLevel(obj, b, 0xff, Float_OfBits(d));
                colour += (uint32_t)(((int32_t)((uint32_t)shade * 48u) / 15) >> 4);
                return colour | 0x1000;
            }
            return 1;
        } else if (g_renderOptions.drawMode == 4) {
            if ((flags & 0x200) != 0)
                return 0x17;
            if ((flags & 0x400) != 0)
                return 7;
            if ((flags & 0x100) != 0) {
                level = W9H_LEVEL(obj);
                if (level == 0)
                    colour = 0x10;
                else if (g_screenNoiseY != 0 && Rand_Mod(100) > 0x14)
                    colour = 0x10;
                else
                    colour = level < 8 ? 0x1f : 4;
                return 0x2000 | colour;
            }
            return 1;
        }
    }
    switch (kind) {
    case 0:
        lo = (colour & 0xff) >> 4;
        if (g_renderOptions.palettePick != 0) {
            lo >>= 2;
            mid = 0xf0;
        } else {
            mid = (colour & 0xf00) >> 4;
        }
        return mid | lo;
    case 0x8000:
    case 0x9000:
        return colour;
    case 0x3000:
        if (g_renderOptions.lightLevel == 0)
            return colour;
        if ((g_renderOptions.lightLevel & flags) == 0)
            return colour;
        kind = 0x1000;
        lo = colour & 0xf0;
        break;
    case 0x2000:
    case 0x5000:
    case 0x6000:
    case 0x7000:
    case 0xb000:
    case 0xc000:
    case 0xd000:
    case 0xe000:
        lo = 0xff;
        if (g_renderOptions.lightLevel != 0)
            kind = 0x1000;
        else
            hi = colour & 0xff;
        break;
    default:
        lo = colour & 0xff;
        if ((flags & 0x400) != 0)
            return colour;
        break;
    }
    if ((flags & 0x400) != 0) {
        shade = 0xf;
    } else {
        Light_ShadePolygon(obj, b, list, lo);
        /* 1.2 (0x10026610): the light is +0x3c's low byte, its other bytes the colour */
        shade = Render_Ftol((double)(list[0]->light.s32 & 0xff) / 31.0 * 7.0 + 0.5);
    }
    if (g_renderOptions.drawMode != 3 && ((flags & 0x100) != 0 || (flags & 0xf0) == 0x50)) {
        level = W9H_LEVEL(obj);
        if (level > 0) {
            if (g_collide.shadeByLevel != 0) {
                shade += Render_Ftol((double)level * ((double)(int32_t)(15u - (uint32_t)shade) / 15.0));
                for (i = 0; i < ((int32_t)g_projCount); i++) {
                    ProjVertex *v = list[i];

                    v->light.s32 += Render_Ftol((double)level * ((double)(int32_t)(15u - (v->light.u32 & 0xff)) / 15.0));
                }
            } else {
                t = Render_Ftol((double)(16 - level) / 16.0);
                shade = Render_Ftol((double)t * (double)shade) & 0xf;
                for (i = 0; i < ((int32_t)g_projCount); i++) {
                    ProjVertex *v = list[i];

                    /* 1.2 keeps +0x3c & 0xffffff: the old light byte stays ORed in and the blue byte is lost */
                    v->light.s32 = (Render_Ftol((double)t * (double)(v->light.s32 & 0xff)) & 0xf) |
                                   (v->light.s32 & 0xffffff);
                }
            }
        }
    }
    switch (kind) {
    case 0x2000:
    case 0x5000:
    case 0x6000:
    case 0x7000:
    case 0xb000:
    case 0xc000:
    case 0xd000:
    case 0xe000:
        shade = (int32_t)((uint32_t)shade << 8);
        mid = 0;
        break;
    default:
        mid = g_renderOptions.palettePick != 0 ? 0xf0 : (colour & 0xf00) >> 4;
        break;
    }
    return kind | hi | mid | (uint32_t)shade;
}
