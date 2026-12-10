/*
 * The shell's 3D engine (engine.h). It sets up the shell's own copy of the 3D library (lib3d.h), as 1.2's ShellMain did
 * through 0x10178e55.
 * Deviations:
 *   - the start first puts the copy's data back as at a load of hgshell.dll (Lib3d:ResetData): 1.2's DLL had them
 *     fresh at each load, and the port's shell can start again after a mission;
 *   - 1.2 made the library's code writable (VirtualProtect, for its self-modifying polygon fillers): the copy modifies
 *     no code and the fillers are replaced by the Vulkan renderer (lib3d_render.cpp), so that is left out;
 *   - the polygons' colours: the screen palette (ShellEngine_SetPalette), see engine.h.
 */
#include <cstdlib>
#include <cstring>

#include "engine.h"
#include "framework.h"
#include "gfx.h"
#include "lib3d.h"

extern "C" {
#include "../platform/picture.h"
}

/* hgvk's entry points (src/plugins/hgvk/hgvk.c, built into the program) */
extern "C" int RenderRefresh(void);
extern "C" int SetTexturePalette(int unused, const unsigned *palette);

/* 0x1025c794: the display's description the engine keeps (0x18 bytes, 0x10178de0) */
struct ShellEngineDisplay {
    int32_t width;       /* +0x00: the screen's width (0x102595b8) */
    int32_t height;      /* +0x04: its height (0x102595bc) */
    int32_t word08;      /* +0x08: 1 */
    int32_t colours;     /* +0x0c: 0x100 */
    int32_t word10;      /* +0x10: 1 */
    int32_t word14;      /* +0x14: 0 */
};

static ShellEngineDisplay *g_engineDisplay;     // 0x1025c794

/* FUNCTION: HGSHELL 0x10178de0: the display's description made (the screen's size, 1, 0x100 colours, 1, 0); 0 when
 * it cannot be */
static int ShellEngine_NewDisplay()
{
    g_engineDisplay = static_cast<ShellEngineDisplay *>(malloc(sizeof(ShellEngineDisplay)));
    if (g_engineDisplay == nullptr)
        return 0;
    g_engineDisplay->width = 640;   /* 0x102595b8 / 0x102595bc: the shell's 640 x 480 */
    g_engineDisplay->height = 480;
    g_engineDisplay->word08 = 1;
    g_engineDisplay->colours = 0x100;
    g_engineDisplay->word10 = 1;
    g_engineDisplay->word14 = 0;
    return 1;
}

/* FUNCTION: HGSHELL 0x10178ff3: the current camera's aspect (+0x44) from the display's size: height * 4/3 / width
 * (x87 there, float maths here: the same rounding for these whole numbers) */
static void ShellEngine_SetAspect(const ShellEngineDisplay *display)
{
    Lib3d::CurrentCamera()->aspect = (float)display->height * 1.3333334f / (float)display->width;
}

/*
 * FUNCTION: HGSHELL 0x10178e55: the display's description, the camera's aspect, the polygon buffers (0x400 KiB,
 * 3000 sort entries; 0x10049b26), the polygon limit 0xb54, the sky and ground off, no frame routine, the object
 * test, vertex projection, colour and polygon routines of the library's copy, colour 0xff and render flag 8
 */
int ShellEngine_Start()
{
    Lib3d::RenderOptions *options;

    Lib3d::ResetData();     /* the port's: see the top */
    if (!ShellEngine_NewDisplay())
        return 0;
    ShellEngine_SetAspect(g_engineDisplay);
    /* 1.2: the library's code made writable (VirtualProtect; error 0x4d when it failed): see the top */
    Lib3d::Poly_AllocBuffers(0x400, 3000);
    Lib3d::SetPolyLimit(0xb54);
    options = Lib3d::Options();
    options->skyOn = 0;             /* 0x10204604 */
    options->groundOn = 0;          /* 0x10204608 */
    options->horizonBand = 0;       /* 0x1020460c */
    options->skyColour = 0;         /* 0x10204610 */
    options->groundColour = 0;      /* 0x10204614 */
    options->frameDriver = nullptr;                             /* 0x1020463c */
    options->objectFilter = Lib3d::Camera_SphereVisible;        /* 0x10056c47 */
    options->vertexProject = Lib3d::Render_ProjectVertex;       /* 0x10047ee4 */
    options->polyEmit = Lib3d::Obj_ViewColour;                  /* 0x10039900 */
    options->polyDriver = Lib3d::Render_DriverPolygon;          /* 0x10042310 */
    Lib3d::SetColourWord(0xff);     /* 0x102041c4 */
    options->flags = options->flags | 8;    /* 0x102045f8 */
    return 1;
}

/* FUNCTION: HGSHELL 0x10178f9b: the polygon buffers and the display's description freed */
void ShellEngine_Stop()
{
    Lib3d::Poly_FreeBuffers();
    free(g_engineDisplay);
    g_engineDisplay = nullptr;
}

void *ShellEngine_Camera()
{
    return Lib3d::CurrentCamera();
}

void *ShellEngine_ScreenRect()
{
    return Lib3d::ScreenRect();
}

void *ShellEngine_RenderOptions()
{
    return Lib3d::Options();
}

void *ShellEngine_ScreenSizes()
{
    return Lib3d::ScreenSizes();
}

void ShellEngine_SetPalette(const uint32_t *colours)
{
    uint32_t *palette = Lib3d::Palette();
    int changed = 0;

    if (colours == nullptr)
        return;
    for (int i = 0; i < 0x100; i++) {
        uint32_t c = colours[i];    /* r | g << 8 | b << 16: to 0x00rrggbb */
        uint32_t colour = (c & 0xff) << 16 | (c & 0xff00) | (c >> 16 & 0xff);

        if (palette[i] != colour)
            changed = 1;
        palette[i] = colour;
    }
    /* the port's: hgvk converts a texture with the palette it had when first drawn; a changed palette drops them */
    if (changed)
        SetTexturePalette(0, palette);
}

void ShellEngine_RenderRefresh(ShellSurface *surface, const ShellRect *rect)
{
    if (surface != nullptr && surface->bits != nullptr)
        Pic_RenderView(surface->bits, surface->maxX + 1, surface->maxY + 1, rect->left, rect->top, rect->right + 1,
                       rect->bottom + 1);
    RenderRefresh();
}
