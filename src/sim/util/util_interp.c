#include "../world/world_interp.h"
#include "../data/pathrecord.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../libm/hg_math.h"
#include "../crt/hg_winheap.h"
#include "access.h"
#include "util.h"
#include "../world/bits_of.h"
#include "../fx/vec_length.h"
#include "sound_window.h"
#include "../gear/obj_tree.h"
#include "../gear/camera_set.h"
#include "../world/node_set_2.h"
#include "../fx/gear_next.h"
#include "../view/camera_ground.h"
#include "../view/camera_mode.h"
#include "../gfx/resource_load.h"
#include "../world/node_set.h"
#include "../misc/fns_100d.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"


#define W10I_FN(name) name
#define W10I_K_ASIN(x) hg_asin(x)
#define W10I_K_ACOS(x) hg_acos(x)
#define W10I_K_SIN(x) hg_sin(x)
#define W10I_K_COS(x) hg_cos(x)

#include "../data/debug.h"
#include "../data/crt.h"

#include "ramp_start.h"
#include "../core/timer_slot.h"
#include "../crt/crt_str_2.h"
#include "../gear/model_set_3.h"
#include "angle_move.h"
#include "math_atan.h"
#include "value_move_2.h"
#include "vec_length.h"
#include "../weapon/weapon_target.h"
#include "../world/node_index.h"
#include "../world/node_move.h"
#include "../world/world_add.h"
#include "../data/weapons.h"
#include "../data/sight.h"
#include "../crt/hg_rest.h"
#include "../view/mat3x4_invert.h"
#include "../view/view.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/consts10.h"
#include "../data/records10.h"
#include "../data/strings10.h"
static const char g_strRotate[8] = "rotate";  /* rotate (was 0x101317a4) */
static const char g_strRepeat[8] = "repeat";  /* repeat (was 0x1013179c) */
static const char g_strOut[4] = "out";  /* out (was 0x10144d4c) */
static const char g_strLoop[8] = "loop";  /* loop (was 0x10131794) */
static const char g_strFmtFmtFmt[20] = "%[^,],%[^,],%[^,]";  /* %[^,],%[^,],%[^,] (was 0x10131780) */
static const char g_strCProjxCodeSimRNDRMATRIXCC[20] = "C:\\hg\\RNDR\\MATRIX.C";  /* C:\\projx\\Code\\sim\\RNDR\\MATRIX.C (was 0x10144d2c) */
static const char g_strCProjxCodeSimRNDRMATRIXCB[20] = "C:\\hg\\RNDR\\MATRIX.C";  /* C:\\projx\\Code\\sim\\RNDR\\MATRIX.C (was 0x10144d08) */
static const char g_strCProjxCodeSimRNDRMATRIXC[20] = "C:\\hg\\RNDR\\MATRIX.C";  /* C:\\projx\\Code\\sim\\RNDR\\MATRIX.C (was 0x10144ce4) */
static const char g_strB[4] = "b";  /* b (was 0x10144d28) */
static const char g_strA[4] = "a";  /* a (was 0x10144d04) */
static const double g_interpbodyKTenth = 0.1;  /* (was 0x1012b518) */
static const float g_interpbodyKMinus180 = -180.0f;  /* (was 0x101111d4) */
static const double g_interpbodyKMinus0Point1 = -0.1;  /* (was 0x1012b520) */
static const float g_interpbodyK65536 = 65536.0f;  /* (was 0x101111d8) */
static const double g_interpbodyK57Point2958D = 57.29577951308232;  /* (was 0x1012bd40) */
static const double g_interpbodyK57Point2958C = 57.29577951308232;  /* (was 0x1012b530) */
static const double g_interpbodyK57Point2958B = 57.29577951308232;  /* (was 0x101111e0) */
static const float g_interpbodyK360 = 360.0f;  /* (was 0x101111d0) */
static const double g_interpbodyK1Point5708 = 1.570796326794895;  /* (was 0x1012b548) */
static const double g_interpbodyK1Em5 = 1e-05;  /* (was 0x1012b540) */
static const float g_interpbodyK180 = 180.0f;  /* (was 0x101111cc) */
static const double g_interpbodyK0Point0174533 = 0.017453292519943295;  /* (was 0x1012b508) */
static const double g_interpbodyK0Point00372529 = 0.003725290298462;  /* (was 0x1012b528) */

