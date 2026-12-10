#include "../ai/unit_anim.h"
#include "../data/animslot.h"
#include "../data/animtask.h"
#include "../data/modelobject.h"
#include "../ai/unit_can.h"
#include "../ai/hudobj_fill.h"
#include "../ai/audio_mission.h"
#include "../sound/music_resume.h"
#include "../ai/radio_expire.h"
#include "../render/model_get.h"
#include "../world/model_get.h"
#include "../debug/mono_clear.h"
#include "../misc/fns_1004.h"
#include "../ai/group_profile.h"
#include "../util/quat_multiply.h"
#include "../fx/vec_length.h"
#include "../fx/fx_free.h"
#include "../misc/fns_100d.h"
#include "../world/str_compare.h"
#include "../misc/math_abs.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "../sound/gdi_set.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../../platform/music.h"
#include "../crt/hg_winheap.h"
#include "../ai/anim_record.h"
#include "../files/crt_f.h"
#include "../ai/unit_pick.h"
#include "../ai/entry_collect.h"
#include "../world/world_interp.h"
#include "../mission/objective_evaluate.h"
#include "../ai/ai_state_2.h"
#include "../ai/cache_clear.h"
#include "../ai/win_aux.h"
#include "../data/shots.h"
#include "../data/mono.h"
#include "../data/netgame.h"
#include "../data/settings.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/units.h"
#include "../core/timer_slot.h"
#include "../crt/crt_str_2.h"
#include "../crt/math_abs.h"
#include "anim_parse_2.h"
#include "anim_record.h"
#include "model_get.h"
#include "model_get_2.h"
#include "../world/node_index.h"
#include "../world/world_add.h"
static const char g_animFmtEmptyB[4] = ",";  /* , (was 0x10131758) */
static const char g_animFmtEmpty[4] = ",";  /* , (was 0x10131754) */

// FUNCTION: HGSIM 0x10019da0
int __cdecl Anim_ParseNumberRecord(int mode, char *text, int n, int div)
{
    NumberTask *rec;
    void **slot;
    int key;

    if (div == 0)
        div = 1;
    if (mode == 0) {
        char *p;

        rec = (NumberTask *)Hg_HeapAlloc(g_heapCurrent, 1, sizeof(NumberTask));
        if (rec == 0)
            return 0;
        slot = Timer_SlotOf(Timer_Current());
        *slot = rec;
        rec->frameCount = (int32_t)(0);
        rec->model = 0;
        rec->faceCount = (int32_t)(0xffffffffu);
        p = Crt_StrChr(text, 0x3b);
        if (p != 0) {
            *p = 0;
            p++;
            for (p = Str_NextToken_100fd560(p, (const char *)((uint8_t *)g_animFmtEmpty)); p != 0;
                 p = Str_NextToken_100fd560(0, (const char *)((uint8_t *)g_animFmtEmptyB))) {
                if (rec->frameCount >= 0x10)
                    break;
                rec->frames[rec->frameCount] = (uint32_t)Crt_StrToUL(p, 0, 0) << 4;
                rec->frameCount = (int32_t)((uint32_t)rec->frameCount + 1);
            }
        }
        key = World_AddOffset(Crt_AToI(text));
        key = Node_IndexOfValue(key);
        if (key == -1)
            return 0;
        rec->slot = (MdlPtr *)SceneObj_ObjectSlot(key);
    } else if (mode == 1) {
        int32_t unused, start, i;

        slot = Timer_SlotOf(Timer_Current());
        rec = (NumberTask *)*slot;
        if (rec == 0 || rec->slot == 0 || *rec->slot == 0)
            return 0;
        rec->model = *rec->slot;
        if (rec->faceCount == -1)
            Model_GetBlockOffsets(rec->model, &unused, &rec->faceCount);
        start = n / div % rec->frameCount;
        for (i = 0; i < rec->faceCount; i++)
            Model_SetFaceWord(rec->model, i, rec->frames[(start + i) % rec->frameCount]);
    }
    return 1;
}

