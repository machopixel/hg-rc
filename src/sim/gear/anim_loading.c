#include "../world/keyboard_flush.h"
#include "../view/screen_types.h"
#include "../../platform/plat.h"
#include "../util/access.h"
#include "../crt/heap_alloc.h"
#include "heap_alloc.h"
#include "../hud/ai_choose.h"
#include "../hud/cache_load.h"
#include "../world/cache_release.h"
#include "../world/str_compare.h"
#include "../files/crt_f.h"
#include "../hud/gfx_draw_2.h"
#include "../../platform/damagelog.h"
#include "../data/platform.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/texts.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../crt/crt_f_4.h"
#include "../crt/heap_alloc_3.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/cache_release.h"
#include "../files/lang_key.h"
#include "anim_loading.h"
#include "../gfx/gfx_draw.h"
#include "../gfx/gfx_shape.h"
static const char g_animNameTerrain[12] = "TERR0001";  /* "TERR0001" (was 0x10150ab4) */
static const char g_animNameLaunchH[12] = "LAUNCH_H";  /* "LAUNCH_H" (was 0x10150aa8) */
static const char g_animNameLaunchD[8] = "launch";  /* "launch" (was 0x10150a90) */
static const char g_animNameLaunchC[8] = "launch";  /* "launch" (was 0x10150a74) */
static const char g_animNameLaunchB[8] = "launch";  /* "launch" (was 0x10150a50) */
static const char g_animNameLaunchA[8] = "launch";  /* "launch" (was 0x10150a2c) */
static const char g_animFormatPathD[16] = "%c:\134%s\134%s6.%s";  /* "%c:\134%s\134%s6.%s" (was 0x10150a98) */
static const char g_animFormatPathC[16] = "%c:\134%s\134%s6.%s";  /* "%c:\134%s\134%s6.%s" (was 0x10150a7c) */
static const char g_animFormatPathB[16] = "%c:\134%s\134%s6.%s";  /* "%c:\134%s\134%s6.%s" (was 0x10150a58) */
static const char g_animFormatPathA[16] = "%c:\134%s\134%s6.%s";  /* "%c:\134%s\134%s6.%s" (was 0x10150a34) */
static const char g_animExtShpD[4] = "shp";  /* "shp" (was 0x10150a8c) */
static const char g_animExtShpC[4] = "shp";  /* "shp" (was 0x10150a68) */
static const char g_animExtShpB[4] = "shp";  /* "shp" (was 0x10150a44) */
static const char g_animExtShpA[4] = "shp";  /* "shp" (was 0x10150a18) */
static const char g_animDirLaunchC[8] = "launch";  /* "launch" (was 0x10150a6c) */
static const char g_animTextLockFailed[44] = "StartSupanim: LockDisplayBuffer failed.\n";  /* "StartSupanim: LockDisplayBuffer failed.\n" (was 0x10150ac0) */
static const char g_animDirNetmechB[8] = "netmech";  /* "netmech" (was 0x10150a48) */
static const char g_animDirNetmechA[8] = "netmech";  /* "netmech" (was 0x10150a24) */
static const char g_animDirSupanm[8] = "supanm";  /* "supanm" (was 0x10150a1c) */

#define W28_BOX_X() g_animBoxX         /* the animation's 640x480 box on the screen */
#define W28_BOX_Y() g_animBoxY
#define W28_ANIM (&g_animDraw.pane)    /* the animation's draw record */

typedef void(__cdecl *W28PaletteFn)(uint32_t first, uint32_t count, void *colours, uint32_t now);
typedef void(__cdecl *W28FadeFn)(void *colours, uint32_t steps);
typedef int32_t(__cdecl *W28AskFn)(void);
typedef void(__cdecl *W28VoidFn)(void);
typedef void(__cdecl *W28RectFn)(uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1);
typedef void(__cdecl *W28DrawFn)(void *record, uint32_t shapes, uint32_t frame, uint32_t x, uint32_t y);
typedef void(__cdecl *W28ClearFn)(void *record, uint32_t colour);
typedef void(__cdecl *W28ShapePalFn)(uint32_t shapes, uint32_t index, void *colours);
typedef uint32_t(__cdecl *W28CountFn)(uint32_t shapes);
typedef void(__cdecl *W28LogFn)(const char *text);

