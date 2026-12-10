/*
 * The shell's 3D library copy (lib3d.h): its matrices, quaternions and tables, ported from 1.2 hgshell.dll. Each is
 * byte-identical to 1.2 HGSIM's; the x87 arithmetic is kept as double
 * products rounded to float where 1.2 stored a float (the build is SSE2).
 */
#include <cmath>
#include <cstring>

#include "lib3d_internal.h"

namespace Lib3d {

#include "lib3d_trig_tables.inc"

static const float kTiny = 1e-07f;

/* FUNCTION: HGSHELL 0x1003c8d0: the point moved by the 3x4 matrix m */
void Mat3x4_TransformPoint(const float *m, float *x, float *y, float *z)
{
    float px = *x, py = *y, pz = *z;

    *x = (float)((double)m[0] * px + (double)m[1] * py + (double)m[2] * pz + (double)m[9]);
    *y = (float)((double)m[3] * px + (double)m[4] * py + (double)m[5] * pz + (double)m[10]);
    *z = (float)((double)m[6] * px + (double)m[7] * py + (double)m[8] * pz + (double)m[11]);
}

/* FUNCTION: HGSHELL 0x1003c9fc: the column axis of the 3x3 matrix made the cross product of the other two */
static void Mat3_CrossColumn(float *m, int axis)
{
    float a, b, c, d, e, f;

    switch (axis) {
    case 0:
        a = m[1]; b = m[4]; c = m[7]; d = m[2]; e = m[5]; f = m[8];
        break;
    case 1:
        a = m[2]; b = m[5]; c = m[8]; d = m[0]; e = m[3]; f = m[6];
        break;
    case 2:
        a = m[0]; b = m[3]; c = m[6]; d = m[1]; e = m[4]; f = m[7];
        break;
    default:
        return;
    }
    m[axis] = (float)((double)b * f - (double)e * c);
    m[axis + 3] = (float)((double)c * d - (double)f * a);
    m[axis + 6] = (float)((double)a * e - (double)d * b);
}

/* FUNCTION: HGSHELL 0x1003cb68: out = a x b (3x3) */
static void Mat3_Multiply(const float *a, const float *b, float *out)
{
    double x[9], y[9];

    for (int i = 0; i < 9; i++) {
        x[i] = a[i];
        y[i] = b[i];
    }
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            out[i * 3 + j] = (float)(x[i * 3] * y[j] + x[i * 3 + 1] * y[3 + j] + x[i * 3 + 2] * y[6 + j]);
}

/* FUNCTION: HGSHELL 0x1003cd28: out = a x b (3x4: b's place moved by a) */
void Mat3x4_Multiply(const float *a, const float *b, float *out)
{
    float t[12];
    float p0 = b[9], p1 = b[10], p2 = b[11];

    Mat3_Multiply(a, b, t);
    Mat3x4_TransformPoint(a, &p0, &p1, &p2);
    t[9] = p0;
    t[10] = p1;
    t[11] = p2;
    memmove(out, t, 0x30);      /* 0x10039482 */
}

/* FUNCTION: HGSHELL 0x1003cd9d: the 3x3 matrix transposed (src and dst may be the same) */
void Mat3_Transpose(const uint32_t *src, uint32_t *dst)
{
    uint32_t t;

    dst[0] = src[0];
    dst[4] = src[4];
    dst[8] = src[8];
    t = src[1];
    dst[1] = src[3];
    dst[3] = t;
    t = src[6];
    dst[6] = src[2];
    dst[2] = t;
    t = src[7];
    dst[7] = src[5];
    dst[5] = t;
}

/* FUNCTION: HGSHELL 0x1003cead */
void Mat3x4_SetIdentity(float *m)
{
    static const float kIdentity[12] = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};

    memcpy(m, kIdentity, sizeof(kIdentity));
}

static int Small(float v)
{
    return !((float)std::fabs((double)v) >= kTiny);
}

/*
 * FUNCTION: HGSHELL 0x1003cf40: the 3x4 matrix of the angles ax, ay, az (degrees) and the place tx, ty, tz (float
 * bits); flags: the rotation order (0..2) and 4 for the inverse
 */