/*
 * Body of the interpreted functions , compiled here with W10I_K_* = OpenLibm (hg_asin,
 * hg_acos, hg_sin, hg_cos; src/sim/libm).
 */
typedef union {
    float f;
    uint32_t u;
} W10iBits;

/* The original's C runtime (inside HGSIM) reports a domain error by storing EDOM (33) in its errno (g_crtErrno)
 * and answers the x87 "indefinite" NaN (or the NaN it was given). OpenLibm would not touch that errno
 * and its NaN may carry another sign, so these wrappers keep the original's behaviour outside the domain and use the
 * kernel W10I_K_* inside it. */
#define W10I_EDOM 33u

static double W10i_Domain(double x)
{
    union {
        double d;
        uint64_t u;
    } v;

    g_crtErrno = W10I_EDOM;
    if (x != x)
        return x;
    v.u = 0xfff8000000000000ull;
    return v.d;
}

static double W10i_Asin(double x)
{
    if (!(x >= -1.0 && x <= 1.0))
        return W10i_Domain(x);
    return W10I_K_ASIN(x);
}

static double W10i_Acos(double x)
{
    if (!(x >= -1.0 && x <= 1.0))
        return W10i_Domain(x);
    return W10I_K_ACOS(x);
}

/* sin / cos: an infinite or NaN argument is the CRT's domain error */
static double W10i_Sin(double x)
{
    if (x - x != 0.0)
        return W10i_Domain(x);
    return W10I_K_SIN(x);
}

static double W10i_Cos(double x)
{
    if (x - x != 0.0)
        return W10i_Domain(x);
    return W10I_K_COS(x);
}

typedef void(__cdecl *W10iAssertFn)(const char *expr, const char *file, unsigned line);
#define W10I_ASSERT(cond, expr, file, line)                                                                  \
    do {                                                                                                     \
        if (!(cond))                                                                                         \
            Crt_Assert((expr), (file), (line));                                                              \
    } while (0)

// FUNCTION: HGSIM 0x10060681
void __cdecl W10I_FN(Mat3_ToAngles)(const float *m, float *pitch, float *heading, float *roll)
{
    float p, h, r;

    if ((double)m[5] > g_interpbodyKTenth || !((double)m[5] >= g_interpbodyKMinus0Point1)) {
        double len = Math_Hypot(m[2], m[8]);

        if (!(len > g_interpbodyK0Point00372529)) {
            /* straight up or down: no heading from the matrix */
            h = (Bits_OfFloat(m[5]) & 0x80000000u) != 0 ? 90.0f : -90.0f;
            p = 0.0f;
            r = Math_AtanTable(m[1], m[0]);
            *heading = h;
            *pitch = p;
            *roll = r;
            return;
        }
        /* interpreted: the original multiplies the CRT acos's x87 result */
        p = (float)(W10i_Acos((double)(float)len) * g_interpbodyK57Point2958C);
        if ((Bits_OfFloat(m[5]) & 0x80000000u) != 0)
            p = -p;
    } else {
        /* interpreted: the original multiplies the CRT asin's x87 result */
        p = -(float)(W10i_Asin((double)m[5]) * g_interpbodyK57Point2958C);
    }
    h = Math_AtanTable(m[2], m[8]);
    r = Math_AtanTable(m[3], m[4]);
    *heading = h;
    *pitch = p;
    *roll = r;
}