#define W28_DRAW(shapes, frame, x, y) Gfx_DrawShape(W28_ANIM, (const uint8_t *)((shapes)), (frame), (x), (y))

int g_w28Anim;                             /* 1 while the loading animation runs on the game's thread */
uint32_t g_w28AnimLast;                    /* Plat_TicksMs of its last tick */

static int32_t W28_BufferReady(void)
{
    if (g_window.active == 0)
        return -1;
    return Display_Ask();
}

static void W28_ShowBox(void)
{
    Screen_CopyRect(W28_BOX_X(), W28_BOX_Y(), W28_BOX_X() + 0x27f,
                                                     W28_BOX_Y() + 0x1df);
}

// FUNCTION: HGSIM 0x100b82a0
void __cdecl Anim_StartLoading(int longWait)
{
    uint32_t size = 0;
    uint8_t *data, *colours;
    char drive;
    const char *name;

    Plat_CurrentDir(g_animPathA, 0x100);
    drive = *g_animPathA;
    g_animNameBackground = 0;
    g_animNameFrames = 0;
    if (g_animNameBackground == 0 || *g_animNameBackground == 0) {
        name = g_netActive == 0 ? g_animDirSupanm : g_animDirNetmechA;
        Crt_SPrintf(g_animPathA, g_animFormatPathA, (int)drive,
                    g_animNameLaunchA, name, g_animExtShpA);
    } else {
        name = g_netActive == 0 ? g_animNameBackground : g_animDirNetmechB;
        Crt_SPrintf(g_animPathA, g_animFormatPathB, (int)drive,
                    g_animNameLaunchB, name, g_animExtShpB);
    }
    if (g_animNameFrames == 0 || *g_animNameFrames == 0)
        Crt_SPrintf(g_animPathB, g_animFormatPathC, (int)drive,
                    g_animNameLaunchC, g_animDirLaunchC,
                    g_animExtShpC);
    else
        Crt_SPrintf(g_animPathB, g_animFormatPathD, (int)drive,
                    g_animNameLaunchD, g_animNameFrames,
                    g_animExtShpD);
    Str_Copy(g_animPathA, g_animNameLaunchH);
    Str_Copy(g_animPathB, g_animNameTerrain);
    data = (uint8_t *)Cache_Load(g_animPathA, (char *)FILE_EXT(FX_SHP), &size);
    if (data == 0)
        return;
    g_animBackground = Heap_AllocRaw(size);
    Mem_Move((void *)(uintptr_t)g_animBackground, data, size);
    Name_Release((const uint32_t *)g_animPathA, (const char *)FILE_EXT(FX_SHP));
    Cache_Release(g_animPathA, (char *)FILE_EXT(FX_SHP));
    colours = (uint8_t *)Heap_AllocZero(0x300);
    if (colours == 0)
        return;
    Display_SetPalette(0, 0x100, colours, 1);
    Mem_Move(&g_animDraw.image, ((uint8_t *)&g_screen.rect), 0x14);
    g_animDraw.image.maxX = g_renderDriver.width - 1;
    g_animDraw.image.maxY = g_renderDriver.height - 1;
    g_animDraw.pane.image = &g_animDraw.image;
    g_animDraw.pane.right = g_renderDriver.width - 1;
    g_animDraw.pane.bottom = g_renderDriver.height - 1;
    W28_BOX_X() = (uint32_t)(((int32_t)g_animDraw.pane.left + (int32_t)g_animDraw.pane.right) >> 1) - 0x140;
    W28_BOX_Y() = (uint32_t)(((int32_t)g_animDraw.pane.top + (int32_t)g_animDraw.pane.bottom) >> 1) - 0xf0;
    if (W28_BufferReady() != 0) {
        Debug_DamageLogPrint(g_animTextLockFailed);
        return;
    }
    g_animDraw.image.pixels = g_screen.rect.pixels;
    g_animDraw.image.maxX = g_screen.rect.maxX;
    Gfx_FillPane(W28_ANIM, 0xf0);
    Gfx_ShapePalette((const uint8_t *)(g_animBackground), 0, (uint8_t *)(colours));
    Display_SetPalette(0, 0x100, colours, 1);
    W28_DRAW(g_animBackground, 0, W28_BOX_X(), W28_BOX_Y());
    Display_Fade(colours, longWait != 0 ? 0x3c : 2);
    Heap_FreeRaw(colours);
    if (*g_animPathB != 0) {
        data = (uint8_t *)Cache_Load(g_animPathB, (char *)FILE_EXT(FX_SHP), &size);
        if (data == 0)
            return;
        g_animFrames = Heap_AllocRaw(size);
        Mem_Move((void *)(uintptr_t)g_animFrames, data, size);
        Name_Release((const uint32_t *)g_animPathB, (const char *)FILE_EXT(FX_SHP));
        Cache_Release(g_animPathB, (char *)FILE_EXT(FX_SHP));
        g_animFrameCount = Gfx_ShapeCount((const uint8_t *)(g_animFrames));
        g_loadingAnim.frameX = W28_BOX_X();
        g_loadingAnim.frameY = W28_BOX_Y();
        W28_DRAW(g_animFrames, 0, g_loadingAnim.frameX, g_loadingAnim.frameY);
    }
    W28_ShowBox();
    /* 1.2 screen kinds 0..4 (DirectDraw, DISPDIB): unreachable, kept as commented code by decision */
//     if (g_displayDriver->kind == DISPLAY_KIND_DISPDIB) {
//         if (W28_BufferReady() == 0) {
//             W28_DRAW(g_animBackground, 0, 0, 0);
//             if (g_animFrames != 0)
//                 W28_DRAW(g_animFrames, 0, g_loadingAnim.frameX, g_loadingAnim.frameY);
//             if (g_window.active != 0)
//                 Screen_Present();
//         }
//         return;
//     }
    /* deliberate change: no Windows timer thread; W28_AnimPoll ticks on the game's thread */
    g_loadingAnim.timer = 0;
    g_loadingAnim.timerPeriod = 10;
    g_w28Anim = 1;
    g_w28AnimLast = Plat_TicksMs();
}

