/*
 * The shell's 3D library copy (lib3d.h): the camera, the scene's sort, the polygons' clipping, projection, light and
 * colour, and the polygon routine, ported from 1.2 hgshell.dll.
 *
 * The bridge to the Vulkan renderer: 1.2's shell never set its 3D-card flag [0x102595c8], so its polygon routine
 * (0x10042310) gave flat and shaded polygons to its software fillers (0x1004b974, 0x1004c66b, through its 2D clipper
 * 0x10045f70), lines to its line drawer (0x10045d6b), and textured polygons to its texture submitters (0x10036099,
 * 0x10036285), which handed them, with the .XEL image and the screen palette, to the RASTER driver's Render
 * ([0x1027b650], i76draw.dll's software texture filler with the luma table), which placed them inside the 3D view's
 * box by the screen sizes record [0x1025c7a0] (+0x10 left, +0x14 top, +0x18 right, +0x1c bottom; the library projects
 * relative to the box). Here every one of them goes to the shell's own copy of hgvk's Render front end
 * (shell_render.h: ShellRender_Polygon, with i76draw's placement and clipping by that record), which hands them to the
 * Vulkan back end; the engine puts them into the menu picture (engine.h,
 * ShellEngine_RenderRefresh):
 *   - the textured ones exactly as 1.2's submitters handed them to the RASTER driver (mode 2 / 1: the .XEL texels
 *     through the screen palette [0x1025d420], the corners' light shifted up by 3, the light colour words);
 *   - the flat (kind 0) and shaded (kind 0x1000) ones as the same routine's 3D-card branches give them to Render
 *     (mode 0xf: each corner the palette colour of its colour index, times the light colour words), where the
 *     software fillers wrote those colour indices into the 8-bit picture; a shaded corner's index (light + row) past
 *     the 256 colours is held at the last (1.2's 3D-card branch read past the palette);
 *   - the kind 0x4000 ones as 1.2 (mode 0xf, the light from the corner's light), their corners given the palette
 *     colour of the polygon's colour index (the RASTER driver took it from the texture argument, +4, which the
 *     front end does not read for mode 0xf);
 *   - the lines (kind 0xa000: the picked part) placed and clipped as 1.2's line drawer did (0x10045d6b -> 0x1017ed1d,
 *     gfx.h Gfx_LineRun) by the drawing surface record [0x1025c7c0], each pixel of 1.2's run then drawn by the Vulkan
 *     renderer as a point in the palette colour of its index (ShellRender_Run), in painter's order as 1.2 wrote it
 *     over the picture;
 *   - single points and two-corner polygons, which 1.2 wrote into its 8-bit picture (0x1017eb6c / 0x1017ed1d, placed
 *     by the drawing surface record [0x1025c7c0]: +4 left, +8 top), as points / lines of the palette colour of their
 *     colour index placed the same way (ShellRender_Pixels);
 *   - kind 0x3000 (the software renderer's debug text, 0x100416f0) draws nothing.
 * The luma table (FOG.TBL, [0x1027b6a0]), which 1.2 loaded (0x10035fff) and handed to the renderer's SetLumaTable
 * ([0x1027b644]), is not loaded: the Vulkan renderer does not use it.
 */
#include <cmath>
#include <cstdlib>
#include <cstring>

#include "diag3d.h"
#include "gfx.h"
#include "lib3d_internal.h"
#include "rescache.h"
#include "shell_render.h"

/* the shell's renderer front end (shell_render.h); the port's: each call counted for the 3D diagnostics (diag3d.h) */
#define ShellRender_Polygon(...) (Diag3d_RenderCall(), ShellRender_Polygon(__VA_ARGS__))
#define ShellRender_Pixels(...) (Diag3d_RenderCall(), ShellRender_Pixels(__VA_ARGS__))
#define ShellRender_Run(...) (Diag3d_RenderCall(), ShellRender_Run(__VA_ARGS__))

namespace Lib3d {

Lib3dData g_l3d;

/* the renderer's polygon modes used here (1.2's RASTER numbering, src/sim/render/render_modes.h) */
enum {
    MODE_TEX_SMOOTH_CLAMP = 1,
    MODE_TEX_SMOOTH_WRAP = 2,
    MODE_COLOUR_SMOOTH = 0xf,
    MODE_LINES_FLAT = 0x12,
    MODE_POINTS = 0x14
};


/* ---------------------------------------------------------------- the copy's data */

/* The copy's data as at a load of hgshell.dll (its data section's values): the shell's start sets them (the engine,
   0x10178e55), as 1.2's DLL had them fresh when it was loaded. */
void ResetData()
{
    static const float kIdentity[12] = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};

    memset(&g_l3d, 0, sizeof(g_l3d));
    /* the main camera 0x10204500: fov 1, light (1000, 10000, -1000) on at level 0x48, clip 0..319 x 0..199, near 64,
       far 150000 */
    g_l3d.mainCamera.fov = 1.0f;
    g_l3d.mainCamera.light[0] = 1000.0f;
    g_l3d.mainCamera.light[1] = 10000.0f;
    g_l3d.mainCamera.light[2] = -1000.0f;
    g_l3d.mainCamera.lightOn = 1;
    g_l3d.mainCamera.ambient = 0x48;
    g_l3d.mainCamera.clipRight = 0x13f;
    g_l3d.mainCamera.clipBottom = 0xc7;
    g_l3d.mainCamera.nearRange = 64.0f;
    g_l3d.mainCamera.farPlane = 150000.0f;
    g_l3d.camera = &g_l3d.mainCamera;
    /* the render options 0x102045e8 */
    g_l3d.options.hazeOn = 1;
    g_l3d.options.word08 = 1;
    g_l3d.options.submitOn = 1;
    g_l3d.options.flags = 1;
    g_l3d.options.linesDrawn = 1;
    g_l3d.options.pointsDrawn = 1;
    g_l3d.options.skyOn = 1;
    g_l3d.options.groundOn = 1;
    g_l3d.options.horizonBand = 1;
    g_l3d.options.skyColour = 0xc0;
    g_l3d.options.groundColour = 0xdf;
    g_l3d.options.skyClear = 1;
    g_l3d.options.lightFalloff = 0x186a0;
    g_l3d.options.word48 = 0x10000;
    /* the light words 0x1020438c .. 0x102043b4 */
    g_l3d.lightScale = 0x80;
    g_l3d.viewLight[0] = 1.0f;
    g_l3d.fogDensity = 1.0f;
    g_l3d.fogStart = 1.0f;
    g_l3d.fogFactor = 255.0f;
    g_l3d.lightsOn = 1;
    g_l3d.lightShade = 1;
    g_l3d.lightColour[0] = 0xff;
    g_l3d.lightColour[1] = 0xff;
    g_l3d.lightColour[2] = 0xff;
    g_l3d.nodeShade = 0x64;
    g_l3d.effectMode = 1;
    g_l3d.sortArenaBytes = 0x400;
    g_l3d.polyPlainEdges = 1;
    memcpy(g_l3d.identityMatrix, kIdentity, sizeof(kIdentity));
    g_l3d.textureTableState = -2;
    g_l3d.nameLimit = 0x100;
    g_l3d.testTextureRock = 0x1ff;
    g_l3d.testTextureSand = 0x1ff;
    g_l3d.wtbScale[0] = 1.0f;
    g_l3d.wtbScale[1] = 1.0f;
    g_l3d.wtbScale[2] = 1.0f;
}

Camera *MainCamera()
{
    return &g_l3d.mainCamera;
}

Camera *CurrentCamera()
{
    return g_l3d.camera;
}

RenderOptions *Options()
{
    return &g_l3d.options;
}

void *ScreenSizes()
{
    return g_l3d.screenSizes;
}

void *ScreenRect()
{
    return &g_l3d.screenRect;
}

uint32_t *Palette()
{
    return g_l3d.palette;
}

void SetPolyLimit(int32_t limit)
{
    g_l3d.polyLimit = limit;
}

void SetColourWord(uint32_t value)
{
    g_l3d.colourWord84 = value;
}

/* FUNCTION: HGSHELL 0x10178fee: the shell's error report for the library: empty in 1.2 */
void Error_10178fee(int code, const char *text)
{
    (void)code;
    (void)text;
}

/* FUNCTION: HGSHELL 0x10178fe9: called with a model before it is freed: empty in 1.2 */
void Hook_10178fe9(void *object)
{
    (void)object;
}

/* ---------------------------------------------------------------- the camera */

/* FUNCTION: HGSHELL 0x10056736: the camera's viewport from its clip rectangle, field of view and aspect: centre,
 * half sizes, the side planes' divisors, the near range, the projection scales and the LOD scale */
void Camera_Viewport(void *camera)
{
    Camera *c = static_cast<Camera *>(camera);
    float fov = c->fov;
    float aspect = c->aspect;
    int32_t halfW, halfH, i1, i2;
    float scaleX, scaleY, g;

    c->centreX = (int32_t)((uint32_t)c->clipLeft + (uint32_t)c->clipRight + 1u) >> 1;
    c->centreY = (int32_t)((uint32_t)c->clipTop + (uint32_t)c->clipBottom + 1u) >> 1;
    halfW = (int32_t)((uint32_t)c->clipRight - (uint32_t)c->clipLeft + 1u) >> 1;
    if (halfW <= 1)
        halfW = 1;
    c->halfW = halfW;
    halfH = (int32_t)((uint32_t)c->clipBottom - (uint32_t)c->clipTop + 1u) >> 1;
    if (halfH <= 1)
        halfH = 1;
    c->halfH = halfH;
    if (fov > 16.0f)
        fov = 16.0f;
    if (!(fov >= 0.5f))
        fov = 0.5f;
    i1 = Ftol((double)fov * 16.0);
    g = (float)((double)fov * (double)aspect * (double)halfW / (double)halfH);
    c->fovY = g;
    i2 = Ftol((double)g * 16.0);
    if (i1 > 0x31f)
        i1 = 0x31f;
    if (i2 > 0x31f)
        i2 = 0x31f;
    c->sideX = (float)((double)fov * (double)g_l3d.fovSin[i1] + (double)g_l3d.fovCos[i1]);
    c->sideY = (float)((double)g * (double)g_l3d.fovSin[i2] + (double)g_l3d.fovCos[i2]);
    scaleX = (float)((double)halfW * (double)fov * (double)aspect);
    scaleY = (float)((double)halfW * (double)fov);
    c->nearRange = (float)((double)halfW * 0.5 + 1.0);
    c->projScaleX = scaleY;
    c->projScaleY = scaleX;
    if (g_l3d.effectMode <= 0)
        g_l3d.effectMode = 1;
    c->lodScale = (float)((double)scaleY / ((double)g_l3d.effectMode * 160.0));
}

/* FUNCTION: HGSHELL 0x1005698e: the camera's view matrix and place from its angles and place */
void Camera_BuildMatrix(void *camera)
{
    Camera *cam = static_cast<Camera *>(camera);
    float block[12];

    Mat_FromAngles(block, cam->rot[1], cam->rot[0], cam->rot[2], BitsOf(cam->x), BitsOf(cam->y), BitsOf(cam->z));
    Mat3_Transpose(reinterpret_cast<const uint32_t *>(block), reinterpret_cast<uint32_t *>(cam->matrix));
    cam->viewPos[0] = BitsOf(block[9]);
    cam->viewPos[1] = BitsOf(block[10]);
    cam->viewPos[2] = BitsOf(block[11]);
}