// FUNCTION: HGSIM 0x100d71b9
void __cdecl W10I_FN(Shot_AimNode)(UnitPtr obj, NodePtr node, float dx, float dy, float dz, int spread,
                                    const uint8_t *weapon, WSlotPtr q)
{
    W10iBits h, p, x, y, z;

    h.f = Math_AtanTable(dx, dz);
    /* interpreted: the original multiplies the CRT asin's x87 result */
    p.f = -(float)(W10i_Asin((double)dy) * g_interpbodyK57Point2958D);
    Node_SetRotation(node, p.u, h.u, 0, 1);
    Weapon_TargetPoint(obj, &x.u, &y.u, &z.u, q);
    if (spread != 0) {
        float s = (float)(Rand_Mod(200) - 100);
        float ax = -dz, ay = 0.0f, az = dx;
        float ux, uy, uz;

        Vec_NormaliseTable(&ax, &ay, &az);
        x.f = (float)((double)s * ax + (double)x.f);
        z.f = (float)((double)s * az + (double)z.f);
        ux = (float)((double)dy * az);
        uy = (float)((double)dz * ax + (double)az * dx);
        uz = -(float)((double)ax * dy);
        x.f = (float)((double)s * ux + (double)x.f);
        y.f = (float)((double)s * uy + (double)y.f);
        z.f = (float)((double)s * uz + (double)z.f);
    }
    Node_SetLocalPosition(node, x.u, y.u, z.u);
    if ((WDEF(weapon)->flags.u & 0x40) == 0) {
        float k = (float)((double)node->object->bounds[0].radius.f32 * (double)g_aimKTwoC);

        dx = (float)((double)dx * k);
        dy = (float)((double)dy * k);
        dz = (float)((double)dz * k);
        Node_MoveLocal(node, dx, dy, dz);
    }
}

// FUNCTION: HGSIM 0x100608ef
void __cdecl W10I_FN(Quat_Slerp)(const float *a, const float *b, float t, float *out)
{
    double d, s0, s1;
    int i;

    W10I_ASSERT(a != 0, g_strA, g_strCProjxCodeSimRNDRMATRIXC, 0x1f7);
    W10I_ASSERT(b != 0, g_strB, g_strCProjxCodeSimRNDRMATRIXCB, 0x1f8);
    W10I_ASSERT(out != 0, g_strOut, g_strCProjxCodeSimRNDRMATRIXCC, 0x1f9);
    d = (double)a[3] * b[3] + (double)a[0] * b[0] + (double)a[1] * b[1] + (double)a[2] * b[2];
    if (g_interpbodyKOne + d > g_interpbodyK1Em5) {
        if (g_interpbodyKOne - d > g_interpbodyK1Em5) {
            /* interpreted: the original divides the CRT sin's x87 results (through the CRT acos) */
            double om = W10i_Acos(d);
            double so = W10i_Sin(om);

            s0 = W10i_Sin((g_interpbodyKOne - (double)t) * om) / so;
            s1 = W10i_Sin((double)t * om) / so;
        } else {
            s0 = g_interpbodyKOne - (double)t;
            s1 = (double)t;
        }
        for (i = 0; i < 4; i++)
            out[i] = (float)(s0 * a[i] + s1 * b[i]);
        return;
    }
    /* opposite orientations: blend towards a perpendicular one */
    out[0] = -a[1];
    out[1] = a[0];
    out[2] = -a[3];
    out[3] = a[2];
    s0 = W10i_Sin((g_interpbodyKOne - (double)t) * g_interpbodyK1Point5708);
    s1 = W10i_Sin((double)t * g_interpbodyK1Point5708);
    for (i = 0; i < 3; i++)
        out[i] = (float)(s0 * a[i] + s1 * out[i]);
}

typedef void(__cdecl *W10iMatFn)(float *m);
typedef void(__cdecl *W10iMatFixFn)(float *m, int order);
typedef void(__cdecl *W10iMatCopyFn)(float *from, float *to);
typedef double(__cdecl *W10iFabsFn)(double x);
#define W10I_SMALL(v) (!(hg_fabs((double)(v)) >= (double)g_quatKTiny))

