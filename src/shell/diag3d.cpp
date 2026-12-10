/*
 * The shell's 3D diagnostics (diag3d.h). Which draws are logged: the first 12 after the switch, then one in 120, and
 * each one whose counts differ from the last logged one (a model dropped, polygons gone). A logged draw's rectangle is
 * summed right after the draw; when the picture is next shown, a different sum means something drew over it.
 */
#include <cstdarg>
#include <cstdio>
#include <cstring>

#include "diag3d.h"
#include "framework.h"
#include "gfx.h"

extern "C" int Hooks_ConfigWord(const char *word);
extern "C" void DebugPrintf(const char *fmt, ...);

namespace {

struct Counts {
    int32_t tested[8];      /* by the view test's result: 0 in view, 1 own mark, 4 near, 5 far, 6 sides, 7 top/bottom */
    int32_t hidden;
    int32_t renderCalls;
    int32_t kept;
};

int g_on = -1;
uint32_t g_draws;
Counts g_now;
Counts g_last;
int g_logging;

/* the last logged draw, waiting for the picture to be shown */
int g_pending;
ShellRect g_pendingRect;
uint32_t g_pendingSum;
uint32_t g_pendingDraw;

}  // namespace

int Diag3d_On()
{
    if (g_on < 0)
        g_on = Hooks_ConfigWord("shell3dlog") != 0 ? 1 : 0;
    return g_on;
}

void Diag3d_Tested(int result)
{
    g_now.tested[result & 7] += 1;
}

void Diag3d_Hidden()
{
    g_now.hidden += 1;
}

void Diag3d_RenderCall()
{
    g_now.renderCalls += 1;
}

void Diag3d_Kept(int32_t polys)
{
    g_now.kept += polys;
}

int Diag3d_BeginDraw()
{
    memset(&g_now, 0, sizeof(g_now));
    g_logging = 0;
    if (Diag3d_On() == 0)
        return 0;
    g_draws += 1;
    g_logging = g_draws <= 12 || g_draws % 120 == 0;
    return g_logging;
}

void Diag3d_Log(const char *fmt, ...)
{
    char line[512];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(line, sizeof(line), fmt, ap);
    va_end(ap);
    DebugPrintf("shell3d: %s\n", line);
}

uint32_t Diag3d_Sum(const ShellSurface *surface, const ShellRect *rect)
{
    uint32_t sum = 0x811c9dc5u;

    if (Diag3d_On() == 0 || surface == nullptr || surface->bits == nullptr || rect == nullptr)
        return 0;
    for (int32_t y = rect->top; y <= rect->bottom && y <= surface->maxY; y++) {
        if (y < 0)
            continue;
        for (int32_t x = rect->left; x <= rect->right && x <= surface->maxX; x++) {
            if (x < 0)
                continue;
            sum = (sum ^ surface->bits[(size_t)y * (size_t)(surface->maxX + 1) + (size_t)x]) * 0x01000193u;
        }
    }
    return sum;
}

void Diag3d_EndDraw(const ShellSurface *surface, const ShellRect *rect, uint32_t before)
{
    uint32_t after;
    int changed;

    if (Diag3d_On() == 0)
        return;
    changed = memcmp(&g_now, &g_last, sizeof(g_now)) != 0;
    if (g_logging == 0 && changed == 0)
        return;
    after = Diag3d_Sum(surface, rect);
    Diag3d_Log("draw %u: models tested %d (in view %d, own mark %d, near %d, far %d, sides %d, top/bottom %d, "
               "other %d), hidden %d; polygons kept %d, renderer calls %d; view picture %s by the draw",
               g_draws, g_now.tested[0] + g_now.tested[1] + g_now.tested[2] + g_now.tested[3] + g_now.tested[4] +
                            g_now.tested[5] + g_now.tested[6] + g_now.tested[7],
               g_now.tested[0], g_now.tested[1], g_now.tested[4], g_now.tested[5], g_now.tested[6], g_now.tested[7],
               g_now.tested[2] + g_now.tested[3], g_now.hidden, g_now.kept, g_now.renderCalls,
               after != before ? "CHANGED" : "NOT changed");
    g_last = g_now;
    g_pending = 1;
    g_pendingRect = *rect;
    g_pendingSum = after;
    g_pendingDraw = g_draws;
}

void Diag3d_BeforeShow(const ShellSurface *surface)
{
    if (g_pending == 0)
        return;
    g_pending = 0;
    Diag3d_Log("draw %u: when shown, the view picture is %s", g_pendingDraw,
               Diag3d_Sum(surface, &g_pendingRect) == g_pendingSum ? "as the draw left it"
                                                                     : "DIFFERENT (drawn over after the draw)");
}
