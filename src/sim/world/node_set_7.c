#include "../files/array_insert.h"
#include "../util/access.h"
#include "../util/x87_less.h"
#include "../data/renderconst.h"
#include "../data/records9.h"
#include "node_set_7.h"
static const float g_renderOneOver65536 = 1.52587891e-05f;  /* (was 0x1012babc) */

// FUNCTION: HGSIM 0x100b3fd5
void __cdecl Node_SetTransform(int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
    g_nodeTransform[0] = (float)a;
    g_nodeTransform[1] = (float)b;
    g_nodeTransform[2] = (float)c;
    g_nodeTransform[3] = (float)((double)d * (double)g_renderOneOver65536);
    g_nodeTransform[4] = (float)((double)e * (double)g_renderOneOver65536);
    g_nodeTransform[5] = (float)((double)f * (double)g_renderOneOver65536);
    g_nodeTransform[6] = (float)g;
    g_nodeTransform[7] = (float)h;
    g_nodeTransform[8] = (float)i;
}