/* Copies a 16-byte key value as four dwords. */
static void W7l_Copy16(void *dst, const void *src)
{
    u32a *d = (u32a *)dst;
    const u32a *s = (const u32a *)src;

    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

// FUNCTION: HGSIM 0x1001bb9d
int __cdecl Anim_KeyLookup(int t, int period, const void *keys, float *out)
{
    const uint8_t *list = (const uint8_t *)keys;
    int32_t count = ANIM_KEYS_COUNT(list);
    int32_t i, t0 = 0, t1 = 0;
    uint32_t q0[4], q1[4];
    float f;

    if (out == 0 || count <= 0)
        return 1;
    t %= period;
    for (i = 0; i < count; i++) {
        int32_t kt = ANIM_ROTKEY(list, i)->time;

        if (t < kt) {
            int32_t j = i - 1 < 0 ? count - 1 : i - 1;

            t0 = ANIM_ROTKEY(list, j)->time;
            W7l_Copy16(q0, ANIM_ROTKEY(list, j)->quat);
            t1 = ANIM_ROTKEY(list, i)->time;
            if (i - 1 < 0)
                t1 = (int32_t)((uint32_t)t1 + (uint32_t)period);
            W7l_Copy16(q1, ANIM_ROTKEY(list, i)->quat);
            break;
        }
        if (t == kt) {
            W7l_Copy16(out, ANIM_ROTKEY(list, i)->quat);
            return 0;
        }
        if (i + 1 == count) {
            t0 = ANIM_ROTKEY(list, i)->time;
            W7l_Copy16(q0, ANIM_ROTKEY(list, i)->quat);
            t1 = (int32_t)((uint32_t)ANIM_ROTKEY(list, 0)->time + (uint32_t)period);
            W7l_Copy16(q1, ANIM_ROTKEY(list, 0)->quat);
            break;
        }
    }
    t0 = (int32_t)((uint32_t)t0 + 1);
    f = (float)((double)(int32_t)((uint32_t)t - (uint32_t)t0) / (double)(int32_t)((uint32_t)t1 - (uint32_t)t0));
    Quat_Slerp((const float *)(q0), (const float *)(q1), f, out);
    return 0;
}

// FUNCTION: HGSIM 0x1001cedf
void __cdecl Anim_BindKeyNodes(uint32_t a)
{
    const AnimEntry *slot = (Anim_RecordOfId(a));
    AnimSlot *obj;
    const AnimTrack *e1 = 0, *e2 = 0, *e3 = 0;
    int32_t i, n;

    if (slot == 0)
        return;
    obj = slot->slot;
    if (obj == 0)
        return;
    for (i = 0; i < obj->header->tracks.s32; i++) {
        const AnimTrack *entry = &obj->tracks[i];
        uint32_t id = U32(entry->bone, 4);

        if (id == g_animBoneKeys[0])
            e1 = entry;
        else if (id == g_animBoneKeys[1])
            e2 = entry;
        else if (id == g_animBoneKeys[3])
            e3 = entry;
        if (e3 != 0 && e2 != 0 && e1 != 0)
            break;
    }
    if (e1 == 0 || e2 == 0 || e3 == 0)
        return;
    n = ANIM_KEYS_COUNT(e1->rotKeys);
    if (n != ANIM_KEYS_COUNT(e2->rotKeys) || n != ANIM_KEYS_COUNT(e3->rotKeys))
        return;
    for (i = 0; i < n; i++) {
        float qa[4], qb[4], q[4];
        float *dst;

        W7l_Copy16(qa, ANIM_ROTKEY(e1->rotKeys, i)->quat);
        W7l_Copy16(qb, ANIM_ROTKEY(e2->rotKeys, i)->quat);
        Quat_Multiply(qa, qb, q);
        q[0] = -q[0];
        q[1] = -q[1];
        q[2] = -q[2];
        dst = ANIM_ROTKEY(e3->rotKeys, i)->quat;
        W7l_Copy16(dst, q);
    }
}