/* FUNCTION: HGSHELL 0x1003b396: the light's direction (float bits) and whether it is a direction only */
static void Light_SetPosition(uint32_t x, uint32_t y, uint32_t z, uint32_t direction)
{
    g_l3d.rotVector[1] = x;
    g_l3d.rotVector[2] = y;
    g_l3d.rotVector[0] = z;
    g_l3d.rotNoTranslate = direction;
}

/* FUNCTION: HGSHELL 0x1003b3bd */
static void Light_SetLevelValue(uint32_t level)
{
    g_l3d.lightLevel = level;
}

/* FUNCTION: HGSHELL 0x100563c0: the camera made current: its light, the view projection from it, the fog factor */
void Camera_MakeCurrent(void *camera)
{
    ViewProjection &vp = g_l3d.viewProj;
    Camera *cam;
    float factor;

    g_l3d.camera = static_cast<Camera *>(camera);
    cam = g_l3d.camera;
    Light_SetLevelValue((uint32_t)(int32_t)cam->ambient);
    vp.scaleX = cam->projScaleX;
    vp.scaleY = cam->projScaleY;
    for (int i = 0; i < 9; i++)
        vp.matrix[i] = cam->matrix[i];
    for (int i = 0; i < 3; i++) {
        vp.projRow2[i] = vp.matrix[6 + i];
        vp.clipRow2[i] = vp.projRow2[i];
    }
    vp.pos[1] = FloatOf(cam->viewPos[0]);
    vp.pos[0] = FloatOf(cam->viewPos[1]);
    vp.pos[2] = FloatOf(cam->viewPos[2]);
    Light_SetPosition(BitsOf(cam->light[0]), BitsOf(cam->light[1]), BitsOf(cam->light[2]),
                      (uint32_t)(int32_t)(int16_t)cam->lightOn);
    vp.nearZ = cam->nearRange;
    vp.clipLeft = cam->clipLeft;
    vp.farZ = cam->farPlane;
    vp.clipTop = cam->clipTop;
    vp.clipRight = cam->clipRight;
    vp.clipBottom = cam->clipBottom;
    g_l3d.viewDepthScale = (float)(((double)vp.farZ - (double)vp.nearZ) / 2.0);
    vp.word3c = cam->halfW;
    vp.word38 = cam->halfH;
    vp.centreX = cam->centreX;
    vp.centreY = cam->centreY;
    for (int i = 0; i < 3; i++) {
        vp.projRows[i] = (float)((double)vp.scaleX * (double)vp.matrix[i]);
        vp.clipRows[i] = vp.projRows[i];
        vp.projRows[3 + i] = (float)((double)vp.scaleY * (double)vp.matrix[3 + i]);
        vp.clipRows[3 + i] = vp.projRows[3 + i];
    }
    g_l3d.fogFactor = 1.0f;
    if (g_l3d.fogDensity < 0.0f || g_l3d.fogDensity > 0.0f) {
        if (cam->y > 0.0f) {
            if (g_l3d.fogDensity > 0.0f)
                factor = (float)((double)g_l3d.fogDensity / (double)cam->y);
            else
                factor = (float)(-(double)g_l3d.fogDensity * (double)cam->y);
            if (!(factor >= g_l3d.fogFloor))
                g_l3d.fogFactor = g_l3d.fogFloor;
            else if (factor < 1.0f)
                g_l3d.fogFactor = factor;
        } else if (g_l3d.fogDensity < 0.0f) {
            g_l3d.fogFactor = g_l3d.fogFloor;
        }
    }
    g_l3d.fogFactor = (float)((double)g_l3d.fogFactor * 255.0);
}

/*
 * FUNCTION: HGSHELL 0x10056a99: the world point x, y, z made a screen point (x, y; y from the clip rectangle's
 * bottom) and its depth (z); 1 when it is in front and inside the clip rectangle
 */
int View_TransformPoint(float *x, float *y, float *z)
{
    const ViewProjection &vp = g_l3d.viewProj;
    float dx = (float)((double)*x - (double)vp.pos[1]);
    float dy = (float)((double)*y - (double)vp.pos[0]);
    float dz = (float)((double)*z - (double)vp.pos[2]);
    float vx, vy, depth;
    int behind;
    int32_t sx, sy;
    uint32_t top;

    vx = (float)(((double)dx * (double)vp.projRows[0] + (double)dy * (double)vp.projRows[1]) +
                 (double)dz * (double)vp.projRows[2]);
    vy = (float)(((double)dx * (double)vp.projRows[3] + (double)dy * (double)vp.projRows[4]) +
                 (double)dz * (double)vp.projRows[5]);
    depth = (float)(((double)dx * (double)vp.projRow2[0] + (double)dy * (double)vp.projRow2[1]) +
                    (double)dz * (double)vp.projRow2[2]);
    *z = depth;
    if (!(depth > vp.nearZ)) {
        behind = 1;
        if ((BitsOf(depth) & 0x80000000u) != 0)
            depth = -depth;
        else if (!(std::fabs((double)depth) >= (double)1e-07f))
            depth = 1.0f;
    } else {
        behind = 0;
    }
    sx = (int32_t)((uint32_t)Ftol((double)vx / (double)depth) + (uint32_t)vp.centreX);
    top = (uint32_t)vp.clipBottom - (uint32_t)vp.clipTop;
    sy = (int32_t)(top - ((uint32_t)Ftol((double)vy / (double)depth) + (uint32_t)vp.centreY));
    *x = (float)sx;
    *y = (float)sy;
    if (behind)
        return 0;
    return sx >= vp.clipLeft && sx <= vp.clipRight && sy >= vp.clipTop && sy <= vp.clipBottom;
}

/* FUNCTION: HGSHELL 0x100570f0: whether the vector is within range */
static int InRange(float x, float y, float z, float range)
{
    return (double)z * z + (double)y * y + (double)x * x <= (double)range * range;
}

/*
 * FUNCTION: HGSHELL 0x10056c47: whether the model's sphere is out of the current camera's view: 0 in view, else the
 * plane it is behind (1 the own-mark test, 4 near, 5 far, 6 the sides, 7 top / bottom). The shell's copy: its far
 * test is the call 0x100570f0 and it has the sim's own-mark test only by its word [0x102595e8], never set.
 */
int Camera_SphereVisible(ModelObject *object)
{
    const ViewProjection &vp = g_l3d.viewProj;
    const Camera *cam = g_l3d.camera;
    float r, dx, dy, dz, depth, u, w;

    if (g_l3d.ownMarkOn != 0 && (object->flags2 & 0xf0) == 0xa0)
        return 1;
    r = object->radius;
    if (object->name[0] == 'W')
        r = (float)((double)r * 2.0);
    dx = (float)((double)object->centre[0] - (double)vp.pos[1]);
    dy = (float)((double)object->centre[1] - (double)vp.pos[0]);
    dz = (float)((double)object->centre[2] - (double)vp.pos[2]);
    if (!InRange(dx, dy, dz, (float)((double)cam->farPlane + (double)r)))
        return 5;
    depth = (float)((double)dz * (double)vp.matrix[8] + (double)dy * (double)vp.matrix[7] +
                    (double)dx * (double)vp.matrix[6]);
    g_l3d.objectDepth = depth;
    if (!((double)depth + (double)r >= (double)vp.nearZ))
        return 4;
    if ((double)depth - (double)r > (double)vp.farZ)
        return 5;
    u = (float)((double)dz * (double)vp.matrix[2] + (double)dy * (double)vp.matrix[1] + (double)dx * (double)vp.matrix[0]);
    if ((BitsOf(u) & 0x80000000u) == 0)
        w = (float)((-(double)depth + (double)cam->fov * (double)u) / (double)cam->sideX);
    else
        w = (float)((-(double)depth + -(double)u * (double)cam->fov) / (double)cam->sideX);
    if (!((double)w <= (double)r))
        return 6;
    u = (float)((double)dz * (double)vp.matrix[5] + (double)dy * (double)vp.matrix[4] + (double)dx * (double)vp.matrix[3]);
    if ((BitsOf(u) & 0x80000000u) == 0)
        w = (float)((-(double)depth + (double)cam->fovY * (double)u) / (double)cam->sideY);
    else
        w = (float)((-(double)depth + -(double)u * (double)cam->fovY) / (double)cam->sideY);
    return (double)w <= (double)r ? 0 : 7;
}

/* ---------------------------------------------------------------- the polygon buffers */

/*
 * FUNCTION: HGSHELL 0x10049b26: the polygon arena (arenaKiB KiB: kept polygons up from its bottom, projected vertices
 * down from its top) and the sort list (sortEntries entries, room for twice as many), zeroed; the trigonometry and
 * field-of-view tables. An allocation failure goes to the shell's empty error routine (0x10178fee).
 */
void Poly_AllocBuffers(int arenaKiB, int sortEntries)
{
    size_t size;

    g_l3d.sortCapacity = (uint32_t)sortEntries;
    g_l3d.sortArenaBytes = (uint32_t)arenaKiB << 10;
    size = (size_t)g_l3d.sortArenaBytes + (size_t)sortEntries * 2 * sizeof(SortEntry);
    g_l3d.sortBuffer = static_cast<uint8_t *>(calloc(size, 1));     /* 0x10039455 */
    if (g_l3d.sortBuffer == nullptr)
        Error_10178fee(0x18, nullptr);      /* empty in 1.2; 1.2 then clears through the null buffer, as here */
    memset(g_l3d.sortBuffer, 0, size);
    g_l3d.sortBase = g_l3d.sortBuffer;
    g_l3d.sortListStart = reinterpret_cast<SortEntry *>(g_l3d.sortBuffer + g_l3d.sortArenaBytes);
    g_l3d.sortListEnd = g_l3d.sortListStart + g_l3d.sortCapacity;
    g_l3d.sortNext = g_l3d.sortBase;
    g_l3d.sortTop = g_l3d.sortBase + g_l3d.sortArenaBytes - 0x30;
    Trig_InitTables();
    Math_BuildFovTables();
}

/* FUNCTION: HGSHELL 0x10049b00 */
void Poly_FreeBuffers()
{
    if (g_l3d.sortBuffer != nullptr) {
        free(g_l3d.sortBuffer);     /* 0x1003949b */
        g_l3d.sortBuffer = nullptr;
    }
}

/* FUNCTION: HGSHELL 0x10049beb: the arena emptied */
static void Scene_ResetSort()
{
    g_l3d.sortNext = g_l3d.sortBase;
    g_l3d.sortTop = g_l3d.sortBase + g_l3d.sortArenaBytes - 0x30;
}

