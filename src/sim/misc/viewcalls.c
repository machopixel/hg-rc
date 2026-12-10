/* The view records' routines by name (viewcalls.h). */
#include "../hud/viewcalls.h"
#include "viewcalls.h"
#include "../view/screen_types.h"

void __cdecl Pane_DrawFrame(ScreenRect *bmp, int32_t colour);
int __cdecl Pane_InCircle(const ScreenRect *rect, int x, int y);
int32_t *__cdecl Pane_BorderPoint(const ScreenRect *rect, const int32_t *pt, int32_t *out);
int32_t *__cdecl Pane_DirectionTo(const ScreenRect *rect, const int32_t *pt, int32_t *out);
int32_t *__cdecl Pane_AnglePoint(const ScreenRect *rect, float angle, int32_t *out);
int32_t *__cdecl Pane_AngleToEdge(const ScreenRect *rect, float angle, int32_t *out);

/* the original's routine table 0x1014bf08: 1, 4..8 hold a routine, 0, 2, 3 and 9 none */
int __cdecl View_HasRoutine(uint32_t number)
{
    switch (number) {
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        return 1;
    }
    return 0;
}

int __cdecl View_Seen(uint32_t number, const void *pane, uint32_t x, uint32_t y)
{
    switch (number) {
    case 4:
        return Pane_InCircle((const ScreenRect *)pane, (int)x, (int)y);
    }
    return 0;
}

void __cdecl View_Edge(uint32_t number, const void *pane, uint32_t *x, uint32_t *y)
{
    switch (number) {
    case 5:
        Pane_BorderPoint((const ScreenRect *)pane, (const int32_t *)x, (int32_t *)y);
        break;
    case 6:
        Pane_DirectionTo((const ScreenRect *)pane, (const int32_t *)x, (int32_t *)y);
        break;
    }
}

void __cdecl View_Needle(uint32_t number, const void *pane, float angle, int32_t *end)
{
    switch (number) {
    case 7:
        Pane_AnglePoint((const ScreenRect *)pane, angle, end);
        break;
    case 8:
        Pane_AngleToEdge((const ScreenRect *)pane, angle, end);
        break;
    }
}

void __cdecl View_End(uint32_t number, const void *pane, uint32_t arg)
{
    /* the views' numbers here (0, 2) name no routine */
    (void)number;
    (void)pane;
    (void)arg;
}
