#include "model_push.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../view/view.h"
#include "../view/mat3x4_invert.h"
#include "../world/hud_shake.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../util/mat_from.h"
static const float g_renderTwoE = 2.0f;  /* (was 0x1012bab8) */

#define W11_NODE(i) (&g_nodeRecords[i])

typedef union {
    float f;
    uint32_t u;
} W11Bits;

/* one axis of the box: the size must not be negative (low moved by it), then size = low + size (the high) */
static void W11_Axis(HgWord *lo, HgWord *size)
{
    if ((size->u32 & 0x80000000u) != 0) {
        lo->f32 = (float)((double)lo->f32 + (double)size->f32);
        size->f32 = -size->f32;
    }
    size->f32 = (float)((double)size->f32 + (double)lo->f32);
}

static uint32_t W11_Neg(HgWord v)
{
    W11Bits r;

    r.f = -v.f32;
    return r.u;
}

// FUNCTION: HGSIM 0x100b3b16
void __cdecl Model_PushTransform(const int32_t *part)
{
    uint32_t scale[12];
    float a[12], b[12];
    TransformNode *n, *p;
    float *mat;
    int i;

    if (g_slotCount == 0) {
        g_nodeUsed = (int32_t)(u32a)(0);
        for (i = 0; i < ((int32_t)g_deferredMax); i++)
            ((u32a *)g_nodeIndexTable)[i] = 0xffffffffu;
        g_nodeSlotLinks[1 + g_slotCount] = 0xffffffffu;
    }
    if (((int32_t)g_slotValue) >= 0x20 || ((int32_t)g_slotValue) < 0)
        return;
    g_slotCount++;
    g_nodeSlotLinks[1 + g_slotCount] = g_slotValue;
    n = W11_NODE(g_slotValue);
    for (i = 0; i < 6; i++)
        n->box[i].f32 = (float)part[2 + i];
    n->parent = (int32_t)g_nodeSlotLinks[g_slotCount];
    for (i = 0; i < 9; i++)
        n->scale[i] = Bits_OfFloat(g_nodeTransform[i]);
    W11_Axis(&n->box[0], &n->box[3]);
    W11_Axis(&n->box[1], &n->box[4]);
    W11_Axis(&n->box[2], &n->box[5]);
    n->centre[0].f32 = (float)(((double)n->box[3].f32 + (double)n->box[0].f32) / (double)g_renderTwoE);
    n->centre[1].f32 = (float)(((double)n->box[4].f32 + (double)n->box[1].f32) / (double)g_renderTwoE);
    n->centre[2].f32 = (float)(((double)n->box[5].f32 + (double)n->box[2].f32) / (double)g_renderTwoE);
    mat = n->matrix;

    /* a scale matrix from +0x24.. that the original builds and never uses */
    Mat3x4_SetIdentity(scale);
    scale[0] = n->scale[0];
    scale[4] = n->scale[1];
    scale[8] = n->scale[2];

    Mat_FromAngles((float *)a, 0, 0, 0, W11_Neg(n->centre[0]), W11_Neg(n->centre[1]), W11_Neg(n->centre[2]));
    Mat_FromAngles((float *)b, n->turn[0], n->turn[1], n->turn[2], 0, 0, 0);
    Mat3x4_Multiply(b, a, mat);
    Mat_FromAngles((float *)a, 0, 0, 0, n->turn2[0], n->turn2[1], n->turn2[2]);
    Mat3x4_Multiply(a, mat, mat);
    Mat_FromAngles((float *)a, 0, 0, 0, n->centre[0].u32, n->centre[1].u32, n->centre[2].u32);
    Mat3x4_Multiply(a, mat, mat);
    for (p = n; p->parent != -1;) {
        p = W11_NODE(p->parent);
        Mat3x4_Multiply(p->matrix, mat, mat);
    }
    for (i = 0; i < 9; i++)
        g_nodeTransform[i] = Float_OfBits(g_nodeTransformDefault[i]);
    g_nodeNext = (int32_t)(u32a)(g_slotValue);
    g_slotValue++;
}