/* FUNCTION: HGSHELL 0x10049c53: a kept polygon's record from the arena's bottom (projection stops near the top) */
static DrawRecord *Scene_SortAlloc()
{
    uint8_t *old = g_l3d.sortNext;

    g_l3d.sortNext = old + sizeof(DrawRecord);
    if (g_l3d.sortTop <= old + 0xd8)
        g_l3d.projOk = 0;
    return reinterpret_cast<DrawRecord *>(old);
}

/* FUNCTION: HGSHELL 0x10049c0f: a projected vertex from the arena's top, its flags cleared */
static ProjVertex *Poly_PopBlock()
{
    ProjVertex *top;

    g_l3d.sortTop -= 0x40;
    top = reinterpret_cast<ProjVertex *>(g_l3d.sortTop);
    top->flags = 0;
    if (g_l3d.sortTop - 200 <= g_l3d.sortNext)
        g_l3d.projOk = 0;
    return top;
}

/* ---------------------------------------------------------------- the scene */

/* FUNCTION: HGSHELL 0x10046840: the sort entries first..last ordered by depth, farthest first */
static void Scene_SortByDepth(SortEntry *first, SortEntry *last)
{
    SortEntry *i, *j;
    float pivot;
    SortEntry t;

    if (!(last > first))
        return;
    i = first;
    j = last + 1;
    pivot = first->depth;
    for (;;) {
        do {
            i++;
        } while (i <= last && i->depth > pivot);
        do {
            j--;
        } while (j >= first && !(j->depth >= pivot));
        if (!(i < j))
            break;
        t = *i;
        *i = *j;
        *j = t;
    }
    t = *first;
    *first = *j;
    *j = t;
    if (first < j - 1)
        Scene_SortByDepth(first, j - 1);
    if (j + 1 < last)
        Scene_SortByDepth(j + 1, last);
}

/* the model offered to the object test and drawn when in view (0x10046c53's and 0x10046b65's common steps); 1 when
   drawing has to stop */
static int Offer(ModelObject *object)
{
    int result;

    g_l3d.objectCount += 1;
    result = g_l3d.options.objectFilter(object);
    Diag3d_Tested(result);     /* the port's: diag3d.h */
    if (result != 0)
        return 0;
    g_l3d.objectsDrawn += 1;
    Model_PickLod(object, g_l3d.objectDepth);
    return g_l3d.projOk == 0 || g_l3d.polyDrawn >= g_l3d.polyLimit;
}

/* FUNCTION: HGSHELL 0x10046b65: the model (unless hidden) and its owner's children's models offered; 1 when drawing
 * has to stop */
static int Scene_OfferTree(ModelObject *object)
{
    int ret = 0;
    HgNode *node;

    if (object == nullptr)
        return 0;
    if ((object->flags & 0x1000) == 0 && Offer(object))
        ret = 1;
    node = object->owner;
    if (node != nullptr && node->firstChild != nullptr) {
        for (HgNode *c = node->firstChild; c != nullptr; c = c->next)
            if (Scene_OfferTree(c->object) != 0)
                return 1;
    }
    return ret;
}

/* FUNCTION: HGSHELL 0x10046c53: the model offered, then its owner's children's models (0x10046b65); 1 when drawing
 * has to stop. The shell's copy has none of the 1.2 sim's own-gear branch. */
static int Scene_OfferObject(ModelObject *object)
{
    HgNode *node;
    int ret;

    if (object == nullptr)
        return 0;
    node = object->owner;
    ret = Offer(object);
    if (node != nullptr && node->firstChild != nullptr) {
        for (HgNode *c = node->firstChild; c != nullptr; c = c->next)
            if (Scene_OfferTree(c->object) != 0)
                return 1;
    }
    return ret;
}

static void Render_SubmitPolygon(DrawRecord *rec);

/* the kept polygons sorted by depth and drawn */
static void DrawAll()
{
    Diag3d_Kept(g_l3d.polyCount);     /* the port's: diag3d.h */
    if (g_l3d.polyCount > 1)
        Scene_SortByDepth(g_l3d.sortListStart, g_l3d.sortListStart + g_l3d.polyCount - 1);
    for (int i = 0; i < g_l3d.polyCount; i++)
        Render_SubmitPolygon(g_l3d.sortListStart[i].record);
}

/* FUNCTION: HGSHELL 0x10046f62: the models of a list record (+0x20 the first, then each one's +0x20; nothing when
 * its +8 is empty or the same as its +4) offered, sorted and drawn at once */
void Scene_DeferList(ModelObject *list)
{
    Scene_ResetSort();
    if (list == nullptr || list->cellNext == nullptr || list->cellNext == list->cellPrev)
        return;
    g_l3d.polyCount = 0;
    g_l3d.polyDrawn = 0;
    g_l3d.projOk = 1;
    g_l3d.sortEntry = g_l3d.sortListStart;
    for (ModelObject *object = list->list2Next; object != nullptr; object = object->list2Next)
        if (Scene_OfferObject(object) != 0)
            break;
    DrawAll();
}

/* FUNCTION: HGSHELL 0x100472ca: the tree's models (not of kind 0x20, not hidden, in view) projected and kept */
static void Scene_CollectTree(HgNode *node)
{
    ModelObject *object;

    if (node == nullptr || g_l3d.projOk == 0 || g_l3d.polyDrawn >= g_l3d.polyLimit)
        return;
    object = node->object;
    if (object != nullptr && (object->flags2 & 0xf0) != 0x20) {
        g_l3d.objectCount += 1;
        if ((object->flags & 0x1000) != 0) {
            Diag3d_Hidden();     /* the port's: diag3d.h */
        } else {
            int result = g_l3d.options.objectFilter(object);

            Diag3d_Tested(result);
            if (result == 0) {
                g_l3d.objectsDrawn += 1;
                Model_PickLod(object, g_l3d.objectDepth);
            }
        }
    }
    for (HgNode *child = node->firstChild; child != nullptr; child = child->next)
        Scene_CollectTree(child);
}

/*
 * FUNCTION: HGSHELL 0x10047189: the tree from node drawn. With the 3D-card flag clear (always in the shell): its
 * models projected and kept, sorted and drawn at once; with it set (never in the shell), kept after the polygons kept
 * before for a later pass, as the sim's 0x100a512a.
 */
void Scene_DeferTreeAt(HgNode *node)
{
    if (g_l3d.threeD == 0) {
        Scene_ResetSort();
        g_l3d.polyCount = 0;
        g_l3d.polyDrawn = 0;
        g_l3d.projOk = 1;
        g_l3d.sortEntry = g_l3d.sortListStart;
        Scene_CollectTree(node);
        DrawAll();
    } else {
        int32_t first = g_l3d.sortedCount;

        g_l3d.sortedSecond = 0;
        g_l3d.polyCount = 0;
        g_l3d.polyDrawn = 0;
        g_l3d.sortEntry = g_l3d.sortListStart + first;
        Scene_CollectTree(node);
        if (g_l3d.polyCount > 1)
            Scene_SortByDepth(g_l3d.sortListStart + first, g_l3d.sortListStart + first + g_l3d.polyCount - 1);
        g_l3d.sortedSecond = g_l3d.polyCount;
        g_l3d.sortedCount = g_l3d.sortedCount + g_l3d.polyCount;
    }
}

/* ---------------------------------------------------------------- the polygons */

/*
 * FUNCTION: HGSHELL 0x10046650: the model drawn: its block for the depth range (the first whose range times the
 * camera's LOD scale passes it, less one), its world places made again when stale, its vertices' projections
 * cleared, the light moved into its owner's frame, each polygon drawn (0x100481f0) while projection goes on
 */
void Model_PickLod(ModelObject *object, float range)
{
    MeshBlock *e, *lod = nullptr, *prev = nullptr;
    SceneVertex *verts;
    ModelPoly *poly;
    int32_t n;

    if (object == nullptr)
        return;
    e = object->firstBlock;
    if (e == nullptr)
        return;
    if (!(e->range != 0.0f)) {
        lod = e;
    } else {
        for (prev = e; e != nullptr; e = e->next) {
            if ((double)g_l3d.camera->lodScale * (double)e->range > (double)range) {
                lod = prev;
                break;
            }
            prev = e;
        }
    }
    if (lod == nullptr)
        lod = prev;
    if (lod == nullptr)
        return;
    object->block = lod;
    verts = MeshVerts(lod);
    if (object->stamp != lod->stamp)    /* as 1.2: no test for a missing owner */
        Node_TransformMesh(object);
    for (n = 0; n < lod->vertexCount; n++) {
        verts[n].proj = nullptr;
        verts[n].clip = (uint8_t)(verts[n].clip & 0xfb);
    }
    if (object->owner != nullptr)
        Light_Transform(object->owner->world);
    else
        Light_Transform(g_l3d.identityMatrix);
    poly = MeshPolys(lod);
    g_l3d.objectDepthMode = object->flags & 0x10f;
    g_l3d.drawObjectWord = object->at0b0;
    for (n = lod->polyCount; n-- != 0; poly++) {
        Render_DrawPolygon(poly, verts);
        if (g_l3d.projOk == 0)
            break;
    }
    g_l3d.drawObjectWord = 0;
    object->at0b0 = 0;
}

/* FUNCTION: HGSHELL 0x10047830: the scene vertex's projected vertex (made from the arena, with the texture
 * coordinates screen when given; the one made this frame when not) */
static ProjVertex *Render_TakeVertex(SceneVertex *s, const uint32_t *screen)
{
    ProjVertex *v;

    if (screen == nullptr && s->proj != nullptr)
        return s->proj;
    v = Poly_PopBlock();
    s->proj = v;
    memcpy(v->cam, s->cam, sizeof(v->cam));
    memcpy(v->local, s->local, sizeof(v->local));
    if (screen != nullptr) {
        v->uv[0] = screen[0];
        v->uv[1] = screen[1];
    } else {
        v->uv[0] = s->uv[0];
        v->uv[1] = s->uv[1];
    }
    memcpy(v->normal, s->normal, sizeof(v->normal));
    v->height = s->world[1];
    return v;
}

/* the fields the edge clipper interpolates */
struct EdgeEnd {
    float x, y, z, a, b, f, c, d, e;
};

static void LoadEnd(EdgeEnd *v, const ProjVertex *p)
{
    float a, b;

    memcpy(&a, &p->uv[0], 4);
    memcpy(&b, &p->uv[1], 4);
    v->x = p->cam[0];
    v->y = p->cam[1];
    v->z = p->cam[2];
    v->a = a;
    v->b = b;
    v->c = p->normal[0];
    v->d = p->normal[1];
    v->e = p->normal[2];
    v->f = p->height;
}

/* (to - from) * t / d + from */
static float LerpDiv(float from, float to, float t, float d)
{
    return (float)(((double)to - (double)from) * (double)t / (double)d + (double)from);
}

