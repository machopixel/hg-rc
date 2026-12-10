#include "../render/render_defs.h"
#include "../data/resstream.h"
#include "../data/looknode.h"
#include "../weapon/weapon_check.h"
#include "../render/model_get.h"
#include "../world/model_point.h"
#include "../gear/model_set.h"
#include "../world/obj_floor.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "../crt/crt_c.h"
#include "../crt/crt_str_2.h"
#include "../render/render_take.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../world/cache_dump.h"
#include "../hud/hud_draw_8.h"
#include "../world/keyboard_flush.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "../debug/debug_log.h"
#include "../debug/error_system.h"
#include "../files/res_free.h"
#include "namegroup_ensure.h"
#include "../render/texture_set_2.h"
#include "../render/texture_set_3.h"
#include "../render/texture_set_4.h"
#include "../files/res_parse.h"
static const char g_str0[4] = "0";  /* 0 (was 0x10152484) */

/* The name of group number n (its first frame in the texture name table). */
#define W7Q_GROUP_NAME(n) ((char *)W31_NAME((n), 0))
/* The group number of texture slot i. */
#define W7Q_ENTRY_GROUP(i) (g_textureSlots[(i)].group)

// FUNCTION: HGSIM 0x100da14c
int __cdecl NameGroup_Ensure(void *info, void *out)
{
    MltRecord *a = info;
    TltRecord *look = out;
    char *name;
    int found = 0;
    int32_t i;

    if (a == 0 || (int8_t)a->texture[0] == 0)
        return 0;
    if (((int32_t)g_textureTableState) == -2)
        Texture_ResetAll();
    name = a->texture;
    if (a->kind.s32 == 3) {
        for (i = 0; i < g_missionNames.count; i++) {
            int32_t group = W7Q_ENTRY_GROUP(i);
            const char *known;

            if (group == -1)
                continue;
            known = W7Q_GROUP_NAME(group);
            if (Crt_StrNICmp((const uint8_t *)name, (const uint8_t *)known, Str_Length(known)) == 0) {
                found = 1;
                look->slot = (uint32_t)i;
                break;
            }
        }
        if (found == 0) {
            if (g_missionNames.count > 0xff) {
                g_missionNames.count = (int32_t)(u32a)(0xff);
            } else {
                int32_t last = a->lastFrame + 1;
                int32_t k;
                int16_t fields;

                for (k = a->firstFrame; k < last; k++) {
                    char texture[0x20];
                    char number[8];

                    Mem_Fill(texture, 0, 0x20);
                    Str_Cat(texture, name);
                    if (k < 10)
                        Str_Cat(texture, (g_str0));
                    Str_Cat(texture, Text_IntToRadix(k, number, 10));
                    Texture_Register(texture, -1, 1);
                }
                Texture_SetGroup(g_missionNames.count, -1);
                fields = (int16_t)(0xb5 / a->period);
                Texture_SetPeriod((int16_t)((u32a)g_missionNames.count), fields);
                Texture_SetMode((short)((u32a)g_missionNames.count), 1);
                look->slot = ((u32a)g_missionNames.count);
                g_missionNames.count = (int32_t)(u32a)((u32a)g_missionNames.count + (1));
            }
        }
    } else {
        for (i = 0x100; i < g_missionNames.limit; i++) {
            int32_t group = W7Q_ENTRY_GROUP(i);
            const char *known;

            if (group == -1)
                continue;
            known = W7Q_GROUP_NAME(group);
            if (Str_CompareN(name, known, Str_Length(known)) == 0) {
                found = 1;
                look->slot = (uint32_t)i;
                break;
            }
        }
        if (found == 0) {
            if (g_missionNames.limit > 0x1ff) {
                g_missionNames.limit = (int32_t)(u32a)(0x1ff);
            } else {
                Texture_Register(name, -1, a->kind.s32 == 2 ? 1 : 0);
                Texture_SetGroup(g_missionNames.limit, -1);
                look->slot = ((u32a)g_missionNames.limit);
                g_missionNames.limit = (int32_t)(u32a)((u32a)g_missionNames.limit + (1));
            }
        }
    }
    return 1;
}

// FUNCTION: HGSIM 0x100dafa8
int __cdecl NameRecord_Build(void *src, W7qVisitFn visit)
{
    union { uint8_t b[0x14]; ResKey k; } name;
    const ResRefChunk *chunk = (const ResRefChunk *)src;
    ResStream found;
    int go = 1;
    int result = 0;
    ResStream *object;

    name.k.id = chunk->key.id;
    Str_CopyN(name.k.name, chunk->key.name, 0xc);
    name.k.name[0xc] = 0;
    if ((name.k.id == -2 || name.k.id == -1) && (int8_t)name.k.name[0] == 0x5e) {
        if (g_missionNames.block == 0) {
            Error_System(0x39, (const char *)(0));
            go = 0;
        } else if (g_missionNames.at < g_missionNames.entries) {
            Str_CopyN(name.k.name, (const char *)(g_missionNames.block + ((u32a)g_missionNames.at) * 0xcu + 8u),
                      0xc);
            g_missionNames.at = (int32_t)(u32a)((u32a)g_missionNames.at + (1));
            name.k.name[0xc] = 0;
        } else {
            Error_System(0x3b, (const char *)(0));
            go = 0;
        }
    }
    if (go != 0) {
        object = Res_ParseEntry(name.b, &found);
        if (object != 0) {
            result = 1;
            result &= visit(object);
            Res_FreeData(object);
        } else {
            Error_System(0x34, (const char *)(0));
        }
    }
    return result;
}
