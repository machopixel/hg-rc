#include "anim_parse.h"
#include "../world/bits_of.h"
#include "../data/animtask.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../debug/model_add.h"
#include "../sound/mono_show.h"
#include "obj_tree.h"
#include "camera_set.h"
#include "../world/node_find.h"
#include "../world/node_set.h"
#include "../ai/array_clear.h"
#include "../misc/fns_100d.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "../libm/hg_math.h"
#include "../crt/hg_winheap.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../core/timer_slot.h"
#include "../crt/crt_str_2.h"
#include "model_pop.h"
#include "model_set_3.h"
#include "../sound/sound_stop.h"
#include "../util/math_atan.h"
#include "../world/node_index.h"
#include "../world/node_move.h"
#include "../world/world_add.h"
static const char g_animFmtFmtFFmtFFmtFFmtF[12] = "%f,%f,%f,%f";  /* %f,%f,%f,%f (was 0x1013175c) */
static const char g_animFmtFmtFFmtFFmtDFmtD[12] = "%f,%f,%d,%d";  /* %f,%f,%d,%d (was 0x10131768) */
static const char g_animFmtFmtDFmtFmtD[12] = "%d,%[^,],%d";  /* %d,%[^,],%d (was 0x10131774) */
static const double g_unitKTwoB = 2.0;  /* (was 0x101111c0) */
static const float g_unitKTinyC = 1.00000001e-07f;  /* (was 0x101111ac) */
static const float g_unitK90 = 90.0f;  /* (was 0x101111c8) */
static const double g_unitK3Point14159 = 3.141592653589793;  /* (was 0x101111b8) */
static const double g_unitK360 = 360.0;  /* (was 0x101111b0) */

// FUNCTION: HGSIM 0x1001a4fa
int __cdecl Anim_ParseNameRecord(int mode, char *text)
{
    SoundTask *rec;
    int key;

    if (mode == 0) {
        char name[100]; /* sscanf's name field; it only goes to Anim_NameIndex, which ignores it */
        char *p;

        rec = Hg_HeapAlloc(g_heapCurrent, 1, sizeof(SoundTask));
        if (rec == 0)
            return 0;
        *Timer_SlotOf(Timer_Current()) = rec;
        rec->channel = (int32_t)(0xffffffffu);
        rec->sample = 0;
        rec->restart = 1;
        p = Crt_StrChr(text, 0x3b);
        if (p != 0) {
            *p = 0;
            p++;
            Crt_SScanF(p, (const char *)((uint8_t *)g_animFmtFmtDFmtFmtD), &rec->range, name, &rec->at014);
            rec->range = (int32_t)((uint32_t)rec->range * 100);
        }
        rec->sound = (int16_t)((uint16_t)Anim_NameIndex());
        key = Node_IndexOfValue(World_AddOffset(Crt_AToI(text)));
        if (key == -1)
            return 0;
        rec->slot = (MdlPtr *)SceneObj_ObjectSlot(key);
    } else if (mode == 1) {
        rec = (SoundTask *)*Timer_SlotOf(Timer_Current());
        if (rec == 0)
            return 0;
        if (rec->slot == 0 || rec->at014 == 0 || *rec->slot == 0) {
            Sound_StopPositional(rec);
            return 0;
        }
        rec->node = Model_Owner(*rec->slot);
        Sound_UpdatePositional(rec);
    } else if (mode == 2) {
        rec = (SoundTask *)*Timer_SlotOf(Timer_Current());
        if (rec == 0)
            return 1;
        Sound_StopPositional(rec);
    }
    return 1;
}

typedef union {
    float f;
    uint32_t u;
} W12Bits1;

static float W12_F(uint32_t u)
{
    W12Bits1 b;

    b.u = u;
    return b.f;
}

static uint32_t W12_U(float f)
{
    W12Bits1 b;

    b.f = f;
    return b.u;
}

