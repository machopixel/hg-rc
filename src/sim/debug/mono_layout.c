#include "mono_layout.h"
#include "../data/mono.h"
#include "../data/screen9.h"

// FUNCTION: HGSIM 0x1000856d
void __cdecl Mono_LayoutPoints(void)
{
    void *view = ((void *)&g_screen.rect);
    ScreenPoint *a = SCREEN_POINT_OF(g_mono.frameRateAt);
    ScreenPoint *b = SCREEN_POINT_OF(g_mono.positionAt);
    ScreenPoint *c = SCREEN_POINT_OF(g_mono.memoryAt);

    View_ScalePoint(view, a, a);
    View_ScalePoint(view, b, b);
    View_ScalePoint(view, c, c);
}