// FUNCTION: HGSIM 0x10060220
void __cdecl W10I_FN(Mat3_FromAngles)(float *m, float ax, float ay, float az, uint32_t tx, uint32_t ty, uint32_t tz,
                                    uint32_t flags)
{
    double rx = (double)ax * g_interpbodyK0Point0174533;
    double ry = (double)ay * g_interpbodyK0Point0174533;
    double rz = (double)az * g_interpbodyK0Point0174533;
    double cx, cy, cz, sx, sy, sz;

    /* interpreted throughout: the original stores or multiplies the CRT sin / cos's x87 results */
    if (W10I_SMALL(ax)) {
        if (W10I_SMALL(ay)) {
            Mat3x4_SetIdentity((uint32_t *)(m));
            if (!W10I_SMALL(az)) {
                m[4] = (float)W10i_Cos(rz);
                m[0] = m[4];
                m[3] = (float)W10i_Sin(rz);
                m[1] = -m[3];
            }
            goto tail;
        }
        if (W10I_SMALL(az)) {
            Mat3x4_SetIdentity((uint32_t *)(m));
            m[8] = (float)W10i_Cos(ry);
            m[0] = m[8];
            m[2] = (float)W10i_Sin(ry);
            m[6] = -m[2];
            goto tail;
        }
    } else if (W10I_SMALL(ay) && W10I_SMALL(az)) {
        Mat3x4_SetIdentity((uint32_t *)(m));
        m[8] = (float)W10i_Cos(rx);
        m[4] = m[8];
        m[7] = (float)W10i_Sin(rx);
        m[5] = -m[7];
        goto tail;
    }

    cx = W10i_Cos(rx);
    cy = W10i_Cos(ry);
    cz = W10i_Cos(rz);
    sx = W10i_Sin(rx);
    sy = W10i_Sin(ry);
    sz = W10i_Sin(rz);
    if ((flags & 4) != 0) {
        sx = -sx;
        sy = -sy;
        sz = -sz;
    }
    switch (flags & 3) {
    case 1:
        m[0] = (float)(cz * cy);
        m[3] = (float)(cx * sz + cz * sx * sy);
        m[6] = (float)(sz * sx - cz * cx * sy);
        m[2] = (float)sy;
        m[5] = (float)(-cy * sx);
        m[8] = (float)(cx * cy);
        Mat3_CrossColumn(m, 1);
        break;
    case 0:
        m[0] = (float)(cz * cy + sz * sx * sy);
        m[3] = (float)(cx * sz);
        m[6] = (float)(cy * sz * sx - cz * sy);
        m[2] = (float)(cx * sy);
        m[5] = (float)(-sx);
        m[8] = (float)(cx * cy);
        Mat3_CrossColumn(m, 1);
        break;
    case 2:
        m[0] = (float)(cz * cy);
        m[3] = (float)(sx * sy + cx * cy * sz);
        m[6] = (float)(cy * sz * sx - cx * sy);
        m[1] = (float)(-sz);
        m[4] = (float)(cz * cx);
        m[7] = (float)(cz * sx);
        Mat3_CrossColumn(m, 2);
        break;
    }
    if ((flags & 4) != 0)
        Mat3_Transpose((const uint32_t *)(m), (uint32_t *)(m));
tail:
    m[9] = Float_OfBits(tx);
    m[10] = Float_OfBits(ty);
    m[11] = Float_OfBits(tz);
}

/* ---- 0x1001a706: a unit following a path ------------------------------------------------------------ */
/* The path's start: the position and angle interpolators restarted (rate 0.3, angles wrapped at 360), the length
 * +0x10 summed over the points (+0x40 points of 0x1c bytes from +0x44, their time at +0x18), and the unit +0 found
 * by the key of the text (0 when there is none). */
