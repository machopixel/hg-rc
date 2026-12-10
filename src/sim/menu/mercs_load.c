#include "../mission/mercs_load.h"
#include "../data/panelslot.h"
#include "../data/menus.h"
#include "../data/textpanels.h"
#include "../view/screen_types.h"
#include "../data/missions.h"
#include "menu_is.h"
#include "panel_open.h"
#include "objective_add.h"
#include "../gear/net_on.h"
#include "rect_scale.h"
#include "../hud/camera_pop.h"
#include "../hud/cell_for.h"
#include "../hud/ai_choose.h"
#include "../world/str_compare.h"
#include "str_c.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../../platform/plat.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../files/camera_mode.h"
#include "menu_draw.h"
#include "../hud/pane_angle.h"
#include "../hud/pane_draw.h"
#include "../world/keyboard_flush.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../data/objtext.h"
#include "../data/hud.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw.h"
#include "../gfx/gfx_shape.h"
#include "../hud/hudobj_next.h"
#include "mercs_load.h"
#include "pause_draw.h"
#include "text_draw.h"
#include "../mission/objective_add.h"
#include "../render/gfx_draw.h"
#include "../sound/cd_find.h"
#include "../util/rect_scale.h"
#include "../util/rect_scale_5.h"
#include "../util/vec_length_2.h"
static const char g_strKeatingD[8] = "keating";  /* keating (was 0x10149e2c) */
static const char g_strKeatingC[8] = "keating";  /* keating (was 0x10149e1c) */
static const char g_strKeatingB[8] = "keating";  /* keating (was 0x10149e04) */
static const char g_strKeating[8] = "keating";  /* keating (was 0x10149df0) */
static const char g_strWbD[4] = "wb";  /* wb (was 0x10149ae4) */
static const char g_strSfl[8] = ".sfl";  /* .sfl (was 0x10149e38) */
static const char g_strRbB[4] = "rb";  /* rb (was 0x10149af4) */
static const char g_strMercsHudB[12] = "mercs.hud";  /* mercs.hud (was 0x10149af8) */
static const char g_strMercsHud[12] = "mercs.hud";  /* mercs.hud (was 0x10149ae8) */
static const char g_strFmtSSfl[12] = "%s\\*.sfl";  /* %s\\*.sfl (was 0x10149df8) */
static const char g_strFmtS[4] = "%s";  /* %s (was 0x10149e34) */
static const char g_strFmtCFmtSSfl[16] = "%c:\\%s\\*.sfl";  /* %c:\\%s\\*.sfl (was 0x10149e0c) */
static const char g_strFmtCFmtS[8] = "%c:\\%s";  /* %c:\\%s (was 0x10149e24) */
static const char g_strFONT[8] = "FONT";  /* FONT (was 0x10149da0) */
static const char g_strFNT[4] = "FNT";  /* FNT (was 0x10149da8) */
static const char g_strEmpty[4] = "\\";  /* \\ (was 0x10149e40) */

/*
 * (value << 16) / divisor with the original's 64-bit signed division (cdq, shld, shl, idiv), truncated toward
 * zero. The original raises a divide error for a zero divisor or a quotient that does not fit 32 bits; this
 * version returns the low 32 bits of the quotient (0 for a zero divisor).
 */
static int32_t DivShifted16(int32_t value, int32_t divisor)
{
    uint32_t nmag = value < 0 ? 0u - (uint32_t)value : (uint32_t)value;
    uint32_t dmag = divisor < 0 ? 0u - (uint32_t)divisor : (uint32_t)divisor;
    uint64_t n = (uint64_t)nmag << 16;
    uint64_t rem = 0, quot = 0;
    int i;

    if (dmag == 0)
        return 0;
    for (i = 47; i >= 0; i--) {
        rem = (rem << 1) | ((n >> i) & 1);
        if (rem >= dmag) {
            rem -= dmag;
            quot |= (uint64_t)1 << i;
        }
    }
    if ((value < 0) != (divisor < 0))
        quot = 0 - quot;
    return (int32_t)(uint32_t)quot;
}