/* FUNCTION: HGSHELL 0x10047958: a new projected vertex where the edge a - b meets the near plane */
static ProjVertex *Render_ClipEdgeNear(SceneVertex *a, const uint32_t *screenA, SceneVertex *b, const uint32_t *screenB)
{
    EdgeEnd p, q;
    ProjVertex *r;

    LoadEnd(&p, Render_TakeVertex(a, screenA));
    LoadEnd(&q, Render_TakeVertex(b, screenB));
    if (!(q.z > p.z)) {
        double dd = (double)p.z - (double)q.z;
        float d = (float)dd;

        if (std::fabs(dd) >= (double)1e-07f) {
            float t = (float)((double)g_l3d.viewProj.nearZ - (double)q.z);

            p.x = LerpDiv(q.x, p.x, t, d);
            p.y = LerpDiv(q.y, p.y, t, d);
            p.a = LerpDiv(q.a, p.a, t, d);
            p.b = LerpDiv(q.b, p.b, t, d);
            p.f = LerpDiv(q.f, p.f, t, d);
            p.c = LerpDiv(q.c, p.c, t, d);
            p.d = LerpDiv(q.d, p.d, t, d);
            p.e = LerpDiv(q.e, p.e, t, d);
        }
    } else {
        double dd = (double)q.z - (double)p.z;
        float d = (float)dd;

        if (std::fabs(dd) >= (double)1e-07f) {
            float t = (float)((double)g_l3d.viewProj.nearZ - (double)p.z);

            p.x = LerpDiv(p.x, q.x, t, d);
            p.y = LerpDiv(p.y, q.y, t, d);
            p.f = LerpDiv(p.f, q.f, t, d);
            p.a = LerpDiv(p.a, q.a, t, d);
            p.b = LerpDiv(p.b, q.b, t, d);
            p.c = LerpDiv(p.c, q.c, t, d);
            p.d = LerpDiv(p.d, q.d, t, d);
            p.e = LerpDiv(p.e, q.e, t, d);
        }
    }
    r = Poly_PopBlock();
    r->cam[0] = p.x;
    r->cam[1] = p.y;
    r->cam[2] = g_l3d.viewProj.nearZ;
    r->uv[0] = BitsOf(p.a);
    r->uv[1] = BitsOf(p.b);
    r->normal[0] = p.c;
    r->normal[1] = p.d;
    r->normal[2] = p.e;
    r->height = p.f;
    return r;
}

/*
 * FUNCTION: HGSHELL 0x10047ee4: the vertex projected (once a frame: its screen place, whole pixels, and its clip
 * bits), its clip bits ORed and ANDed into the polygon's, and the vertex added to the polygon's list (projection
 * stops when the list is full)
 */
void *Render_ProjectVertex(ProjVertex *p)
{
    uint8_t clip = 0;

    if ((p->flags & 1) == 0) {
        float scale = 1.0f / p->cam[2];
        int32_t x = (int32_t)((uint32_t)Ftol((double)p->cam[0] * (double)scale) + (uint32_t)g_l3d.viewProj.centreX);
        int32_t y;

        p->screenX = x;
        if (x > g_l3d.viewProj.clipRight)
            clip |= 2;
        if (x < g_l3d.viewProj.clipLeft)
            clip |= 1;
        y = (int32_t)((uint32_t)g_l3d.viewProj.centreY - (uint32_t)Ftol((double)p->cam[1] * (double)scale));
        p->screenY = y;
        if (y > g_l3d.viewProj.clipBottom)
            clip |= 8;
        if (y < g_l3d.viewProj.clipTop)
            clip |= 4;
        p->clip = clip;
        p->flags |= 1;
        g_l3d.vertexProjCount++;
    } else {
        clip = p->clip;
    }
    g_l3d.projClipOr |= clip;
    g_l3d.projClipAnd &= clip;
    if (g_l3d.projCount >= 0xff) {
        g_l3d.projOk = 0;
    } else {
        g_l3d.projList[g_l3d.projCount] = p;
        g_l3d.projCount++;
    }
    return p;
}

/* FUNCTION: HGSHELL 0x100480ac: how much the surface at p with normal d faces the light (-0x7f .. 0x7f; 0x7f when
 * the light is at p) */
static int Render_PlaneTest(float px, float py, float pz, float dx, float dy, float dz)
{
    float value;
    int16_t v;

    if (g_l3d.rotNoTranslate != 0) {
        value = (float)((double)dx * FloatOf(g_l3d.rotVector[1]) + (double)dy * FloatOf(g_l3d.rotVector[2]) +
                        (double)dz * FloatOf(g_l3d.rotVector[0]));
    } else {
        float ex = (float)((double)FloatOf(g_l3d.rotVector[1]) - px);
        float ey = (float)((double)FloatOf(g_l3d.rotVector[2]) - py);
        float ez = (float)((double)FloatOf(g_l3d.rotVector[0]) - pz);
        float dot;

        if (!(std::fabs(ex) >= 1e-07f) && !(std::fabs(ey) >= 1e-07f) && !(std::fabs(ez) >= 1e-07f))
            return 0x7f;
        dot = (float)((double)dx * ex + (double)dy * ey + (double)dz * ez);
        value = (float)((double)dot / Vec_Length(ex, ey, ez));
    }
    v = (int16_t)Ftol((double)value * 128.0);
    if (v < -0x7f)
        v = -0x7f;
    else if (v > 0x7f)
        v = 0x7f;
    return v;
}

/* FUNCTION: HGSHELL 0x10048034: Render_PlaneTest at the polygon's first corner with its normal */
static int Poly_FacesCamera(ModelPoly *poly, SceneVertex *verts)
{
    const SceneVertex *entry = verts + PolyCorners(poly)[0];

    return Render_PlaneTest(entry->local[0], entry->local[1], entry->local[2], poly->normal[0], poly->normal[1],
                            poly->normal[2]);
}

/* the depth of the polygon's projected vertices: mode bit 2 the mean, bit 4 the nearest, else the farthest; bit 1
   puts it far behind */
static float PolyDepth()
{
    ProjVertex *const *list = g_l3d.projList;
    int32_t n = g_l3d.projCount;
    float depth;

    if ((g_l3d.objectDepthMode & 2) != 0) {
        float sum = 0.0f;

        for (int32_t i = 0; i < n; i++)
            sum = (float)((double)sum + list[i]->cam[2]);
        depth = (float)((double)sum / (double)g_l3d.projCount);
    } else if ((g_l3d.objectDepthMode & 4) != 0) {
        depth = FloatOf(0x7f7fc99eu);
        for (int32_t i = 0; i < n; i++)
            if (!(list[i]->cam[2] >= depth))
                depth = list[i]->cam[2];
    } else {
        depth = 0.0f;
        for (int32_t i = 0; i < n; i++)
            if (list[i]->cam[2] > depth)
                depth = list[i]->cam[2];
    }
    if ((g_l3d.objectDepthMode & 1) != 0)
        depth = (float)((double)depth + 268435456.0);
    return depth;
}

/* a vertex's camera-space place and its near / far bits, once a frame (+0x30 bit 4) */
static void TransformVertex(SceneVertex *v)
{
    const ViewProjection &vp = g_l3d.viewProj;
    float x, y, z;
    uint8_t bits = 0;

    g_l3d.projVertexTotal += 1;
    x = (float)((double)v->world[0] - vp.pos[1]);
    y = (float)((double)v->world[1] - vp.pos[0]);
    z = (float)((double)v->world[2] - vp.pos[2]);
    v->cam[0] = (float)(((double)x * vp.clipRows[0] + (double)y * vp.clipRows[1]) + (double)z * vp.clipRows[2]);
    v->cam[1] = (float)(((double)x * vp.clipRows[3] + (double)y * vp.clipRows[4]) + (double)z * vp.clipRows[5]);
    v->cam[2] = (float)(((double)x * vp.clipRow2[0] + (double)y * vp.clipRow2[1]) + (double)z * vp.clipRow2[2]);
    z = v->cam[2];
    v->clip |= 4;
    if (!((double)z >= (double)vp.nearZ))
        bits |= 1;
    else if ((double)z > (double)vp.farZ)
        bits |= 2;
    v->clip = (uint8_t)((v->clip & 0xfc) | bits);
}

/* the textured polygons' texture coordinates: triangles (two tables by the polygon's bit 0) and quadrangles, for
   the kinds 0xb000 .. 0xe000 (the shell's copy of the sim's 0x1014cd30 .. 0x1014cdf0) */
static const float kTexA[4][6] = {
    {0.99f, 0.01f, 0.01f, 0.99f, 0.01f, 0.01f}, {0.99f, 0.99f, 0.01f, 0.01f, 0.99f, 0.01f},
    {0.01f, 0.99f, 0.99f, 0.01f, 0.99f, 0.99f}, {0.01f, 0.01f, 0.99f, 0.99f, 0.01f, 0.99f}};
static const float kTexB[4][6] = {
    {0.99f, 0.01f, 0.99f, 0.99f, 0.01f, 0.99f}, {0.99f, 0.99f, 0.01f, 0.99f, 0.01f, 0.01f},
    {0.01f, 0.99f, 0.01f, 0.01f, 0.99f, 0.01f}, {0.01f, 0.01f, 0.99f, 0.01f, 0.99f, 0.99f}};
static const float kTexC[4][8] = {
    {0.99f, 0.01f, 0.99f, 0.99f, 0.01f, 0.99f, 0.01f, 0.01f},
    {0.99f, 0.01f, 0.99f, 0.99f, 0.01f, 0.99f, 0.01f, 0.01f},
    {0.01f, 0.99f, 0.01f, 0.01f, 0.99f, 0.01f, 0.99f, 0.99f},
    {0.01f, 0.01f, 0.99f, 0.01f, 0.99f, 0.99f, 0.01f, 0.99f}};

/*
 * FUNCTION: HGSHELL 0x100481f0: one polygon of a model: unless facing away, its corners into camera space; unless all
 * nearer than the near plane or all beyond the far one, clipped at the near plane (the textured kinds with their fixed
 * texture coordinates) and projected (the render options' vertex routine), then, with three corners or more and not
 * all off one screen edge, kept: its record, its depth, its colour word (the render options' colour routine) and its
 * sort entry (projection stops when the sort list is full)
 */