// FUNCTION: HGSIM 0x100b8834
void __cdecl Anim_LoadingTick(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    (void)a, (void)b, (void)c, (void)d, (void)e;
    if (g_animLoaded == 0 || g_animBackground == 0)
        return;
    if (W28_BufferReady() != 0)
        return;
    g_animDraw.image.pixels = g_screen.rect.pixels;
    g_animDraw.image.maxX = g_screen.rect.maxX;
    W28_DRAW(g_animBackground, 0, W28_BOX_X(), W28_BOX_Y());
    if (g_animFrames != 0)
        W28_DRAW(g_animFrames, g_loadingAnim.frame, g_loadingAnim.frameX, g_loadingAnim.frameY);
    W28_ShowBox();
    if (g_animFrameCount != 0)
        g_loadingAnim.frame = (uint32_t)(((int32_t)g_loadingAnim.frame + 1) % (int32_t)g_animFrameCount);
}

void __cdecl W28_AnimPoll(void)
{
    static int busy;
    uint32_t now;

    if (!g_w28Anim || busy)
        return;
    if (g_animBackground == 0) {            /* StopSupanim (Display_Shutdown) has freed it */
        g_w28Anim = 0;
        return;
    }
    now = Plat_TicksMs();
    if (now - g_w28AnimLast < 250)
        return;
    g_w28AnimLast = now;
    busy = 1;
    Anim_LoadingTick(0, 0, 0, 0, 0);
    busy = 0;
}