static int W10i_PathStart(PathTask *rec, const char *text)
{
    union {
        uint64_t u;
        double d;
    } rate;
    const PathRecord *path = rec->path;
    const PathPoint *p = &path->points[0];
    int32_t sum = 0, i, key, at;

    rate.u = 0x3fd3333333333333ull;
    Ramp_Start(&rec->x, *(const u32a *)&p->pos[0], *(const u32a *)&p->pos[0], rate.d);
    Ramp_Start(&rec->y, *(const u32a *)&p->pos[1], *(const u32a *)&p->pos[1], rate.d);
    Ramp_Start(&rec->z, *(const u32a *)&p->pos[2], *(const u32a *)&p->pos[2], rate.d);
    Value_MoveLinearLimited(&rec->pitch, 0, 0, rate.d, 0x43b40000u);
    Value_MoveLinearLimited(&rec->heading, 0, 0, rate.d, 0x43b40000u);
    Value_MoveLinearLimited(&rec->roll, 0, 0, rate.d, 0x43b40000u);
    for (i = 0; i < path->count; i++)
        sum += path->points[i].ticks.s32;
    rec->length.s32 = sum;
    key = World_AddOffset(Crt_AToI(text));
    key = World_AddOffset(Crt_AToI(text));
    at = Node_IndexOfValue(key);
    if (at == -1)
        return 0;
    rec->slot = (MdlPtr *)SceneObj_ObjectSlot(at);
    return 1;
}

/* Wraps the turn d = angle - previous into -180..180 (by 360) and keeps the previous angle as angle - d. */
static void W10i_PathTurn(WrapRamp *turn, float angle)
{
    float d = (float)((double)angle - (double)CAMERA_F(turn->ramp.value));

    while (d > g_interpbodyK180)
        d = (float)((double)d - (double)g_interpbodyK360);
    while (!(d >= g_interpbodyKMinus180))
        d = (float)((double)d + (double)g_interpbodyK360);
    CAMERA_F(turn->ramp.target) = angle;
    CAMERA_F(turn->ramp.value) = (float)((double)angle - (double)d);
}