void Render_DrawPolygon(ModelPoly *pg, SceneVertex *verts)
{
    const uint8_t *idx;
    SceneVertex *v, *first, *prev, *cur;
    uint32_t n, k, type;
    const uint32_t *table = nullptr;
    uint8_t andBits = 3, firstIn, prevIn, curIn;
    DrawRecord *rec;
    float depth;
    uint32_t depthBits;

    g_l3d.projRejected += 1;
    if (pg->count >= 3) {
        if (g_l3d.insetOn != 0) {
            if (!((double)pg->worldNormal[1] >= 0.0))
                return;
        } else {
            float dx, dy, dz, dot;

            v = verts + PolyCorners(pg)[0];
            dx = (float)((double)v->world[0] - g_l3d.viewProj.pos[1]);
            dy = (float)((double)v->world[1] - g_l3d.viewProj.pos[0]);
            dz = (float)((double)v->world[2] - g_l3d.viewProj.pos[2]);
            dot = (float)(((double)pg->worldNormal[0] * dx + (double)pg->worldNormal[1] * dy) +
                          (double)pg->worldNormal[2] * dz);
            if ((BitsOf(dot) & 0x80000000u) == 0)
                return;
        }
    }
    g_l3d.projPolyCount += 1;
    idx = PolyCorners(pg);
    for (n = pg->count; n-- != 0; idx++) {
        v = verts + *idx;
        if ((v->clip & 4) == 0)
            TransformVertex(v);
        andBits &= v->clip;
    }
    if ((int8_t)andBits == 1 || (int8_t)andBits == 2)
        return;
    g_l3d.projClipOr = 0;
    g_l3d.projClipAnd = 0xf;
    g_l3d.projCount = 0;
    g_l3d.polyPlainEdges = 1;
    type = pg->kind & 0xf000u;
    if (type == 0xb000 || type == 0xc000 || type == 0xd000 || type == 0xe000) {
        uint32_t t = (type >> 12) - 0xb;

        g_l3d.polyPlainEdges = 0;
        if (pg->count == 3)
            table = reinterpret_cast<const uint32_t *>((pg->flags & 1) != 0 ? kTexA[t] : kTexB[t]);
        else if (pg->count == 4)
            table = reinterpret_cast<const uint32_t *>(kTexC[t]);
    }
    idx = PolyCorners(pg);
    n = pg->count;
    first = prev = verts + *idx;
    firstIn = prevIn = first->clip & 1;
    if (table != nullptr) {
        const uint32_t *edge = table;
        const uint32_t *firstEdge = table;

        if (prevIn == 0)
            g_l3d.options.vertexProject(Render_TakeVertex(first, firstEdge));
        for (k = 0; --n != 0;) {
            const uint32_t *e;

            idx++;
            k++;
            cur = verts + *idx;
            e = table + k * 2;
            curIn = cur->clip & 1;
            if (curIn != prevIn)
                g_l3d.options.vertexProject(Render_ClipEdgeNear(prev, edge, cur, e));
            prev = cur;
            edge = e;
            prevIn = curIn;
            if (curIn == 0)
                g_l3d.options.vertexProject(Render_TakeVertex(prev, edge));
        }
        if (firstIn != prevIn)
            g_l3d.options.vertexProject(Render_ClipEdgeNear(prev, edge, first, firstEdge));
    } else {
        if (prevIn == 0)
            g_l3d.options.vertexProject(Render_TakeVertex(first, nullptr));
        while (--n != 0) {
            idx++;
            cur = verts + *idx;
            curIn = cur->clip & 1;
            if (curIn != prevIn)
                g_l3d.options.vertexProject(Render_ClipEdgeNear(prev, nullptr, cur, nullptr));   /* 0x10047c29 */
            prev = cur;
            prevIn = curIn;
            if (curIn == 0)
                g_l3d.options.vertexProject(Render_TakeVertex(prev, nullptr));
        }
        if (firstIn != prevIn)
            g_l3d.options.vertexProject(Render_ClipEdgeNear(prev, nullptr, first, nullptr));
    }
    if ((g_l3d.projCount < 3 && pg->count > 2) || g_l3d.projClipAnd != 0)
        return;
    rec = Scene_SortAlloc();
    rec->poly = pg;
    rec->object = g_l3d.drawObjectWord;
    g_l3d.sortVertexNext = g_l3d.sortNext;
    rec->count = (int16_t)g_l3d.projCount;
    depth = PolyDepth();
    depthBits = BitsOf(depth);
    rec->depth = depthBits;
    memmove(g_l3d.sortVertexNext, g_l3d.projList, (size_t)g_l3d.projCount * sizeof(ProjVertex *));
    g_l3d.sortVertexNext = g_l3d.sortVertexNext + (size_t)g_l3d.projCount * sizeof(ProjVertex *);
    g_l3d.sortNext = g_l3d.sortVertexNext;
    rec->flags = (uint16_t)g_l3d.options.polyEmit(pg, verts, pg->kind, depthBits);
    if ((uint32_t)g_l3d.polyCount < g_l3d.sortCapacity) {
        g_l3d.polyDrawnTotal += 1;
        if (g_l3d.projCount > 1)
            g_l3d.polyDrawn += 1;
        g_l3d.sortEntry[g_l3d.polyCount].record = rec;
        g_l3d.sortEntry[g_l3d.polyCount].depth = depth;
        g_l3d.polyCount += 1;
        g_l3d.triangleCount = g_l3d.triangleCount + pg->count - 2u;
    } else {
        g_l3d.projOk = 0;
    }
}

/* ---------------------------------------------------------------- light and colour */

/* m[i0] * a + m[i1] * b + m[i2] * c */
static float Dot3(const float *m, int i0, int i1, int i2, float a, float b, float c)
{
    return (float)((double)a * (double)m[i0] + (double)b * (double)m[i1] + (double)c * (double)m[i2]);
}

/* a point light (0x4c bytes; none in the shell): +0 the next, +0x14 its place, +0x20 its place in the drawn model's
   frame, +0x3c its reach */
static uint8_t *LightNext(uint8_t *light)
{
    uint8_t *next;

    memcpy(&next, light, sizeof(next));
    return next;
}

static float LightWord(const uint8_t *light, int at)
{
    float f;

    memcpy(&f, light + at, 4);
    return f;
}

static void SetLightWord(uint8_t *light, int at, float f)
{
    memcpy(light + at, &f, 4);
}

/* FUNCTION: HGSHELL 0x1003b3ca: the light's direction (and its place's origin), the two coloured lights' directions
 * and the point lights into the frame of the matrix (a drawn model's world matrix) */
void Light_Transform(const float *m)
{
    float tx = m[9], ty = m[10], tz = m[11];
    float x, y, z;

    g_l3d.viewLight[0] = FloatOf(g_l3d.rotVector[1]);
    g_l3d.viewLight[1] = FloatOf(g_l3d.rotVector[2]);
    g_l3d.viewLight[2] = FloatOf(g_l3d.rotVector[0]);
    if (g_l3d.rotNoTranslate == 0) {
        g_l3d.viewLight[0] = (float)((double)g_l3d.viewLight[0] - (double)tx);
        g_l3d.viewLight[1] = (float)((double)g_l3d.viewLight[1] - (double)ty);
        g_l3d.viewLight[2] = (float)((double)g_l3d.viewLight[2] - (double)tz);
    }
    x = Dot3(m, 0, 3, 6, g_l3d.viewLight[0], g_l3d.viewLight[1], g_l3d.viewLight[2]);
    y = Dot3(m, 1, 4, 7, g_l3d.viewLight[0], g_l3d.viewLight[1], g_l3d.viewLight[2]);
    z = Dot3(m, 2, 5, 8, g_l3d.viewLight[0], g_l3d.viewLight[1], g_l3d.viewLight[2]);
    g_l3d.viewLight[0] = x;
    g_l3d.viewLight[1] = y;
    g_l3d.viewLight[2] = z;
    for (int i = 0; i < 3; i++) {
        g_l3d.w33Light1Cam[i] = Dot3(m, i, i + 3, i + 6, g_l3d.w33Light1Dir[0], g_l3d.w33Light1Dir[1],
                                     g_l3d.w33Light1Dir[2]);
    }
    for (int i = 0; i < 3; i++) {
        g_l3d.w33Light2Cam[i] = Dot3(m, i, i + 3, i + 6, g_l3d.w33Light2Dir[0], g_l3d.w33Light2Dir[1],
                                     g_l3d.w33Light2Dir[2]);
    }
    for (uint8_t *node = g_l3d.lightList; node != nullptr; node = LightNext(node)) {
        float dx = (float)((double)LightWord(node, 0x14) - (double)tx);
        float dy = (float)((double)LightWord(node, 0x18) - (double)ty);
        float dz = (float)((double)LightWord(node, 0x1c) - (double)tz);

        SetLightWord(node, 0x20, Dot3(m, 0, 3, 6, dx, dy, dz));
        SetLightWord(node, 0x24, Dot3(m, 1, 4, 7, dx, dy, dz));
        SetLightWord(node, 0x28, Dot3(m, 2, 5, 8, dx, dy, dz));
    }
    g_l3d.lightOrigin[0] = m[9];
    g_l3d.lightOrigin[1] = m[10];
    g_l3d.lightOrigin[2] = m[11];
}

/* FUNCTION: HGSHELL 0x1003b773: whether one of the polygon's corners is inside the point light's cube */
static int Poly_TouchesCube(ModelPoly *poly, SceneVertex *verts, const uint8_t *light)
{
    float cx = LightWord(light, 0x14), cy = LightWord(light, 0x18), cz = LightWord(light, 0x1c);
    float r = LightWord(light, 0x3c);
    float maxX = (float)((double)cx + r), maxY = (float)((double)cy + r), maxZ = (float)((double)cz + r);
    float minX = (float)((double)cx - r), minY = (float)((double)cy - r), minZ = (float)((double)cz - r);

    if (poly == nullptr || verts == nullptr)
        return 0;
    for (int i = 0; i < poly->count; i++) {
        const SceneVertex *v = verts + PolyCorners(poly)[i];

        if (v->world[0] > maxX || !(v->world[0] >= minX))
            continue;
        if (v->world[1] > maxY || !(v->world[1] >= minY))
            continue;
        if (v->world[2] > maxZ || !(v->world[2] >= minZ))
            continue;
        return 1;
    }
    return 0;
}

/* FUNCTION: HGSHELL 0x1003b8ba: the fog of a depth (the start .. the far plane) and height (the density); only with
 * fog on, which the shell never sets */
static float Render_FogFactor(float z, float height)
{
    double start = (double)g_l3d.fogStart, end = (double)g_l3d.viewProj.farZ, scale = (double)g_l3d.fogDensity;
    double floorFactor = (double)g_l3d.fogFloor;
    float fog;

    if (!(start < 0.0 || start > 0.0)) {
        fog = 1.0f;
    } else {
        if (!((double)z >= start))
            fog = 1.0f;
        else if (start >= end)
            fog = 1.0f;
        else if ((double)z >= end)
            fog = 0.0f;
        else
            fog = (float)(1.0 - ((double)z - start) / (end - start));
        if ((double)fog > 1.0)
            fog = 1.0f;
        if (!((double)fog >= 0.0))
            fog = 0.0f;
    }
    if (scale < 0.0 || scale > 0.0) {
        if ((double)height > 0.0) {
            float ratio = scale > 0.0 ? (float)(scale / (double)height) : (float)((double)-height / scale);

            if (!((double)ratio >= floorFactor))
                fog = (float)((double)fog * floorFactor);
            else if (!((double)ratio >= 1.0))
                fog = (float)((double)fog * (double)ratio);
        } else if (!(scale >= 0.0)) {
            fog = (float)((double)fog * floorFactor);
        }
    }
    return fog;
}

/*
 * FUNCTION: HGSHELL 0x1003ba56: the light of the polygon's projected corners (+0x3c: 0..0x1f, with a colour in its
 * upper three bytes: the ambient, the global light's, the two coloured lights' and the point lights' shares), as 1.2
 * computes it; each corner once (flag 2)
 */