static void Mat3_FromAngles(float *m, float ax, float ay, float az, uint32_t tx, uint32_t ty, uint32_t tz,
                            uint32_t flags)
{
    const double kRadians = 0.017453292519943295;   /* 0x101a7e88 */
    double rx = (double)ax * kRadians;
    double ry = (double)ay * kRadians;
    double rz = (double)az * kRadians;
    double cx, cy, cz, sx, sy, sz;

    if (Small(ax)) {
        if (Small(ay)) {
            Mat3x4_SetIdentity(m);
            if (!Small(az)) {
                m[4] = (float)std::cos(rz);
                m[0] = m[4];
                m[3] = (float)std::sin(rz);
                m[1] = -m[3];
            }
            goto tail;
        }
        if (Small(az)) {
            Mat3x4_SetIdentity(m);
            m[8] = (float)std::cos(ry);
            m[0] = m[8];
            m[2] = (float)std::sin(ry);
            m[6] = -m[2];
            goto tail;
        }
    } else if (Small(ay) && Small(az)) {
        Mat3x4_SetIdentity(m);
        m[8] = (float)std::cos(rx);
        m[4] = m[8];
        m[7] = (float)std::sin(rx);
        m[5] = -m[7];
        goto tail;
    }
    cx = std::cos(rx);
    cy = std::cos(ry);
    cz = std::cos(rz);
    sx = std::sin(rx);
    sy = std::sin(ry);
    sz = std::sin(rz);
    if ((flags & 4) != 0) {
        sx = -sx;
        sy = -sy;
        sz = -sz;
    }
    switch (flags & 3) {
    case 1:
        m[0] = (float)(cz * cy);
        m[3] = (float)(cz * sx * sy + cx * sz);
        m[6] = (float)(sz * sx - cz * cx * sy);
        m[2] = (float)sy;
        m[5] = (float)(-cy * sx);
        m[8] = (float)(cx * cy);
        Mat3_CrossColumn(m, 1);
        break;
    case 0:
        m[0] = (float)(sz * sx * sy + cz * cy);
        m[3] = (float)(cx * sz);
        m[6] = (float)(cy * sz * sx - cz * sy);
        m[2] = (float)(cx * sy);
        m[5] = -(float)sx;
        m[8] = (float)(cx * cy);
        Mat3_CrossColumn(m, 1);
        break;
    case 2:
        m[0] = (float)(cz * cy);
        m[3] = (float)(cx * cy * sz + sx * sy);
        m[6] = (float)(cy * sz * sx - cx * sy);
        m[1] = -(float)sz;
        m[4] = (float)(cz * cx);
        m[7] = (float)(cz * sx);
        Mat3_CrossColumn(m, 2);
        break;
    default:
        break;
    }
    if ((flags & 4) != 0)
        Mat3_Transpose(reinterpret_cast<const uint32_t *>(m), reinterpret_cast<uint32_t *>(m));
tail:
    m[9] = FloatOf(tx);
    m[10] = FloatOf(ty);
    m[11] = FloatOf(tz);
}

/* FUNCTION: HGSHELL 0x1003d376: Mat3_FromAngles in order 0 */
void Mat_FromAngles(float *m, float ax, float ay, float az, uint32_t tx, uint32_t ty, uint32_t tz)
{
    Mat3_FromAngles(m, ax, ay, az, tx, ty, tz, 0);
}

/* FUNCTION: HGSHELL 0x1003d83f: the rotation of the quaternion q into the 3x4 matrix m (its place 0) */
void Quat_ToMatrix(const float *q, float *m)
{
    double n = (double)q[0] * q[0] + (double)q[1] * q[1] + (double)q[2] * q[2] + (double)q[3] * q[3];
    float nf = (float)n;
    float s, x, y, z, wx, wy, wz, xx, xy, xz, yy, yz, zz;

    if (!(std::fabs(n) >= (double)kTiny))
        s = 0.0f;
    else
        s = (float)(2.0 / (double)nf);
    x = (float)((double)q[0] * s);
    y = (float)((double)q[1] * s);
    z = (float)((double)q[2] * s);
    wx = (float)((double)q[3] * x);
    wy = (float)((double)q[3] * y);
    wz = (float)((double)q[3] * z);
    xx = (float)((double)q[0] * x);
    xy = (float)((double)q[0] * y);
    xz = (float)((double)q[0] * z);
    yy = (float)((double)q[1] * y);
    yz = (float)((double)q[1] * z);
    zz = (float)((double)q[2] * z);
    m[0] = (float)(1.0 - ((double)yy + zz));
    m[3] = (float)((double)xy + wz);
    m[6] = (float)((double)xz - wy);
    m[1] = (float)((double)xy - wz);
    m[4] = (float)(1.0 - ((double)xx + zz));
    m[7] = (float)((double)yz + wx);
    m[2] = (float)((double)xz + wy);
    m[5] = (float)((double)yz - wx);
    m[8] = (float)(1.0 - ((double)xx + yy));
    m[9] = 0.0f;
    m[10] = 0.0f;
    m[11] = 0.0f;
}

/* FUNCTION: HGSHELL 0x1003dcd4: the quaternion of a turn by angle (degrees) about the axis a, b, c */
void Quat_FromAxisAngle(float a, float b, float c, float angle, float *out)
{
    float half = (float)((double)angle / 2.0);
    float s = Math_SinTable(half);

    out[3] = Math_SinTable((float)((double)half + 90.0));
    out[0] = (float)((double)s * (double)a);
    out[1] = (float)((double)s * (double)b);
    out[2] = (float)((double)s * (double)c);
}

