#include "light_set.h"
#include "../util/access.h"
#include "../data/pool.h"
#include "../data/renderstate.h"
#include "../data/hud9.h"
#include "../data/records9.h"

// FUNCTION: HGSIM 0x10058549
void __cdecl Light_SetAmbient(int v)
{
    if (v < 1)
        v = 0;
    else if (v > 0x80)
        v = 0x80;
    g_lighting.scale = (uint32_t)(int32_t)(v);
}

// FUNCTION: HGSIM 0x100585c4
int __cdecl Light_Switch(int v)
{
    if (v == -1)
        return ((int32_t)g_lighting.shade);
    g_lighting.shade = (uint32_t)(int32_t)(v);
    return v;
}

// FUNCTION: HGSIM 0x10058716
void __cdecl Light_SetPosition(float a, float b, float c, uint32_t d)
{
    g_lighting.rotVector[1] = a;
    g_lighting.rotVector[2] = b;
    g_lighting.rotVector[0] = c;
    g_lighting.rotNoTranslate = d;
}

// FUNCTION: HGSIM 0x1005873d
void __cdecl Light_SetLevelValue(uint32_t a)
{
    g_lighting.level = a;
}