// FUNCTION: HGSIM 0x10074cea
void __cdecl Menu_DrawTextPanel(uint8_t *s, int32_t code)
{
    TextPanel *tp = (TextPanel *)s;
    ScreenRect *frame = tp->frame;
    ScreenRect *text = tp->text;
    int32_t point[2];
    const uint8_t *data;
    uint32_t size;
    int32_t sx, sy, step, shift;

    if (frame == 0 || text == 0 || frame->image == 0 || text->image == 0)
        return;
    if (tp->image != 0) {
        if (g_language == 0)
            ((char *)tp->image)[2] = 0x4c;   /* the picture name's third letter: 'L' */
        if (g_renderOptions.lightLevel != 0)
            ((char *)tp->image)[7] = 0x47;   /* its eighth: 'G' */
        data = ((const uint8_t *)Cache_Load((char *)tp->image, (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));
        if (data != 0) {
            size = Gfx_ShapeHeader(data, 0);
            Name_Release((const uint32_t *)tp->image, (const char *)FILE_EXT(FX_SHP));
            sx = (int32_t)size >> 16;
            sy = (int32_t)(size & 0xffff);
            sx = DivShifted16(sx, (int32_t)(g_screen.lastX + 1));
            sy = DivShifted16(sy, (int32_t)(g_screen.lastY + 1));
            sx = DivShifted16(sx, (int32_t)((uint32_t)text->right - (uint32_t)text->left + 1));
            sy = DivShifted16(sy, (int32_t)((uint32_t)text->bottom - (uint32_t)text->top + 1));
            Rect_ScaleAroundCenter(text, text, sx, sy);
        }
    }
    point[0] = 0;
    step = DivShifted16(1, (int32_t)(tp->style[2] + 2));
    point[1] = step;
    tp->points[0].y = (int32_t) (uint32_t)DivShifted16(step, 0x20000);
    tp->points[3].y = (int32_t) (uint32_t)step + (uint32_t)step;
    tp->points[2].y = tp->points[3].y;
    tp->points[1].y = tp->points[2].y;
    if (code == 5) {
        View_ScaleRect(frame->image, frame, frame);
        View_ScaleRect(text->image, text, text);
    }
    /* the point {0, step} lies in the original's frame like this array: the scaling writes both values */
    Rect_ScalePoint(frame, SCREEN_POINT_OF(point), SCREEN_POINT_OF(point));
    Rect_ScalePoint(frame, &tp->points[0], &tp->points[0]);
    Rect_ScalePoint(frame, &tp->points[1], &tp->points[1]);
    Rect_ScalePoint(frame, &tp->points[2], &tp->points[2]);
    Rect_ScalePoint(frame, &tp->points[3], &tp->points[3]);
    if (tp->flags & 0x10) {
        shift = (int32_t)((uint32_t)text->left - (uint32_t)frame->left);
        text->left = (int32_t)((uint32_t)text->left - (uint32_t)shift);
        text->right = (int32_t)((uint32_t)text->right - (uint32_t)shift);
    }
    tp->rowPoint[0] = (uint32_t)point[0];
    tp->rowPoint[1] = (uint32_t)point[1];
}

// FUNCTION: HGSIM 0x10075667
int32_t __cdecl Screen_DrawPanel(uint8_t *s)
{
    TextPanel *tp = (TextPanel *)(void *)s;
    ScreenRect *frame = tp->frame;
    ScreenRect *data;

    if (frame == 0)
        return 0;
    data = tp->text;
    if (data == 0)
        return 0;
    Screen_LoadImages(s);
    if (tp->flags & 0x20)
        Gfx_FillPane(frame, 0xf0);
    if (tp->backImage != 0) {
        W30_Shape(data, (const uint8_t *)(uintptr_t)tp->backImage, 0, 0, 0);
    }
    if (tp->flags & 4)
        Pane_DrawFrame(frame, 0x1c);
    Menu_DrawTop((uint8_t *)(s));
    return Menu_IsEmpty(tp) == 0;
}

// FUNCTION: HGSIM 0x10077d50
void __cdecl Mercs_Save(void)
{
    CrtStream *file;
    int i;

    g_objectsRestore = 1;
    Hud_SavePanelModes();
    for (i = 0; i < 7; i++)
        ((u32a *)g_hudPanelSaved)[i] = ((u32a *)g_hudPanelValues)[i];
    g_restoreA = g_restoreObjects;
    g_restoreHudMap = g_hudMapToggle;
    g_restoreModeRequest = (int32_t)(u32a)(((u32a)g_gameMode));
    file = Crt_FOpen((const char *)((uint8_t *)g_strMercsHud), (const char *)((uint8_t *)g_strWbD));
    if (file == 0)
        return;
    Crt_FWrite(((uint8_t *)g_hudPanelSaved), 4, 7, file);
    Crt_FWrite(((uint8_t *)&g_restoreA), 4, 1, file);
    Crt_FWrite(((uint8_t *)&g_restoreHudMap), 4, 1, file);
    Crt_FWrite(((uint8_t *)&g_restoreModeRequest), 4, 1, file);
    Crt_FClose(file);
}

// FUNCTION: HGSIM 0x10077e34
void __cdecl Mercs_Load(void)
{
    CrtStream *file = Crt_FOpen((const char *)((uint8_t *)g_strMercsHudB), (const char *)((uint8_t *)g_strRbB));

    if (file == 0) {
        g_objectsRestore = 0;
        return;
    }
    g_objectsRestore = 1;
    Crt_FRead(((uint8_t *)g_hudPanelSaved), 4, 7, file);
    Crt_FRead(((uint8_t *)&g_restoreA), 4, 1, file);
    Crt_FRead(((uint8_t *)&g_restoreHudMap), 4, 1, file);
    Crt_FRead(((uint8_t *)&g_restoreModeRequest), 4, 1, file);
    Crt_FClose(file);
}

// FUNCTION: HGSIM 0x1007dd90
void __cdecl Title_Layout(void)
{
    int32_t i;
    PanelSlot *panel;
    ScreenRect *rect;
    void *data;
    int32_t sign, dx, dy, height;

    for (i = 0; i < 2; i++) {
        panel = PSLOT(i);
        rect = panel->pane;
        if (g_language == 0)
            panel->shape[2] = 0x4c;
        View_ScaleRect(((uint8_t *)&g_screen.rect), rect, rect);
        data = Cache_Load(panel->shape, (char *)FILE_EXT(FX_SHP), (uint32_t *)(0));
        if (data != 0)
            Rect_ScaleByEntry(rect, rect, (void *)data, 0);
        sign = i == 0 ? -1 : 1;
        dx = -rect->left;
        dy = (int32_t)((uint32_t)sign * (uint32_t)rect->top);
        rect->left = (int32_t)((uint32_t)rect->left + (uint32_t)dx);
        rect->top = (int32_t)((uint32_t)rect->top + (uint32_t)dy);
        rect->right = (int32_t)((uint32_t)rect->right + (uint32_t)dx);
        rect->bottom = (int32_t)((uint32_t)rect->bottom + (uint32_t)dy);
        Rect_ScalePoint(rect, &panel->pos, &panel->pos);
        if (Str_CompareNoCase((const char *)FILE_EXT(FX_FONT), (const char *)((uint8_t *)g_strFONT)) == 0)
            Str_Copy((char *)FILE_EXT(FX_FONT), (const char *)((uint8_t *)g_strFNT));
        Str_CopyN(panel->font, g_languageFonts.names[g_language][0], 8);
        data = Cache_Load(panel->font, (char *)FILE_EXT(FX_FONT), (uint32_t *)(0));
        if (data != 0) {
            height = Gfx_FontHeight((const uint8_t *)(data));
            panel->pos.y = (int32_t)(((int32_t)((uint32_t)rect->bottom - (uint32_t)rect->top + 1 - (uint32_t)height)) / 2);
            Name_Release((const uint32_t *)(void *)panel->font, (const char *)FILE_EXT(FX_FONT));
        }
    }
}

// FUNCTION: HGSIM 0x1007e29a
void __cdecl Text_DrawBox(char *name1, char *name2, const char *text, int32_t dx, int32_t dy)
{
    void *back = 0, *font;
    ScreenRect rect, centred;

    if (text == 0)
        return;
    if (name1[0] != 0)
        back = (Cache_Load(name1, (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));
    font = (Cache_Load(name2, (char *)FILE_EXT(FX_FONT), (uint32_t *)(0)));
    if (font == 0)
        return;
    rect.image = &g_screen.rect;
    Text_Measure(text, font, &rect);
    if (dx >= 0) {
        rect.left = (int32_t)((uint32_t)rect.left + (uint32_t)dx);
        rect.right = (int32_t)((uint32_t)rect.right + (uint32_t)dx);
    } else {
        centred = rect;
        View_CenterRect(((uint8_t *)&g_screen.rect), &centred, &centred);
        rect.left = centred.left;
        rect.right = centred.right;
    }
    if (dy >= 0) {
        rect.top = (int32_t)((uint32_t)rect.top + (uint32_t)dy);
        rect.bottom = (int32_t)((uint32_t)rect.bottom + (uint32_t)dy);
    } else {
        centred = rect;
        View_CenterRect(((uint8_t *)&g_screen.rect), &centred, &centred);
        rect.top = centred.top;
        rect.bottom = centred.bottom;
    }
    if (back != 0)
        Pane_TileShape(&rect, back, 0);
    Text_DrawWrapped(&rect, text, font);
}

// FUNCTION: HGSIM 0x1007e66c
void __cdecl SaveGame_Register(void)
{
    /* a WIN32_FIND_DATAA (0x140 bytes, as the original's frame), from the platform's folder listing (C runtime
     * replacement, files: no short name, so the long one is used) */
    uint8_t found[0x140];
    char *path = (char *)((uint8_t *)g_projDirectory);
    signed char drive = 0;
    uint32_t handle;

    Crt_SPrintf(path, (const char *)((uint8_t *)g_strFmtSSfl), (g_strKeating));
    handle = Plat_FileFindFirst(path, found);
    if (handle == 0xffffffffu) {
        drive = (signed char)Cd_FindDrive();
        if (drive == 0)
            return;
        Crt_SPrintf(path, (const char *)((uint8_t *)g_strFmtCFmtSSfl), (int)drive, (g_strKeatingB));
        handle = Plat_FileFindFirst(path, found);
        if (handle == 0xffffffffu)
            return;
    }
    do {
        if (found[0x130] == 0)
            ProjFile_FindEntry((const char *)found + 0x2c, 1);
        else
            ProjFile_FindEntry((const char *)found + 0x130, 1);
    } while (Plat_FileFindNext(handle, found) != 0);
    Plat_FileFindClose(handle);
    if (drive != 0)
        Crt_SPrintf(path, (const char *)((uint8_t *)g_strFmtCFmtS), (int)drive, (g_strKeatingC));
    else
        Crt_SPrintf(path, (const char *)((uint8_t *)g_strFmtS), (g_strKeatingD));
}

// FUNCTION: HGSIM 0x1007e7b6
void *__cdecl SaveGame_Open(const char *name)
{
    char file[0x100];
    char path[0x100];

    /* the original first tests the address 0x1017aeb0 itself for null (never true) */
    Str_Copy(file, name);
    Str_Cat(file, (const char *)((uint8_t *)g_strSfl));
    if (ProjFile_FindEntry(file, 0) == 0)
        return 0;
    Str_Copy(path, (const char *)((uint8_t *)g_projDirectory));
    Str_Cat(path, (const char *)((uint8_t *)g_strEmpty));
    Str_Cat(path, file);
    return File_LoadWhole(path, (void *)(0));
}