/* FUNCTION: HGSHELL 0x1003dd37: out = a b */
void Quat_Multiply(const float *a, const float *b, float *out)
{
    float dot = (float)((double)a[0] * (double)b[0] + (double)a[1] * (double)b[1] + (double)a[2] * (double)b[2]);
    float w = (float)((double)a[3] * (double)b[3] - (double)dot);
    float x = (float)((double)a[3] * (double)b[0] + (double)b[3] * (double)a[0] + (double)a[1] * (double)b[2] -
                      (double)a[2] * (double)b[1]);
    float y = (float)((double)a[3] * (double)b[1] + (double)b[3] * (double)a[1] + (double)a[2] * (double)b[0] -
                      (double)a[0] * (double)b[2]);
    float z = (float)((double)a[3] * (double)b[2] + (double)b[3] * (double)a[2] + (double)a[0] * (double)b[1] -
                      (double)a[1] * (double)b[0]);

    out[3] = w;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* FUNCTION: HGSHELL 0x1003de44: the quaternion of the turns a, b, c about x, y, z in the order order (0..2) */
void Quat_FromAxisAngles(float a, float b, float c, int order, float *out)
{
    float inner[4], middle[4], outer[4], t[4];

    switch (order) {
    case 1:
        Quat_FromAxisAngle(1.0f, 0.0f, 0.0f, a, inner);
        Quat_FromAxisAngle(0.0f, 1.0f, 0.0f, b, middle);
        Quat_FromAxisAngle(0.0f, 0.0f, 1.0f, c, outer);
        break;
    case 0:
        Quat_FromAxisAngle(1.0f, 0.0f, 0.0f, a, middle);
        Quat_FromAxisAngle(0.0f, 1.0f, 0.0f, b, inner);
        Quat_FromAxisAngle(0.0f, 0.0f, 1.0f, c, outer);
        break;
    case 2:
        Quat_FromAxisAngle(1.0f, 0.0f, 0.0f, a, inner);
        Quat_FromAxisAngle(0.0f, 1.0f, 0.0f, b, outer);
        Quat_FromAxisAngle(0.0f, 0.0f, 1.0f, c, middle);
        break;
    default:
        out[2] = 0.0f;
        out[1] = 0.0f;
        out[0] = 0.0f;
        out[3] = 1.0f;
        return;
    }
    Quat_Multiply(middle, inner, t);
    Quat_Multiply(outer, t, out);
}

/* FUNCTION: HGSHELL 0x1003dfb0: the sine and arc tangent tables (see lib3d_trig_tables.inc) */
void Trig_InitTables()
{
    for (int i = 0; i < 0x200; i++) {
        g_l3d.sineTable[i] = kTrigSine[i];
        g_l3d.atanTable[i] = kTrigAtan[i];
    }
    g_l3d.sineTable[0x200] = kTrigSineEnd;
    g_l3d.atanTable[0x200] = kTrigAtanEnd;
}

/* FUNCTION: HGSHELL 0x1003e036: the sine of the angle (degrees) from the table */
float Math_SinTable(float angle)
{
    int negative = 0;
    int32_t index;
    uint32_t value;

    if (!(std::fabs((double)angle) >= (double)kTiny))
        return 0.0f;
    if ((BitsOf(angle) & 0x80000000u) != 0) {
        angle = -angle;
        negative = 1;
    }
    while ((double)angle > 360.0)
        angle = (float)((double)angle - 360.0);
    if ((double)angle > 180.0) {
        angle = (float)((double)angle - 180.0);
        negative ^= 1;
    }
    if (!((double)angle > 90.0))
        index = Ftol((double)angle * (double)5.6888889f + 0.5);
    else
        index = Ftol((180.0 - (double)angle) * (double)5.6888889f + 0.5);
    value = g_l3d.sineTable[index];
    if (negative)
        value ^= 0x80000000u;
    return FloatOf(value);
}

/* FUNCTION: HGSHELL 0x1003e2e7: the field of view tables: for i / 16, 1 / sqrt(t * t + 1) and t times it */
void Math_BuildFovTables()
{
    for (int i = 0; i < 0x320; i++) {
        double t = (double)i / 16.0;
        double inv = 1.0 / std::sqrt(t * t + 1.0);

        g_l3d.fovCos[i] = (float)inv;
        g_l3d.fovSin[i] = (float)(t * inv);
    }
}

/* FUNCTION: HGSHELL 0x1003e364: the vector's length, approximated: (4 * largest + the others) / 4 */
double Vec_Length(float x, float y, float z)
{
    float big = FloatOf(BitsOf(x) & 0x7fffffffu);
    float mid = FloatOf(BitsOf(z) & 0x7fffffffu);
    float small = FloatOf(BitsOf(y) & 0x7fffffffu);
    float t;

    if (!(big >= mid)) {
        t = big;
        big = mid;
        mid = t;
    }
    if (!(big >= small)) {
        t = big;
        big = small;
        small = t;
    }
    return ((double)big * 4.0 + mid + small) / 4.0;
}

} // namespace Lib3d