static void Light_ShadePolygon(ModelPoly *poly, SceneVertex *verts, ProjVertex *const *list, int32_t scale)
{
    int32_t rgb[0x80];
    uint32_t sx, sy, sz, sflag, kind;
    int mode3, near = 0, minv = 0, special;
    int32_t q, r, g, b;
    ProjVertex *v;

    if (list == nullptr || poly == nullptr || verts == nullptr)
        return;
    kind = poly->kind & 0xf000u;
    special = kind == 0xb000 || kind == 0xc000 || kind == 0xd000 || kind == 0xe000;
    memset(rgb, 0, sizeof(rgb));
    mode3 = g_l3d.options.drawMode == 3;
    sx = g_l3d.rotVector[1];
    sy = g_l3d.rotVector[2];
    sz = g_l3d.rotVector[0];
    sflag = g_l3d.rotNoTranslate;
    if (mode3 || g_l3d.lightAlways != 0) {
        g_l3d.rotVector[1] = BitsOf((float)((double)g_l3d.camera->x - g_l3d.lightOrigin[0]));
        g_l3d.rotVector[2] = BitsOf((float)((double)g_l3d.camera->y - g_l3d.lightOrigin[1]));
        g_l3d.rotVector[0] = BitsOf((float)((double)g_l3d.camera->z - g_l3d.lightOrigin[2]));
        g_l3d.rotNoTranslate = 0;
    } else if (g_l3d.rotNoTranslate == 0) {
        g_l3d.rotVector[1] = BitsOf((float)((double)FloatOf(g_l3d.rotVector[1]) - g_l3d.lightOrigin[0]));
        g_l3d.rotVector[2] = BitsOf((float)((double)FloatOf(g_l3d.rotVector[2]) - g_l3d.lightOrigin[1]));
        g_l3d.rotVector[0] = BitsOf((float)((double)FloatOf(g_l3d.rotVector[0]) - g_l3d.lightOrigin[2]));
    } else {
        g_l3d.rotVector[1] = BitsOf(g_l3d.viewLight[0]);
        g_l3d.rotVector[2] = BitsOf(g_l3d.viewLight[1]);
        g_l3d.rotVector[0] = BitsOf(g_l3d.viewLight[2]);
    }
    for (int i = 0; i < g_l3d.projCount; i++) {
        v = list[i];
        if ((v->flags & 2) != 0)
            continue;
        v->light = g_l3d.lightLevel;
        rgb[i * 4] = g_l3d.w33Ambient[0];
        rgb[i * 4 + 1] = g_l3d.w33Ambient[1];
        rgb[i * 4 + 2] = g_l3d.w33Ambient[2];
        rgb[i * 4 + 3] = (int32_t)v->light;
        if (g_l3d.lightsOn != 0 || mode3 || g_l3d.lightAlways != 0) {
            q = Ftol((double)(int32_t)(g_l3d.lightScale * (uint32_t)Render_PlaneTest(v->local[0], v->local[1],
                                                                                   v->local[2], v->normal[0],
                                                                                   v->normal[1], v->normal[2])) /
                     128.0);
            r = q * g_l3d.w33Global[0] >> 7;
            g = q * g_l3d.w33Global[1] >> 7;
            b = q * g_l3d.w33Global[2] >> 7;
            if (q > 0) {
                v->light += (uint32_t)q;
                rgb[i * 4] += r;
                rgb[i * 4 + 1] += g;
                rgb[i * 4 + 2] += b;
            }
        }
        if (g_l3d.fogSwitch != 0)
            v->fog = (uint8_t)Ftol((double)Render_FogFactor(v->cam[2], v->height) * g_l3d.fogFactor);
    }
    g_l3d.rotNoTranslate = 1;
    for (int i = 0; i < g_l3d.projCount; i++) {
        v = list[i];
        if ((v->flags & 2) != 0)
            continue;
        for (int light = 0; light < 2; light++) {
            const float *dir = light == 0 ? g_l3d.w33Light1Cam : g_l3d.w33Light2Cam;
            const int32_t *colour = light == 0 ? g_l3d.w33Light1 : g_l3d.w33Light2;

            g_l3d.rotVector[1] = BitsOf(dir[0]);
            g_l3d.rotVector[2] = BitsOf(dir[1]);
            g_l3d.rotVector[0] = BitsOf(dir[2]);
            q = Ftol((double)(int32_t)((uint32_t)Render_PlaneTest(v->local[0], v->local[1], v->local[2], v->normal[0],
                                                                  v->normal[1], v->normal[2]) * 0xffu) / 128.0);
            r = q * colour[0] >> 7;
            g = q * colour[1] >> 7;
            b = q * colour[2] >> 7;
            if (q > 0) {
                rgb[i * 4] += r;
                rgb[i * 4 + 1] += g;
                rgb[i * 4 + 2] += b;
            }
        }
    }
    g_l3d.rotNoTranslate = 0;
    if (g_l3d.lightShade != 0 && !mode3 && !special) {
        for (uint8_t *src = g_l3d.lightList; src != nullptr; src = LightNext(src)) {
            const SceneVertex *corner;
            float lx, ly, lz;

            if (Poly_TouchesCube(poly, verts, src) == 0)
                continue;
            corner = verts + PolyCorners(poly)[0];
            lx = (float)((double)LightWord(src, 0x20) - corner->local[0]);
            ly = (float)((double)LightWord(src, 0x24) - corner->local[1]);
            lz = (float)((double)LightWord(src, 0x28) - corner->local[2]);
            g_l3d.rotVector[1] = BitsOf(lx);
            g_l3d.rotVector[2] = BitsOf(ly);
            g_l3d.rotVector[0] = BitsOf(lz);
            near = !(std::fabs((double)lx) >= (double)1e-07f) && !(std::fabs((double)ly) >= (double)1e-07f) &&
                   !(std::fabs((double)lz) >= (double)1e-07f);
            for (int i = 0; i < g_l3d.projCount; i++) {
                v = list[i];
                if ((v->flags & 2) != 0 || (int32_t)v->light >= 0x80)
                    continue;
                q = near ? 0x80 : Render_PlaneTest(v->local[0], v->local[1], v->local[2], v->normal[0], v->normal[1],
                                                   v->normal[2]);
                if (q > 0) {
                    v->light += (uint32_t)q;
                    rgb[i * 4] += 0xff;
                    rgb[i * 4 + 1] += 0xff;
                    rgb[i * 4 + 2] += 0xff;
                }
            }
        }
    }
    g_l3d.rotVector[1] = sx;
    g_l3d.rotVector[2] = sy;
    g_l3d.rotVector[0] = sz;
    g_l3d.rotNoTranslate = sflag;
    if (g_l3d.options.lightLevel == 0)
        minv = 4;
    for (int i = 0; i < g_l3d.projCount; i++) {
        v = list[i];
        if ((v->flags & 2) != 0)
            continue;
        v->light <<= 1;
        if ((int32_t)v->light > 0x80)
            v->light = 0x80;
        v->light *= (uint32_t)scale;
        v->light = (uint32_t)((int32_t)v->light / 1024);
        if ((int32_t)v->light < minv)
            v->light = (uint32_t)minv;
        if ((int32_t)v->light > 0x1f)
            v->light = 0x1f;
        r = rgb[i * 4] < 0 ? 0 : rgb[i * 4] > 0xff ? 0xff : rgb[i * 4];
        g = rgb[i * 4 + 1] < 0 ? 0 : rgb[i * 4 + 1] > 0xff ? 0xff : rgb[i * 4 + 1];
        b = rgb[i * 4 + 2] < 0 ? 0 : rgb[i * 4 + 2] > 0xff ? 0xff : rgb[i * 4 + 2];
        v->light |= (uint32_t)r << 8 | (uint32_t)g << 16 | (uint32_t)b << 24;
        v->flags |= 2;
    }
}

/* FUNCTION: HGSHELL 0x1003c4e1: the polygon's light level (0..0xf) for the draw mode 3 */
static int32_t Light_ShadeLevel(ModelPoly *poly, SceneVertex *verts, int32_t b, float d)
{
    int32_t level = (int32_t)g_l3d.lightLevel;
    int done = 0;
    int view3 = g_l3d.options.drawMode == 3;
    uint32_t sx = g_l3d.rotVector[1], sy = g_l3d.rotVector[2], sz = g_l3d.rotVector[0], sflag = g_l3d.rotNoTranslate;
    int32_t t;

    if (view3 || g_l3d.lightAlways != 0) {
        g_l3d.rotVector[1] = BitsOf(g_l3d.camera->x - g_l3d.lightOrigin[0]);
        g_l3d.rotVector[2] = BitsOf(g_l3d.camera->y - g_l3d.lightOrigin[1]);
        g_l3d.rotVector[0] = BitsOf(g_l3d.camera->z - g_l3d.lightOrigin[2]);
        g_l3d.rotNoTranslate = 0;
    } else if (g_l3d.rotNoTranslate == 0) {
        g_l3d.rotVector[1] = BitsOf(FloatOf(g_l3d.rotVector[1]) - g_l3d.lightOrigin[0]);
        g_l3d.rotVector[2] = BitsOf(FloatOf(g_l3d.rotVector[2]) - g_l3d.lightOrigin[1]);
        g_l3d.rotVector[0] = BitsOf(FloatOf(g_l3d.rotVector[0]) - g_l3d.lightOrigin[2]);
    } else {
        g_l3d.rotVector[1] = BitsOf(g_l3d.viewLight[0]);
        g_l3d.rotVector[2] = BitsOf(g_l3d.viewLight[1]);
        g_l3d.rotVector[0] = BitsOf(g_l3d.viewLight[2]);
    }
    if (g_l3d.lightsOn != 0 || view3 || g_l3d.lightAlways != 0) {
        t = Ftol((double)(int32_t)(g_l3d.lightScale * (uint32_t)Poly_FacesCamera(poly, verts)) / 128.0);
        if (t > 0)
            level = (int32_t)((uint32_t)level + (uint32_t)t);
    }
    g_l3d.rotNoTranslate = 0;
    if ((double)(int32_t)g_l3d.options.lightFalloff > (double)1e-07f && !view3) {
        level = (int32_t)((uint32_t)level -
                          (uint32_t)(Ftol((double)d / (double)(int32_t)g_l3d.options.lightFalloff) >> 4));
        if (level < 0)
            level = 0;
    }
    if (g_l3d.lightShade != 0 && level < 0x80 && !view3) {
        for (uint8_t *e = g_l3d.lightList; e != nullptr && !done; e = LightNext(e)) {
            if (Poly_TouchesCube(poly, verts, e) == 0)
                continue;
            g_l3d.rotVector[1] = BitsOf(LightWord(e, 0x14));
            g_l3d.rotVector[2] = BitsOf(LightWord(e, 0x18));
            g_l3d.rotVector[0] = BitsOf(LightWord(e, 0x1c));
            t = Poly_FacesCamera(poly, verts);
            if ((double)t > (double)1e-07f) {
                level = (int32_t)((uint32_t)level + (uint32_t)t);
                if (level >= 0x80)
                    done = 1;
            }
        }
    }
    g_l3d.rotVector[1] = sx;
    g_l3d.rotVector[2] = sy;
    g_l3d.rotVector[0] = sz;
    g_l3d.rotNoTranslate = sflag;
    level = (int32_t)((uint32_t)level * (uint32_t)(b >> 1)) / 0x440;
    if (level < 1)
        level = 0;
    else if (level > 0xf)
        level = 0xf;
    return level;
}

