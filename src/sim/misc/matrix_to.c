#include "../world/matrix_to.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../crt/hg_rest.h"
#include "../data/consts10.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "matrix_to.h"
static const char g_strK0K3[20] = "(k >= 0 && k < 3)";  /* (k >= 0 && k < 3) (was 0x10144e20) */
static const char g_strJ0J3[20] = "(j >= 0 && j < 3)";  /* (j >= 0 && j < 3) (was 0x10144dec) */
static const char g_strInB[4] = "in";  /* in (was 0x10144d94) */
static const char g_strIn[4] = "in";  /* in (was 0x10144d70) */
static const char g_strI0I3[20] = "(i >= 0 && i < 3)";  /* (i >= 0 && i < 3) (was 0x10144db8) */
static const char g_strCProjxCodeSimRNDRMATRIXCH[20] = "C:\\hg\\RNDR\\MATRIX.C";  /* C:\\projx\\Code\\sim\\RNDR\\MATRIX.C (was 0x10144e00) */
static const char g_strCProjxCodeSimRNDRMATRIXCG[20] = "C:\\hg\\RNDR\\MATRIX.C";  /* C:\\projx\\Code\\sim\\RNDR\\MATRIX.C (was 0x10144dcc) */
static const char g_strCProjxCodeSimRNDRMATRIXCF[20] = "C:\\hg\\RNDR\\MATRIX.C";  /* C:\\projx\\Code\\sim\\RNDR\\MATRIX.C (was 0x10144d98) */
static const char g_strCProjxCodeSimRNDRMATRIXCE[20] = "C:\\hg\\RNDR\\MATRIX.C";  /* C:\\projx\\Code\\sim\\RNDR\\MATRIX.C (was 0x10144d74) */
static const char g_strCProjxCodeSimRNDRMATRIXCD[20] = "C:\\hg\\RNDR\\MATRIX.C";  /* C:\\projx\\Code\\sim\\RNDR\\MATRIX.C (was 0x10144d50) */
static const float g_quatKOne = 1.0f;  /* (was 0x1012b554) */
static const float g_quatKHalf = 0.5f;  /* (was 0x1012b558) */

/*
 * Floating point: the x87 code runs with the control word 0x27f (53-bit precision), so every sum, product and
 * quotient below is rounded to double as there, and to float where the original stores a float: bit-exact.
 * fabs and sqrt (the C library's) give results that are already doubles.
 */

/*
 * The rotation matrix (3 x 3 floats, rows of 3, then three zero floats) of the quaternion q = (x, y, z, w), scaled
 * by 2 / |q|^2 (0 when |q|^2 is below 1e-7).
 */
// FUNCTION: HGSIM 0x10060b76
void __cdecl Quat_ToMatrix(const float *q, float *m)
{
    double n;
    float nf, s, x, y, z, wx, wy, wz, xx, xy, xz, yy, yz, zz;

    if (q == 0)
        Crt_Assert((g_strIn), (g_strCProjxCodeSimRNDRMATRIXCD), 0x22d);
    n = (double)q[0] * q[0] + (double)q[1] * q[1] + (double)q[2] * q[2] + (double)q[3] * q[3];
    nf = (float)n;
    if (!(W8V_FABS(n) >= (double)g_quatKTiny))
        s = 0.0f;
    else
        s = (float)((double)g_mathKTwo / (double)nf);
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
    m[0] = (float)((double)g_quatKOne - ((double)yy + zz));
    m[3] = (float)((double)xy + wz);
    m[6] = (float)((double)xz - wy);
    m[1] = (float)((double)xy - wz);
    m[4] = (float)((double)g_quatKOne - ((double)xx + zz));
    m[7] = (float)((double)yz + wx);
    m[2] = (float)((double)xz + wy);
    m[5] = (float)((double)yz - wx);
    m[8] = (float)((double)g_quatKOne - ((double)xx + yy));
    ((u32a *)m)[11] = 0;
    ((u32a *)m)[10] = 0;
    ((u32a *)m)[9] = 0;
}

/* Element (row, column) of a 3 x 3 float matrix. */
#define M(r, c) m[(r) * 3 + (c)]

/* q[0], q[1] or q[2] for an index 0, 1 or anything else, like the original's switches. */
static float *Slot(float *q, int32_t i)
{
    return i == 0 ? &q[0] : i == 1 ? &q[1] : &q[2];
}

/*
 * The quaternion (x, y, z, w) of a rotation matrix. NOTE: the original first copies the element m[2][2] over
 * m[1][1] and m[1][1] over m[0][0] (so it writes to the matrix and uses m[2][2] as the "trace"); kept as it is.
 */
// FUNCTION: HGSIM 0x10060d2e
void __cdecl Matrix_ToQuat(float *m, float *q)
{
    const u32a *next = ((u32a *)g_quatNext);
    double r;
    float s;
    int32_t i, j, k;

    if (m == 0)
        Crt_Assert((g_strInB), (g_strCProjxCodeSimRNDRMATRIXCE), 0x254);
    ((u32a *)m)[4] = ((const u32a *)m)[8];
    ((u32a *)m)[0] = ((const u32a *)m)[4];
    if (m[0] > g_quatKTiny) {
        r = W8V_SQRT((double)m[0] + g_interpbodyKOne);
        s = (float)r;
        q[3] = (float)(r * (double)g_quatKHalf);
        q[0] = (float)(((double)m[5] - m[7]) * s);
        q[1] = (float)(((double)m[6] - m[2]) * s);
        q[2] = (float)(((double)m[1] - m[3]) * s);
        return;
    }
    i = 0;
    if (m[4] > m[0])
        i = 1;
    if (m[8] > M(i, i))
        i = 2;
    j = (int32_t)next[i];
    k = (int32_t)next[j];
    s = (float)W8V_SQRT((double)M(i, i) - ((double)M(j, j) + M(k, k)) + g_interpbodyKOne);
    if (i < 0 || i >= 3)
        Crt_Assert((g_strI0I3), (g_strCProjxCodeSimRNDRMATRIXCF), 0x26a);
    if (j < 0 || j >= 3)
        Crt_Assert((g_strJ0J3), (g_strCProjxCodeSimRNDRMATRIXCG), 0x26b);
    if (k < 0 || k >= 3)
        Crt_Assert((g_strK0K3), (g_strCProjxCodeSimRNDRMATRIXCH), 0x26c);
    *Slot(q, i) = (float)((double)s * g_quatKHalf);
    s = (float)((double)g_quatKHalf / s);
    q[3] = (float)(((double)M(j, k) - M(k, j)) * s);
    *Slot(q, j) = (float)(((double)M(i, j) - M(j, i)) * s);
    *Slot(q, k) = (float)(((double)M(i, k) + M(k, i)) * s);
}
