#include "../ai/weapon_select_2.h"
#include "../util/access.h"
#include "../data/views.h"
#include "../data/records9.h"
#include "view_set.h"

// FUNCTION: HGSIM 0x100d3142
void __cdecl View_SetRects(const ScreenRect *src)
{
    int i;

    for (i = 0; i < 11; i++)
        g_viewRects[i] = *src;
    g_viewRects[0].left = 0;
    g_viewRects[0].top = 0;
    g_viewRects[0].right = 0x13f;
    g_viewRects[0].bottom = 0xc7;
    g_viewRects[1].left = 0xc1;
    g_viewRects[1].top = 0x91;
    g_viewRects[1].right = 0xf4;
    g_viewRects[1].bottom = 0xb2;
    g_viewRects[2].left = 0x84;
    g_viewRects[2].top = 0x91;
    g_viewRects[2].right = 0xb7;
    g_viewRects[2].bottom = 0xb2;
    g_viewRects[3].left = 0x47;
    g_viewRects[3].top = 0x91;
    g_viewRects[3].right = 0x7a;
    g_viewRects[3].bottom = 0xb2;
    g_viewRects[4].left = 0xa;
    g_viewRects[4].top = 0x5f;
    g_viewRects[4].right = 0x3d;
    g_viewRects[4].bottom = 0x80;
    g_viewRects[5].left = 0x102;
    g_viewRects[5].top = 0x2d;
    g_viewRects[5].right = 0x135;
    g_viewRects[5].bottom = 0xb2;
    g_viewRects[6].left = 0x102;
    g_viewRects[6].top = 0x5f;
    g_viewRects[6].right = 0x135;
    g_viewRects[6].bottom = 0x80;
    g_viewRects[7].left = 0xa;
    g_viewRects[7].top = 0x91;
    g_viewRects[7].right = 0x3d;
    g_viewRects[7].bottom = 0xb2;
    for (i = 0; i < 20; i++)
        g_paletteNames[i][0] = 0;
}