/*
 * FUNCTION: HGSHELL 0x10039900 (= 1.2 HGSIM 0x10026610): a kept polygon's colour word from its kind and colour, the
 * draw and view modes, its model's flags and level, and the light of its corners (Light_ShadePolygon). The draw
 * mode 4's noise (Rand_Mod 0x10041c1c while [screen noise] is set) is never on in the shell and is left out.
 */
uint32_t Obj_ViewColour(ModelPoly *poly, SceneVertex *verts, uint32_t colour, uint32_t depth)
{
    const RenderOptions &o = g_l3d.options;
    uint32_t hi = 0, lo = 0, mid = 0;
    int32_t shade = 0;
    uint32_t kind = colour & 0xf000;
    uint32_t flags = poly->owner->flags2;
    ProjVertex **list = g_l3d.projList;
    int32_t level, t;

    if (o.drawMode != 0) {
        if (o.viewMode == 1) {
            switch (poly->owner->at034) {
            case 0:
                return 0xa;
            case 1:
                return 0x1f;
            case 2:
                return 0x14;
            case 3:
                return 0x18;
            case 5:
                return 1;
            case 6:
                return 0x17;
            case 7:
                return 0xf;
            default:
                return 0xfe;
            }
        }
        if (o.viewMode == 2) {
            uint32_t v = poly->owner->flags & 0x10f;

            if ((int32_t)v > 0x100) {
                if (v == 0x101)
                    return 0x17;
                if (v == 0x102)
                    return 7;
                if (v == 0x104)
                    return 0x1f;
                return 0xfe;
            }
            if (v == 0x100)
                return 0xf;
            switch (v) {
            case 0:
                return 0xa;
            case 1:
                return 0x14;
            case 2:
                return 1;
            case 4:
                return 0x1c;
            default:
                return 0xfe;
            }
        }
        if (o.drawMode == 1 && kind != 0x3000) {
            if (kind == 0x8000 || kind == 0x9000)
                return colour;
            if ((flags & 0x200) != 0)
                return 0x17;
            if ((flags & 0x400) != 0)
                return (kind == 0x1000 || kind == 0 || kind == 0x4000) ? 7 : colour;
            if ((flags & 0x100) != 0 || (flags & 0x50) != 0) {
                level = (int32_t)(poly->owner->flags & 0xf0) >> 4;
                if (level < 1)
                    return 0x17;
                return level < 8 ? 0x1f : 4;
            }
            if ((flags & 0x20) == 0 && (flags & 0x60) == 0 && (flags & 0x10) == 0)
                return 1;
        } else if (o.drawMode == 3) {
            if ((flags & 0x200) != 0)
                return 0x17;
            if ((flags & 0x400) != 0)
                return 7;
            if ((flags & 0x100) != 0) {
                level = (int32_t)(poly->owner->flags & 0xf0) >> 4;
                colour = level < 1 ? 0x10 : level < 8 ? 0x1f : 4;
                shade = Light_ShadeLevel(poly, verts, 0xff, FloatOf(depth));
                colour += (uint32_t)(((int32_t)((uint32_t)shade * 48u) / 15) >> 4);
                return colour | 0x1000;
            }
            return 1;
        } else if (o.drawMode == 4) {
            if ((flags & 0x200) != 0)
                return 0x17;
            if ((flags & 0x400) != 0)
                return 7;
            if ((flags & 0x100) != 0) {
                level = (int32_t)(poly->owner->flags & 0xf0) >> 4;
                if (level == 0)
                    colour = 0x10;
                else
                    colour = level < 8 ? 0x1f : 4;
                return 0x2000 | colour;
            }
            return 1;
        }
    }
    switch (kind) {
    case 0:
        lo = (colour & 0xff) >> 4;
        if (o.palettePick != 0) {
            lo >>= 2;
            mid = 0xf0;
        } else {
            mid = (colour & 0xf00) >> 4;
        }
        return mid | lo;
    case 0x8000:
    case 0x9000:
        return colour;
    case 0x3000:
        if (o.lightLevel == 0 || (o.lightLevel & flags) == 0)
            return colour;
        kind = 0x1000;
        lo = colour & 0xf0;
        break;
    case 0x2000:
    case 0x5000:
    case 0x6000:
    case 0x7000:
    case 0xb000:
    case 0xc000:
    case 0xd000:
    case 0xe000:
        lo = 0xff;
        if (o.lightLevel != 0)
            kind = 0x1000;
        else
            hi = colour & 0xff;
        break;
    default:
        lo = colour & 0xff;
        if ((flags & 0x400) != 0)
            return colour;
        break;
    }
    if ((flags & 0x400) != 0) {
        shade = 0xf;
    } else {
        Light_ShadePolygon(poly, verts, list, (int32_t)lo);
        shade = Ftol((double)(list[0]->light & 0xff) / 31.0 * 7.0 + 0.5);
    }
    if (o.drawMode != 3 && ((flags & 0x100) != 0 || (flags & 0xf0) == 0x50)) {
        level = (int32_t)(poly->owner->flags & 0xf0) >> 4;
        if (level > 0) {
            if (g_l3d.shadeByLevel != 0) {
                shade += Ftol((double)level * ((double)(int32_t)(15u - (uint32_t)shade) / 15.0));
                for (int i = 0; i < g_l3d.projCount; i++) {
                    ProjVertex *v = list[i];

                    v->light += (uint32_t)Ftol((double)level * ((double)(int32_t)(15u - (v->light & 0xff)) / 15.0));
                }
            } else {
                t = Ftol((double)(16 - level) / 16.0);
                shade = Ftol((double)t * (double)shade) & 0xf;
                for (int i = 0; i < g_l3d.projCount; i++) {
                    ProjVertex *v = list[i];

                    v->light = (uint32_t)(Ftol((double)t * (double)(v->light & 0xff)) & 0xf) | (v->light & 0xffffff);
                }
            }
        }
    }
    switch (kind) {
    case 0x2000:
    case 0x5000:
    case 0x6000:
    case 0x7000:
    case 0xb000:
    case 0xc000:
    case 0xd000:
    case 0xe000:
        shade = (int32_t)((uint32_t)shade << 8);
        mid = 0;
        break;
    default:
        mid = o.palettePick != 0 ? 0xf0 : (colour & 0xf00) >> 4;
        break;
    }
    return kind | hi | mid | (uint32_t)shade;
}

/* ---------------------------------------------------------------- textures */

/*
 * FUNCTION: HGSHELL 0x100371a1: the .XEL image of texture slot index (its group's frame in use; loaded through the
 * shell's resource cache when it has none yet), its width and height; the test images TALPHA00 / TBETA000 with the
 * test switch [0x10247770] (never set in the shell); null when there is none
 */
static uint8_t *Render_GetTextureImage(int index, int16_t *width, int16_t *height)
{
    const TextureSlot *rec;
    TexFrame *frame;
    uint8_t *image;

    if (index >= 0x200)
        return nullptr;
    if (g_l3d.debugTestTextures != 0 && ((int32_t)g_l3d.testTextureRock == index - 0x100 || index < 0x100)) {
        char ext[4] = {'X', 'E', 'L', 0};

        if (g_l3d.testImageAlpha == nullptr) {
            char name[] = "TALPHA00";

            g_l3d.testImageAlpha = static_cast<uint8_t *>(ShellRes_Load(name, ext, nullptr));
        }
        if (g_l3d.testImageBeta == nullptr) {
            char name[] = "TBETA000";

            strcpy(ext, "XEL");
            g_l3d.testImageBeta = static_cast<uint8_t *>(ShellRes_Load(name, ext, nullptr));
        }
        if (g_l3d.testImageAlpha != nullptr && g_l3d.testImageBeta != nullptr) {
            image = index < 0x100 ? g_l3d.testImageAlpha : g_l3d.testImageBeta;
            memcpy(width, image, 2);
            memcpy(height, image + 2, 2);
            g_l3d.testImageWord = 0;
            return image + 4;
        }
    }
    rec = &g_l3d.textureSlots[index];
    if (rec->mode == 0 || rec->flags < 0)
        return nullptr;
    frame = Frame(rec->group, rec->frame);
    if ((int8_t)frame->name[0] < 1)
        return nullptr;
    image = frame->image;
    if (image == nullptr) {
        char name[0x20];
        char ext[4] = {'X', 'E', 'L', 0};

        memcpy(name, frame->name, sizeof(frame->name));
        name[sizeof(frame->name)] = '\0';   /* the port's: the cache upper-cases the name in place */
        image = static_cast<uint8_t *>(ShellRes_Load(name, ext, nullptr));
        if (image == nullptr)
            return nullptr;
        frame->image = image;
    }
    memcpy(width, image, 2);
    memcpy(height, image + 2, 2);
    return image + 4;
}

/* the corners' 1 / z, colour (the light colour words) and light (shifted up by 3: the RASTER driver's luma rows;
   with the 3D-card flag, never set in the shell, also | 7) as 0x10036099 / 0x10036285 make them */
static void FinishVertices(DrawVertex *verts, int count)
{
    for (int i = 0; i < count; i++) {
        DrawVertex *v = &verts[i];

        v->rhw = 1.0f / v->z;
        if (g_l3d.w33Voodoo == 0) {
            v->colour[0] = (uint8_t)g_l3d.lightColour[0];
            v->colour[1] = (uint8_t)g_l3d.lightColour[1];
            v->colour[2] = (uint8_t)g_l3d.lightColour[2];
        } else {
            v->colour[0] = (uint8_t)(g_l3d.lightColour[0] * (v->specular >> 16 & 0xff) >> 8);
            v->colour[1] = (uint8_t)(g_l3d.lightColour[1] * (v->specular >> 8 & 0xff) >> 8);
            v->colour[2] = (uint8_t)(g_l3d.lightColour[2] * (v->specular & 0xff) >> 8);
            v->colour[3] = 0xff;
        }
        if (g_l3d.threeD == 0)
            v->light = v->light << 3;
        else
            v->light = v->light << 3 | 7;
    }
}

/* the texture slot's image (1.2 also loaded the luma table here when due: removed); false when there is no image */
static int TextureFor(int index, RasterTexture *tex)
{
    int16_t width = 0, height = 0;
    uint8_t *pixels = Render_GetTextureImage(index + 0x100, &width, &height);

    if (pixels == nullptr)
        return 0;
    tex->width = width;
    tex->height = height;
    tex->pixels = pixels;
    tex->palette = g_l3d.palette;
    tex->key = 0;
    tex->unset14 = 0;
    tex->flag = 0;
    return 1;
}

/* FUNCTION: HGSHELL 0x10036099: a textured polygon (texture slot 0x100 + index) to the renderer, wrapping (mode 2) */
static int Render_SubmitVerts_10036099(int index, int count, DrawVertex *verts)
{
    RasterTexture tex;
    RasterTexture *handle = &tex;

    if (count < 3 || TextureFor(index, &tex) == 0)
        return 0;
    FinishVertices(verts, count);
    ShellRender_Polygon(MODE_TEX_SMOOTH_WRAP, g_l3d.screenSizes, verts, count, &handle);
    return 1;
}