// FUNCTION: HGSIM 0x10019fe1
int __cdecl Anim_ParseMotionRecord(int mode, char *text, int32_t time)
{
    MotionTask *rec;
    int key;

    if (mode == 0) {
        /* start values: the fields sscanf leaves unfilled count as 0.0; kept as bits, moved like the
         * original moves them */
        uint32_t a = 0, b = 0, c = 0, d = 0;
        char *p;

        rec = (MotionTask *)Hg_HeapAlloc(g_heapCurrent, 1, sizeof(MotionTask));
        if (rec == 0)
            return 0;
        *Timer_SlotOf(Timer_Current()) = rec;
        rec->rate[2].u32 = 0;
        rec->rate[1].u32 = 0;
        rec->rate[0].u32 = 0;
        rec->node = 0;
        p = Crt_StrChr(text, 0x3b);
        if (p != 0) {
            double m;

            *p = 0;
            p++;
            Crt_SScanF(p, (const char *)((uint8_t *)g_animFmtFmtFFmtFFmtFFmtF), &a, &b, &c, &d);
            rec->rate[0].u32 = a;
            rec->rate[1].u32 = b;
            rec->rate[2].u32 = c;
            rec->period.u32 = W12_U((float)((double)W12_F(d) * (double)W12_F(((u32a)Bits_OfFloat(g_unitK181)))));
            m = (double)W12_F(rec->period.u32);
            if (m < 0.0)
                m = -m;
            if (!(m >= (double)W12_F(((u32a)Bits_OfFloat(g_unitKTinyC)))))   /* below, or NaN */
                rec->period.u32 = 0x43350000u;
            rec->time = (uint32_t)time;
        }
        key = Node_IndexOfValue(World_AddOffset(Crt_AToI(text)));
        if (key == -1)
            return 0;
        rec->slot = (MdlPtr *)SceneObj_ObjectSlot(key);
    } else if (mode == 1) {
        float t;
        uint32_t x, y, z;

        rec = (MotionTask *)*Timer_SlotOf(Timer_Current());
        if (rec == 0 || rec->slot == 0 || *rec->slot == 0)
            return 0;
        rec->node = Model_Owner(*rec->slot);
        t = (float)((double)(int32_t)((uint32_t)time - rec->time) / (double)W12_F(rec->period.u32));
        x = W12_U((float)((double)W12_F(rec->rate[0].u32) * (double)t));
        y = W12_U((float)((double)W12_F(rec->rate[1].u32) * (double)t));
        z = W12_U((float)((double)W12_F(rec->rate[2].u32) * (double)t));
        rec->time = (uint32_t)time;
        Node_Rotate(rec->node, x, y, z, 0);
        Node_Update(rec->node);
    }
    return 1;
}

/* The C library fmod of the DLL on doubles (0x100fcb30). */
#define W12_FMOD hg_fmod

// FUNCTION: HGSIM 0x1001a23e
int __cdecl Anim_ParseTurnRecord(int mode, char *text, int32_t time)
{
    TurnTask *rec;
    int key;

    if (mode == 0) {
        /* start values: the fields sscanf leaves unfilled count as 0; the last one is not used */
        uint32_t a = 0, b = 0, n = 0, unused = 0;
        char *p;

        rec = (TurnTask *)Hg_HeapAlloc(g_heapCurrent, 1, sizeof(TurnTask));
        if (rec == 0)
            return 0;
        *Timer_SlotOf(Timer_Current()) = rec;
        rec->count = 0;
        rec->node = 0;
        p = Crt_StrChr(text, 0x3b);
        if (p != 0) {
            *p = 0;
            p++;
            Crt_SScanF(p, (const char *)((uint8_t *)g_animFmtFmtFFmtFFmtDFmtD), &a, &b, &n, &unused);
            rec->turnRate.u32 = W12_U((float)(g_unitK360 / (double)W12_F(b)));
            rec->speed.u32 = W12_U((float)((double)W12_F(a) * g_unitK3Point14159 *
                                           g_unitKTwoB / (double)W12_F(b)));
            rec->count = n;
            rec->heading.u32 = 0;
        }
        rec->time = (uint32_t)time;
        key = Node_IndexOfValue(World_AddOffset(Crt_AToI(text)));
        if (key == -1)
            return 0;
        rec->slot = (MdlPtr *)SceneObj_ObjectSlot(key);
    } else if (mode == 1) {
        float c, s, t, a, b;
        NodePtr node;

        rec = (TurnTask *)*Timer_SlotOf(Timer_Current());
        if (rec == 0 || rec->slot == 0 || rec->count == 0 || *rec->slot == 0)
            return 0;
        rec->node = Model_Owner(*rec->slot);
        c = Math_SinTable((float)((double)W12_F(rec->heading.u32) + (double)W12_F(((u32a)Bits_OfFloat(g_unitK90)))));
        s = Math_SinTable(W12_F(rec->heading.u32));
        t = (float)((double)(int32_t)((uint32_t)time - rec->time) / (double)W12_F(((u32a)Bits_OfFloat(g_unitK181))));
        rec->time = (uint32_t)time;
        a = (float)((double)W12_F(rec->speed.u32) * (double)t);
        node = rec->node;
        Node_MoveLocal(node, (float)((double)c * (double)a), 0.0f, (float)((double)-s * (double)a));
        Node_Update(rec->node);
        b = (float)((double)W12_F(rec->turnRate.u32) * (double)t);
        Node_Rotate(rec->node, 0, W12_U(b), 0, 0);
        Node_Update(rec->node);
        rec->heading.u32 = W12_U((float)((double)W12_F(rec->heading.u32) + (double)b));
        rec->heading.u32 = W12_U((float)W12_FMOD((double)W12_F(rec->heading.u32), 360.0));
    }
    return 1;
}