// FUNCTION: HGSIM 0x1001a706
int __cdecl W10I_FN(Task_FollowPath)(int mode, char *text, int32_t time)
{
    PathTask *rec;
    const PathRecord *path;
    const PathPoint *cur, *nxt;
    int32_t n, t, acc, prev, i;
    float f, h, a, b, c;
    W10iBits x, y, z;

    if (mode == -1) {
        rec = (PathTask *)*Timer_SlotOf(Timer_Current());
        if (rec == 0)
            return 0;
        rec->start.s32 = time;
        if (rec->path != 0 && !W10i_PathStart(rec, text))
            return 0;
        return 1;
    }
    if (mode == 0) {
        /* the fields are three non-empty words of at most 8 characters in every shipped world file, so sscanf always
           fills the three buffers */
        char how[64], turn[64], name[64];
        char *s;

        rec = (PathTask *)Hg_HeapAlloc(g_heapCurrent, 1, sizeof(PathTask));
        if (rec == 0)
            return 0;
        *Timer_SlotOf(Timer_Current()) = rec;
        rec->node = 0;
        rec->path = 0;
        rec->start.s32 = time;
        s = Crt_StrChr(text, ';');
        if (s != 0) {
            *s++ = 0;
            Crt_SScanF(s, (g_strFmtFmtFmt), how, turn, name);
            if (Str_CompareNoCase(how, (g_strLoop)) == 0)
                rec->mode.u32 = 0;
            else if (Str_CompareNoCase(how, (g_strRepeat)) == 0)
                rec->mode.u32 = 1;
            else
                rec->mode.u32 = 2;
            rec->rotate = Str_CompareNoCase(turn, (g_strRotate)) == 0;
            for (i = 0; i < g_packetSlot; i++) {
                if (Str_CompareNoCase(name, PATH_AT(i)->name) == 0) {
                    rec->path = PATH_AT(i);
                    break;
                }
            }
        }
        if (rec->path != 0 && !W10i_PathStart(rec, text))
            return 0;
        return 1;
    }
    if (mode != 1)
        return 1;
    rec = (PathTask *)*Timer_SlotOf(Timer_Current());
    if (rec == 0 || rec->slot == 0 || rec->path == 0 || *rec->slot == 0)
        return 0;
    rec->node = Model_Owner(*rec->slot);
    if (rec->node == 0)
        return 0;
    path = rec->path;
    n = path->count;
    if (n <= 1)
        return 0;
    t = (int32_t)((uint32_t)time - rec->start.u32);
    acc = 0;
    prev = 0;
    for (i = 0; i < n; i++) {
        prev = acc;
        acc = (int32_t)((uint32_t)acc + path->points[i].ticks.u32);
        if (!(t > acc))
            break;
    }
    if (i >= n - 1) {
        if (rec->mode.s32 == 2)
            return 0;
        if (rec->mode.s32 == 1) {
            union {
                uint64_t u;
                double d;
            } rate;

            rate.u = 0x3fd3333333333333ull;
            i = 0;
            t = 0;
            rec->start.s32 = time;
            prev = 0;
            Ramp_Start(&rec->x, *(const u32a *)&path->points[0].pos[0], *(const u32a *)&path->points[0].pos[0], rate.d);
            Ramp_Start(&rec->y, *(const u32a *)&path->points[0].pos[1], *(const u32a *)&path->points[0].pos[1], rate.d);
            Ramp_Start(&rec->z, *(const u32a *)&path->points[0].pos[2], *(const u32a *)&path->points[0].pos[2], rate.d);
            Value_MoveLinearLimited(&rec->pitch, 0, 0, rate.d, 0x43b40000u);
            Value_MoveLinearLimited(&rec->heading, 0, 0, rate.d, 0x43b40000u);
            Value_MoveLinearLimited(&rec->roll, 0, 0, rate.d, 0x43b40000u);
        } else if (i == n) {
            i = 0;
            t = (int32_t)((uint32_t)t - rec->length.u32);
            rec->start.s32 = (int32_t)((uint32_t)time - (uint32_t)t);
            prev = 0;
        }
    }
    cur = &path->points[i];
    nxt = i == n - 1 ? &path->points[0] : &path->points[i + 1];
    f = (float)((double)(int32_t)((uint32_t)t - (uint32_t)prev) / (double)cur->ticks.s32);
    CAMERA_F(rec->x.target) = (float)(((double)nxt->pos[0] - (double)cur->pos[0]) * (double)f + (double)cur->pos[0]);
    CAMERA_F(rec->y.target) = (float)(((double)nxt->pos[1] - (double)cur->pos[1]) * (double)f + (double)cur->pos[1]);
    CAMERA_F(rec->z.target) = (float)(((double)nxt->pos[2] - (double)cur->pos[2]) * (double)f + (double)cur->pos[2]);
    z.f = Value_MoveTimed(&rec->z);
    y.f = Value_MoveTimed(&rec->y);
    x.f = Value_MoveTimed(&rec->x);
    Node_SetLocalPosition(rec->node, x.u, y.u, z.u);
    h = cur->heading;
    if (rec->rotate != 0)
        h = (float)((double)Math_AtanTable((float)((double)nxt->pos[0] - (double)cur->pos[0]),
                                         (float)((double)nxt->pos[2] - (double)cur->pos[2])) +
                    (double)h);
    W10i_PathTurn(&rec->heading, h);
    h = cur->pitch;
    if (rec->rotate != 0)
        h = (float)((double)h - W10i_Asin(((double)nxt->pos[1] - (double)cur->pos[1]) / (double)g_interpbodyK65536) *
                                    g_interpbodyK57Point2958B);
    W10i_PathTurn(&rec->pitch, h);
    W10i_PathTurn(&rec->roll, cur->roll);
    a = Angle_MoveTimed(&rec->roll);
    b = Angle_MoveTimed(&rec->heading);
    c = Angle_MoveTimed(&rec->pitch);
    x.f = c;
    y.f = b;
    z.f = a;
    Node_SetRotation(rec->node, x.u, y.u, z.u, 0);
    Node_Update(rec->node);
    return 1;
}