/* FUNCTION: HGSHELL 0x10036285: as 0x10036099, clamped (mode 1) when clamp is set */
static int Render_SubmitVerts_10036285(int index, int count, DrawVertex *verts, int clamp)
{
    RasterTexture tex;
    RasterTexture *handle = &tex;

    if (count < 3 || TextureFor(index, &tex) == 0)
        return 0;
    FinishVertices(verts, count);
    /* (with the 3D-card flag, never set in the shell, 1.2 asked for mode 8 with key 0xff) */
    ShellRender_Polygon(clamp != 0 ? MODE_TEX_SMOOTH_CLAMP : MODE_TEX_SMOOTH_WRAP, g_l3d.screenSizes, verts, count,
                        &handle);
    return 1;
}

/* a corner's colour bytes from palette entry index, each times the light colour words / 256 */
static void ShadeVertex(DrawVertex *v, uint32_t index)
{
    uint32_t c = g_l3d.palette[index];

    v->colour[0] = (uint8_t)((c >> 16 & 0xff) * g_l3d.lightColour[0] >> 8);
    v->colour[1] = (uint8_t)((c >> 8 & 0xff) * g_l3d.lightColour[1] >> 8);
    v->colour[2] = (uint8_t)((c & 0xff) * g_l3d.lightColour[2] >> 8);
}

/* a corner's colour bytes from palette entry index as they are */
static void PlainVertex(DrawVertex *v, uint32_t index)
{
    uint32_t c = g_l3d.palette[index];

    v->colour[0] = (uint8_t)(c >> 16);
    v->colour[1] = (uint8_t)(c >> 8);
    v->colour[2] = (uint8_t)c;
}

/*
 * FUNCTION: HGSHELL 0x10045d6b: a line from (x, y) to the pen ([0x102702f4], [0x102702f8]) in colour index colour,
 * drawn by the picture library's line drawer (0x1017ed1d, mode 0) into the drawing surface record 0x1025c7c0 (the
 * menu picture, the view's rectangle); then the pen at (x, y). 1.2's 3D-card branch (0x10184743 with the colour's
 * 16-bit word from 0x1025c7e0) is not taken in the shell (see the top). The port's: 0x1017ed1d's placing and clipping
 * as 1.2 (gfx.h Gfx_LineRun), each pixel of its run drawn by the Vulkan renderer as a point (ShellRender_Run) in the
 * palette colour of the index (as DrawPlain's points), queued for the view's frame end (see the top).
 */
struct LineRunPixels {
    DrawVertex *verts;
    int count;
    int cap;
    uint32_t index;
};

/* a pixel of 0x1017ed1d's run as a renderer vertex: screen space, no depth (z, rhw 0), the index's palette colour */
static void LineRun_Pixel(void *context, int32_t x, int32_t y)
{
    LineRunPixels *run = static_cast<LineRunPixels *>(context);
    DrawVertex *v;

    if (run->count == run->cap) {
        int cap = run->cap != 0 ? run->cap * 2 : 0x400;
        DrawVertex *grown = static_cast<DrawVertex *>(realloc(run->verts, (size_t)cap * sizeof(DrawVertex)));

        if (grown == nullptr)
            return;
        run->verts = grown;
        run->cap = cap;
    }
    v = &run->verts[run->count++];
    memset(v, 0, sizeof(*v));
    v->x = (float)x;
    v->y = (float)y;
    PlainVertex(v, run->index);
    v->light = 0xff;
    v->specular = 0xff000000u;
}

static void Render_LineTo(int32_t x, int32_t y, uint32_t colour)
{
    static LineRunPixels run;
    ShellView view = g_l3d.screenRect;     /* the surface, left, top, right, bottom */
    int r;

    run.count = 0;
    run.index = colour & 0xff;
    r = Gfx_LineRun(&view, x, y, g_l3d.penX, g_l3d.penY, LineRun_Pixel, &run);
    if ((r == 0 || r == 1) && run.count > 0)
        ShellRender_Run(run.verts, run.count);
    g_l3d.penX = x;
    g_l3d.penY = y;
}

/*
 * FUNCTION: HGSHELL 0x10042310: a polygon (count renderer vertices, its colour word flags) drawn by its kind: to the
 * renderer front end (shell_render.h) in place of 1.2's software fillers (see the top), the lines (kind 0xa000)
 * through 1.2's own line drawer (0x10045d6b) to the front end, the textured kinds through the texture submitters as
 * 1.2.
 */
void Render_DriverPolygon(int32_t count, DrawVertex *verts, uint32_t flags)
{
    uint32_t tex[2] = {0, 0};
    uint32_t saved;

    switch (flags & 0xf000) {
    case 0:
        flags &= 0xff;
        for (int i = 0; i < count; i++) {
            ShadeVertex(&verts[i], flags);
            verts[i].light = 0xff;
            verts[i].specular = 0xff000000u;
        }
        tex[1] = flags;
        ShellRender_Polygon(MODE_COLOUR_SMOOTH, g_l3d.screenSizes, verts, count, tex);
        return;
    case 0x1000:
        for (int i = 0; i < count; i++) {
            uint32_t index = verts[i].light + (flags & 0xf0);

            ShadeVertex(&verts[i], index > 0xff ? 0xff : index);    /* see the top */
            verts[i].light = 0xff;
        }
        ShellRender_Polygon(MODE_COLOUR_SMOOTH, g_l3d.screenSizes, verts, count, tex);
        return;
    case 0x2000:
    case 0x7000:
        if (g_l3d.options.submitOn != 0)
            Render_SubmitVerts_10036285((int)(flags & 0xff), count, verts, 0);
        return;
    case 0x3000:
        return;     /* 0x100416f0: the software renderer's debug text (see the top) */
    case 0x4000:
        flags &= 0xff;
        for (int i = 0; i < count; i++) {
            int32_t fog = Ftol((double)verts[i].light / 7.0 * 255.0 + 0.5);

            verts[i].light = g_l3d.fogSwitch != 0 ? (uint32_t)fog : (uint32_t)(0xff - fog);
            PlainVertex(&verts[i], flags);      /* see the top */
        }
        tex[1] = flags;
        ShellRender_Polygon(MODE_COLOUR_SMOOTH, g_l3d.screenSizes, verts, count, tex);
        return;
    case 0x5000:
    case 0xb000:
    case 0xc000:
    case 0xd000:
    case 0xe000:
        if (g_l3d.options.submitOn != 0)
            Render_SubmitVerts_10036099((int)(flags & 0xff), count, verts);
        return;
    case 0x6000:
        if (g_l3d.options.submitOn != 0) {
            saved = g_l3d.options.forceSubmit;
            g_l3d.options.forceSubmit = 1;
            Render_SubmitVerts_10036099((int)(flags & 0xff), count, verts);
            g_l3d.options.forceSubmit = saved;
        }
        return;
    case 0xa000:
        /* 1.2's software branch (the 3D-card flag clear): the pen at corner 0, a line to each next corner, then back
           to corner 0; each corner's y taken before its x, as 1.2 did */
        flags &= 0xff;
        g_l3d.penX = Ftol(verts[0].x);
        g_l3d.penY = Ftol(verts[0].y);
        for (int i = 1; i < count; i++) {
            int32_t y = Ftol(verts[i].y);

            Render_LineTo(Ftol(verts[i].x), y, flags);
        }
        {
            int32_t y = Ftol(verts[0].y);

            Render_LineTo(Ftol(verts[0].x), y, flags);
        }
        return;
    default:
        return;
    }
}

/* a single point or a line of the colour index's palette colour, placed by the drawing surface record as 1.2's
   0x1017eb6c / 0x1017ed1d placed them (see the top) */
static void DrawPlain(int mode, DrawVertex *verts, int count, uint32_t index)
{
    for (int i = 0; i < count; i++) {
        PlainVertex(&verts[i], index & 0xff);
        verts[i].light = 0xff;
        verts[i].specular = 0xff000000u;
        verts[i].rhw = 1.0f / verts[i].z;
    }
    ShellRender_Pixels(mode, &g_l3d.screenRect, verts, count);
}

/*
 * FUNCTION: HGSHELL 0x100473fd (= 1.2 HGSIM 0x1009185b): a kept polygon to the renderer's vertices (screen place, depth,
 * texture coordinates, the light byte, the fog and colour bytes as the specular word), then by the draw mode: a point,
 * a line, or the render options' polygon routine (drawn as lines in the draw modes 1, 2 and 4). The spark ring of
 * 1.2's draw mode 0 (0x10042e87, for a model with +0xb0 bit 0) is not ported: nothing in the shell sets that word.
 */
static void Render_SubmitPolygon(DrawRecord *rec)
{
    DrawVertex *out = g_l3d.drawVerts;
    ProjVertex **src;
    int32_t count;
    uint32_t flags, kind;

    if (rec == nullptr)
        return;
    count = rec->count;
    flags = rec->flags;
    src = RecordVerts(rec);
    for (int32_t n = 0; n < count && n < 0x100; n++, out++) {
        const ProjVertex *p = src[n];
        uint32_t c = p->light;

        out->x = (float)p->screenX;
        out->y = (float)p->screenY;
        out->z = p->cam[2];
        out->u = p->uv[0];
        out->v = p->uv[1];
        out->light = c & 0xff;
        out->specular = (uint32_t)p->fog << 24 | (c >> 8 & 0xff) << 16 | (c >> 16 & 0xff) << 8 | (c >> 24 & 0xff);
    }
    if (count == 1 && g_l3d.options.pointsDrawn != 0) {
        if (flags != 0x1000)
            DrawPlain(MODE_POINTS, g_l3d.drawVerts, 1, flags);     /* 0x1017eb6c */
        return;
    }
    if (count == 2 && g_l3d.options.linesDrawn != 0) {
        DrawPlain(MODE_LINES_FLAT, g_l3d.drawVerts, 2, flags);     /* 0x1017ed1d */
        return;
    }
    switch (g_l3d.options.drawMode) {
    case 0:
    case 3:
        g_l3d.options.polyDriver(count, g_l3d.drawVerts, flags);
        return;
    case 1:
        kind = flags & 0xf000;
        switch (kind) {
        case 0x2000: case 0x3000: case 0x5000: case 0x6000: case 0x7000: case 0x8000:
        case 0xb000: case 0xc000: case 0xd000: case 0xe000:
            g_l3d.options.polyDriver(count, g_l3d.drawVerts, flags);
            return;
        case 0x9000:
            return;
        default:
            g_l3d.options.polyDriver(count, g_l3d.drawVerts, 0xf0);
            g_l3d.options.polyDriver(count, g_l3d.drawVerts, flags | 0xa000);
            return;
        }
    case 4:
        if ((flags & 0xff) != 0x10)
            g_l3d.options.polyDriver(count, g_l3d.drawVerts, (flags & 0xff) | 0xa000);
        return;
    default:
        g_l3d.options.polyDriver(count, g_l3d.drawVerts, flags | 0xa000);
        return;
    }
}

} // namespace Lib3d
