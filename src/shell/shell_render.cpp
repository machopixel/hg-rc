/*
 * The shell's polygon front end (shell_render.h). A copy of
 * hgvk.c's Render front end (the mode table, the colour combine, the vertex reading and colour packing, the texture
 * lookup, the fan / outline expansion), so that the game's renderer stays as it is, with the placement of 1.2's
 * renderer for the shell:
 *   - polygons as i76draw.dll's Render (0x10003a70), which 1.2's shell called through [0x1027b650]: it copies the
 *     screen sizes record (+4 width, +8 height, +0xc picture bits, +0x10 left, +0x14 top, +0x18 right, +0x1c bottom),
 *     clips the polygon (0x10001000) to the box 0 <= x < right - left, 0 <= y < bottom - top, and its fillers write
 *     the pixel (x, y) at bits + (top + y) * width + left + x (0x10004d10, 0x10004650), each span and row the whole
 *     pixels between its ends rounded to nearest (the double 0x4338000000000000 at 0x1000f228). Here the polygon is
 *     clipped the same way, in the same order (x < 0, y < 0, x >= right - left, y >= bottom - top) and moved by
 *     (left, top); the Vulkan rasteriser's pixel centres fill the same pixels. Modes i76draw does not draw (5 .. 9,
 *     0xb .. 0xd, 0x14 and past) draw nothing, nor do the line modes 0x12 / 0x13 (no caller: the outline lines are
 *     placed and clipped by 1.2's own line drawer, lib3d_render.cpp 0x10045d6b, and drawn by ShellRender_Run).
 *   - points and lines as 1.2's 0x1017eb6c / 0x1017ed1d, which wrote them into the 8-bit picture: moved by the drawing
 *     surface record's left and top (+4, +8) and kept inside its box (+4 .. +0xc, +8 .. +0x10, both ends included)
 *     and the picture (0 .. the image record's +4 / +8); the outline's runs of 0x1017ed1d as points, one per pixel 1.2
 *     wrote (ShellRender_Run).
 * hgvk.c's state, as the shell has it (hgvk's own globals are not read):
 *   - g_depth: 0 (set only by a mission's FirstDevice): no order bias (g_orderBias stays 1), no g_lastIz fill;
 *   - g_painter: 0 (only the sim's particles set it); the depth test is the back end's own (vk.c, g.depthOn); the
 *     outline's runs (ShellRender_Run) alone are drawn in painter's order, as 1.2 wrote them over the picture;
 *   - g_linear: 0 (only a mission's FirstDevice / SetState set it): nearest texels, as 1.2's software filler;
 *   - AlphaMark's list: not kept (the shell's textures never carry the description's flag +0x18).
 */
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "shell_render.h"
#include "gfx.h"

extern "C" {
#include "../plugins/hgvk/vk.h"
}

namespace {

/* the renderer's polygon vertex, 36 bytes (copied from hgvk.c, VERTEX_STRIDE) */
const int kVertexStride = 0x24;

/* the modes (src/sim/render/render_modes.h; the shell includes no src/sim header) */
enum {
    MODE_NONE_5 = 5,
    MODE_NONE_6 = 6,
    MODE_LINES_FLAT = 0x12,
    MODE_POINTS = 0x14,
    MODE_COUNT = 0x15
};

/* copied from hgvk.c (ModeInfo, g_modes): per mode, by 1.2's numbers */
struct ModeInfo {
    unsigned char textured, keyed, clamp, blend, flat, topology;
};

const ModeInfo kModes[MODE_COUNT] = {
    {1, 0, 1, 0, 0, HGVK_TRIANGLES},    /* 0 RENDER_TEX_SMOOTH_CLAMP_0 */
    {1, 0, 1, 0, 0, HGVK_TRIANGLES},    /* 1 RENDER_TEX_SMOOTH_CLAMP */
    {1, 0, 0, 0, 0, HGVK_TRIANGLES},    /* 2 RENDER_TEX_SMOOTH_WRAP */
    {1, 1, 1, 0, 0, HGVK_TRIANGLES},    /* 3 RENDER_KEY_SMOOTH_CLAMP */
    {1, 1, 0, 0, 0, HGVK_TRIANGLES},    /* 4 RENDER_KEY_SMOOTH_WRAP */
    {0, 0, 0, 0, 0, HGVK_TRIANGLES},    /* 5 RENDER_NONE_5: not drawn */
    {0, 0, 0, 0, 0, HGVK_TRIANGLES},    /* 6 RENDER_NONE_6: not drawn */
    {1, 1, 1, 1, 0, HGVK_TRIANGLES},    /* 7 RENDER_KEY_SMOOTH_CLAMP_BLEND */
    {1, 1, 0, 1, 0, HGVK_TRIANGLES},    /* 8 RENDER_KEY_SMOOTH_WRAP_BLEND */
    {1, 0, 1, 0, 1, HGVK_TRIANGLES},    /* 9 RENDER_TEX_FLAT_CLAMP */
    {1, 1, 1, 0, 1, HGVK_TRIANGLES},    /* 0xa RENDER_KEY_FLAT_CLAMP */
    {1, 1, 0, 0, 1, HGVK_TRIANGLES},    /* 0xb RENDER_KEY_FLAT_WRAP */
    {1, 1, 1, 1, 1, HGVK_TRIANGLES},    /* 0xc RENDER_KEY_FLAT_CLAMP_BLEND */
    {1, 1, 0, 1, 1, HGVK_TRIANGLES},    /* 0xd RENDER_KEY_FLAT_WRAP_BLEND */
    {0, 0, 0, 0, 1, HGVK_TRIANGLES},    /* 0xe RENDER_COLOUR_FLAT */
    {0, 0, 0, 0, 0, HGVK_TRIANGLES},    /* 0xf RENDER_COLOUR_SMOOTH */
    {0, 0, 0, 1, 1, HGVK_TRIANGLES},    /* 0x10 RENDER_COLOUR_FLAT_BLEND */
    {0, 0, 0, 1, 0, HGVK_TRIANGLES},    /* 0x11 RENDER_COLOUR_SMOOTH_BLEND */
    {0, 0, 0, 0, 1, HGVK_LINES},        /* 0x12 RENDER_LINES_FLAT */
    {0, 0, 0, 0, 0, HGVK_LINES},        /* 0x13 RENDER_LINES_SMOOTH */
    {0, 0, 0, 0, 1, HGVK_POINTS},       /* 0x14 RENDER_POINTS */
};

/* copied from hgvk.c (g_combine, with its comment there): 3dfxgear's colour combine per mode */
enum { COMBINE_TEX_COLOUR, COMBINE_TEX_ONLY, COMBINE_CONSTANT, COMBINE_ITERATED, COMBINE_KEEP };

const unsigned char kCombine[MODE_COUNT] = {
    COMBINE_TEX_COLOUR, COMBINE_TEX_COLOUR, COMBINE_TEX_COLOUR, COMBINE_TEX_COLOUR, COMBINE_TEX_COLOUR,    /* 0 .. 4 */
    COMBINE_KEEP, COMBINE_KEEP,                                                                          /* 5, 6 */
    COMBINE_TEX_ONLY, COMBINE_TEX_ONLY, COMBINE_TEX_ONLY, COMBINE_TEX_ONLY, COMBINE_TEX_ONLY,              /* 7 .. 0xb */
    COMBINE_TEX_ONLY, COMBINE_TEX_ONLY,                                                                  /* 0xc, 0xd */
    COMBINE_CONSTANT,                                                                                    /* 0xe */
    COMBINE_ITERATED, COMBINE_ITERATED, COMBINE_ITERATED,                                                /* 0xf .. 0x11 */
    COMBINE_KEEP, COMBINE_KEEP, COMBINE_KEEP,                                                            /* 0x12 .. 0x14 */
};

/* i76draw's Render switch (0x10003a70): the modes it draws (0 with 1's filler at its end, 1 .. 4, 0xa, 0xe .. 0x13);
   any other returns at once */
bool I76drawDraws(int mode)
{
    return (mode >= 0 && mode <= 4) || mode == 0xa || (mode >= 0xe && mode <= 0x13);
}

/* the polygon (count corners, at most 256 from the library, plus 4 per clip side) and the expanded vertices */
HgvkVertex *g_poly;
HgvkVertex *g_polyOut;
int g_polyCap;
HgvkVertex *g_scratch;
int g_scratchCap;

bool Reserve(HgvkVertex **buffer, int *cap, int needed)
{
    if (needed <= *cap)
        return true;
    HgvkVertex *grown = static_cast<HgvkVertex *>(realloc(*buffer, (size_t)needed * sizeof(HgvkVertex)));

    if (grown == nullptr)
        return false;
    *buffer = grown;
    *cap = needed;
    return true;
}

bool ReservePoly(int needed)
{
    if (needed <= g_polyCap)
        return true;
    HgvkVertex *a = static_cast<HgvkVertex *>(realloc(g_poly, (size_t)needed * sizeof(HgvkVertex)));

    if (a == nullptr)
        return false;
    g_poly = a;
    HgvkVertex *b = static_cast<HgvkVertex *>(realloc(g_polyOut, (size_t)needed * sizeof(HgvkVertex)));

    if (b == nullptr)
        return false;
    g_polyOut = b;
    g_polyCap = needed;
    return true;
}

int32_t Get32(const void *record, int offset)
{
    int32_t v;

    memcpy(&v, static_cast<const uint8_t *>(record) + offset, 4);
    return v;
}

/* copied from hgvk.c GetTexture: the texture argument is a pointer to a pointer to {w, h, pixels8, palette, key, +0x14,
   +0x18 flag}. The port's: null checks in place of hgvk's IsBadReadPtr (the shell builds its records itself,
   lib3d_render.cpp TextureFor); a description with the flag +0x18 is made with alpha from that call alone (hgvk also
   remembers the flag's pixels across calls, AlphaMark: the shell never sets the flag) */
HgvkTexture *GetTexture(const void *texArg, int keyed)
{
    const RasterTexture *t;
    const uint8_t *pixels;
    const uint32_t *palette;
    HgvkTexture *tex;
    int w, h;

    if (texArg == nullptr)
        return nullptr;
    t = *static_cast<const RasterTexture *const *>(texArg);
    if (t == nullptr)
        return nullptr;
    w = t->width;
    h = t->height;
    pixels = static_cast<const uint8_t *>(t->pixels);
    palette = static_cast<const uint32_t *>(t->palette);
    if (w <= 0 || h <= 0 || w > 4096 || h > 4096 || pixels == nullptr || palette == nullptr)
        return nullptr;
    tex = Vk_FindTexture(pixels);
    if (tex != nullptr)
        return tex;
    tex = Vk_CreateTexture(pixels, w, h, pixels, palette, t->flag == 1 ? HGVK_KEY_ALPHA : keyed ? t->key : -1);
    if (tex == nullptr)
        HgvkLog("ShellRender: could not create a %dx%d texture", w, h);
    return tex;
}

/* copied from hgvk.c PackColour (its comment there: 1.2 dx5draw 0x10004360's packing, no clamp) */
uint32_t PackColour(const uint8_t *v, int blend)
{
    uint32_t light;
    uint32_t r, g, b, d, a;

    memcpy(&light, v + 0x10, 4);
    r = (uint32_t)v[0x14] * light >> 8;
    g = (uint32_t)v[0x15] * light >> 8;
    b = (uint32_t)v[0x16] * light >> 8;
    d = (((((uint32_t)v[0x17] << 8) | r) << 8 | g) << 8) | b;      /* D3D's ARGB */
    a = blend ? d >> 24 : 255;
    return ((d >> 16) & 0xff) | (((d >> 8) & 0xff) << 8) | ((d & 0xff) << 16) | (a << 24);
}

float GetFloat(const uint8_t *v, int offset)
{
    float f;

    memcpy(&f, v + offset, 4);
    return f;
}

/* copied from hgvk.c ReadVertex, with hgvk's state as the shell has it (see the top): the order bias 1, no bad-rhw
   count */
void ReadVertex(HgvkVertex *out, const uint8_t *v, int blend, int flat, const uint8_t *first)
{
    float z;

    out->x = GetFloat(v, 0x00);
    out->y = GetFloat(v, 0x04);
    out->rhw = GetFloat(v, 0x0c);
    if (!(out->rhw > 1.0e-6f && out->rhw < 1.0e6f))
        out->rhw = -1.0f;   /* screen space (vk.h) */
    z = GetFloat(v, 0x08);
    out->iz = z > 1.0f && z < 1.0e9f ? 1.0f / z : -1.0f;
    out->rgba = PackColour(flat ? first : v, blend);
    out->u = GetFloat(v, 0x1c);
    out->v = GetFloat(v, 0x20);
    out->fog = (float)v[0x1b] / 255.0f;
}

/* a point on the edge a -> b at t: as i76draw's clipper (0x10001000) the place, 1 / z and the texture coordinates
   times 1 / z linear on the screen (so u and v stay true to the perspective); the colour, depth and fog linear */
HgvkVertex Lerp(const HgvkVertex &a, const HgvkVertex &b, float t)
{
    HgvkVertex o;
    uint32_t rgba = 0;

    o.x = a.x + (b.x - a.x) * t;
    o.y = a.y + (b.y - a.y) * t;
    if (a.rhw > 0.0f && b.rhw > 0.0f) {
        o.rhw = a.rhw + (b.rhw - a.rhw) * t;
        o.u = (a.u * a.rhw + (b.u * b.rhw - a.u * a.rhw) * t) / o.rhw;
        o.v = (a.v * a.rhw + (b.v * b.rhw - a.v * a.rhw) * t) / o.rhw;
    } else {
        o.rhw = -1.0f;
        o.u = a.u + (b.u - a.u) * t;
        o.v = a.v + (b.v - a.v) * t;
    }
    o.iz = a.iz > 0.0f && b.iz > 0.0f ? a.iz + (b.iz - a.iz) * t : -1.0f;
    for (int shift = 0; shift < 32; shift += 8) {
        float ca = (float)(a.rgba >> shift & 0xff);
        float cb = (float)(b.rgba >> shift & 0xff);

        rgba |= (uint32_t)(int)(ca + (cb - ca) * t + 0.5f) << shift;
    }
    o.rgba = rgba;
    o.fog = a.fog + (b.fog - a.fog) * t;
    return o;
}

/* one side of i76draw's clipper (0x10001000): the corners kept where inside(corner), an edge crossing the side cut at
   it (axis 0 x, 1 y); the count kept */
template <typename Inside>
int ClipSide(const HgvkVertex *in, int n, HgvkVertex *out, int axis, float bound, Inside inside)
{
    int kept = 0;
    const HgvkVertex *prev = &in[n - 1];

    for (int i = 0; i < n; i++) {
        const HgvkVertex *cur = &in[i];
        float pc = axis == 0 ? prev->x : prev->y;
        float cc = axis == 0 ? cur->x : cur->y;

        if (inside(cc) != inside(pc)) {
            HgvkVertex cut = Lerp(*prev, *cur, (bound - pc) / (cc - pc));

            if (axis == 0)
                cut.x = bound;
            else
                cut.y = bound;
            out[kept++] = cut;
        }
        if (inside(cc))
            out[kept++] = *cur;
        prev = cur;
    }
    return kept;
}

/* i76draw's clipper (0x10001000) on g_poly: x < 0, y < 0, x >= w, y >= h cut away in that order, nothing when every
   corner is outside one side; the corners left */
int ClipPolygon(int n, float w, float h)
{
    unsigned all = 0xf, any = 0;

    for (int i = 0; i < n; i++) {
        unsigned code = (g_poly[i].x < 0.0f ? 8u : 0u) | (g_poly[i].y < 0.0f ? 2u : 0u) |
                        (g_poly[i].x >= w ? 4u : 0u) | (g_poly[i].y >= h ? 1u : 0u);

        all &= code;
        any |= code;
    }
    if (all != 0)
        return 0;
    if (any & 8u) {
        n = ClipSide(g_poly, n, g_polyOut, 0, 0.0f, [](float c) { return c >= 0.0f; });
        memcpy(g_poly, g_polyOut, (size_t)n * sizeof(HgvkVertex));
    }
    if (n > 0 && (any & 2u)) {
        n = ClipSide(g_poly, n, g_polyOut, 1, 0.0f, [](float c) { return c >= 0.0f; });
        memcpy(g_poly, g_polyOut, (size_t)n * sizeof(HgvkVertex));
    }
    if (n > 0 && (any & 4u)) {
        n = ClipSide(g_poly, n, g_polyOut, 0, w, [w](float c) { return c < w; });
        memcpy(g_poly, g_polyOut, (size_t)n * sizeof(HgvkVertex));
    }
    if (n > 0 && (any & 1u)) {
        n = ClipSide(g_poly, n, g_polyOut, 1, h, [h](float c) { return c < h; });
        memcpy(g_poly, g_polyOut, (size_t)n * sizeof(HgvkVertex));
    }
    return n;
}

/* a segment's ends clipped to the box x0 <= x <= x1, y0 <= y <= y1 (Liang-Barsky); false when none of it is inside */
bool ClipSegment(HgvkVertex *a, HgvkVertex *b, float x0, float y0, float x1, float y1)
{
    float t0 = 0.0f, t1 = 1.0f;
    float dx = b->x - a->x, dy = b->y - a->y;
    const float p[4] = {-dx, dx, -dy, dy};
    const float q[4] = {a->x - x0, x1 - a->x, a->y - y0, y1 - a->y};
    HgvkVertex na, nb;

    for (int i = 0; i < 4; i++) {
        if (p[i] == 0.0f) {
            if (q[i] < 0.0f)
                return false;
            continue;
        }
        float r = q[i] / p[i];

        if (p[i] < 0.0f) {
            if (r > t1)
                return false;
            if (r > t0)
                t0 = r;
        } else {
            if (r < t0)
                return false;
            if (r < t1)
                t1 = r;
        }
    }
    na = t0 > 0.0f ? Lerp(*a, *b, t0) : *a;
    nb = t1 < 1.0f ? Lerp(*a, *b, t1) : *b;
    *a = na;
    *b = nb;
    return true;
}

/* a line or point end on its whole pixel (i76draw's lines 0x10004990 round their ends to nearest; 1.2's pixel and line
   writers take whole pixels), at the pixel's centre for the Vulkan rasteriser */
void PixelCentre(HgvkVertex *v)
{
    v->x = std::nearbyint(v->x) + 0.5f;
    v->y = std::nearbyint(v->y) + 0.5f;
}

/* the colour combine of hgvk.c Render (copied from its switch on g_combine) on the polygon's corners */
void Combine(int mode, HgvkVertex *verts, int n, const void *tex)
{
    switch (kCombine[mode]) {
    case COMBINE_TEX_ONLY:
        for (int i = 0; i < n; i++)
            verts[i].rgba = 0xffffffffu;
        break;
    case COMBINE_CONSTANT:
        if (tex != nullptr) {
            uint32_t c = (uint32_t)Get32(tex, 4);       /* Glide's ARGB */

            for (int i = 0; i < n; i++)
                verts[i].rgba = ((c >> 16) & 0xff) | (c & 0xff00) | ((c & 0xff) << 16) | (c & 0xff000000u);
        }
        break;
    default:
        break;
    }
}

} // namespace

/*
 * The shell's copy of hgvk.c's Render (see the top) with i76draw's placement: the corners read as hgvk reads them (each
 * its own colour for COMBINE_ITERATED triangles, as hgvk reads them again), combined, clipped to the view's box and
 * moved into it, then a triangle fan. The line modes (0x12, 0x13) draw nothing here: the shell's outline lines go
 * through 1.2's own line drawer (lib3d_render.cpp, 0x10045d6b) to ShellRender_Run, its two-corner lines to
 * ShellRender_Pixels.
 */
int ShellRender_Polygon(int mode, const void *sizes, const void *verts, int count, const void *tex)
{
    const uint8_t *src = static_cast<const uint8_t *>(verts);
    const ModeInfo *m;
    HgvkTexture *texture = nullptr;
    float left, top, w, h;
    int vblend, flat, n, out = 0;

    if (!Vk_IsReady() || mode < 0 || mode >= MODE_COUNT || count <= 0 || verts == nullptr || sizes == nullptr)
        return 0;
    if (!I76drawDraws(mode))
        return 0;
    m = &kModes[mode];
    if (m->topology != HGVK_TRIANGLES || count < 3)
        return 0;
    left = (float)Get32(sizes, 0x10);
    top = (float)Get32(sizes, 0x14);
    w = (float)(Get32(sizes, 0x18) - Get32(sizes, 0x10));
    h = (float)(Get32(sizes, 0x1c) - Get32(sizes, 0x14));
    if (m->textured) {
        texture = GetTexture(tex, m->keyed);
        if (texture == nullptr)
            return 1;
    }
    vblend = m->blend && !(texture != nullptr && Vk_TextureHasAlpha(texture));
    if (!ReservePoly(count + 8))
        return 0;
    flat = m->flat && kCombine[mode] != COMBINE_ITERATED;
    for (int i = 0; i < count; i++)
        ReadVertex(&g_poly[i], src + (size_t)i * kVertexStride, vblend, flat, src);
    Combine(mode, g_poly, count, tex);

    n = ClipPolygon(count, w, h);
    if (n < 3)
        return 0;
    if (!Reserve(&g_scratch, &g_scratchCap, (n - 2) * 3))
        return 0;
    for (int i = 0; i < n; i++) {
        g_poly[i].x += left;
        g_poly[i].y += top;
    }
    for (int i = 1; i + 1 < n; i++) {
        g_scratch[out++] = g_poly[0];
        g_scratch[out++] = g_poly[i];
        g_scratch[out++] = g_poly[i + 1];
    }
    /* as hgvk.c Render: a texture with alpha is not colour-keyed; sampler bit 0 clamp (bit 1 linear: off, see the
       top); painter's order off (see the top) */
    Vk_AddDraw(m->topology, m->blend, m->clamp ? 1 : 0, Vk_TextureHasAlpha(texture) ? 0 : m->keyed, 0, texture,
               g_scratch, out);
    return 0;
}

/*
 * 1.2's 0x1017eb6c (a pixel) and 0x1017ed1d (a line), which wrote into the 8-bit picture: the corners (whole pixels)
 * moved by the drawing surface record's left and top and kept in its box and the picture's, both ends included; drawn
 * here as hgvk points / lines of each corner's own colour (hgvk.c's COMBINE_KEEP), at the pixels' centres.
 */
void ShellRender_Pixels(int mode, const void *screen, const void *verts, int count)
{
    const uint8_t *src = static_cast<const uint8_t *>(verts);
    const ShellView *box = static_cast<const ShellView *>(screen);
    const ShellSurface *image;
    int32_t x0, y0, x1, y1, offX, offY;
    int out = 0;

    if (!Vk_IsReady() || verts == nullptr || screen == nullptr || count <= 0)
        return;
    if (mode != MODE_POINTS && !(mode == MODE_LINES_FLAT && count == 2))
        return;
    image = box != nullptr ? box->surface : nullptr;
    if (image == nullptr || image->maxX < 0 || image->maxY < 0)
        return;     /* 1.2: -1 */
    offX = box->x0;
    offY = box->y0;
    x0 = offX < 1 ? 0 : offX;
    y0 = offY < 1 ? 0 : offY;
    x1 = box->x1 < image->maxX ? box->x1 : image->maxX;
    y1 = box->y1 < image->maxY ? box->y1 : image->maxY;
    if (x1 < x0 || y1 < y0)
        return;     /* 1.2: -2 */
    if (!Reserve(&g_scratch, &g_scratchCap, count))
        return;
    for (int i = 0; i < count; i++) {
        const uint8_t *v = src + (size_t)i * kVertexStride;

        ReadVertex(&g_scratch[i], v, 0, mode == MODE_LINES_FLAT, mode == MODE_LINES_FLAT ? src : v);
        g_scratch[i].x = std::nearbyint(g_scratch[i].x) + (float)offX;
        g_scratch[i].y = std::nearbyint(g_scratch[i].y) + (float)offY;
    }
    if (mode == MODE_POINTS) {
        for (int i = 0; i < count; i++) {
            HgvkVertex p = g_scratch[i];

            if (p.x < (float)x0 || p.x > (float)x1 || p.y < (float)y0 || p.y > (float)y1)
                continue;
            PixelCentre(&p);
            g_scratch[out++] = p;
        }
        if (out > 0)
            Vk_AddDraw(HGVK_POINTS, 0, 0, 0, 0, nullptr, g_scratch, out);
        return;
    }
    if (!ClipSegment(&g_scratch[0], &g_scratch[1], (float)x0, (float)y0, (float)x1, (float)y1))
        return;
    PixelCentre(&g_scratch[0]);
    PixelCentre(&g_scratch[1]);
    Vk_AddDraw(HGVK_LINES, 0, 0, 0, 0, nullptr, g_scratch, 2);
}

/*
 * The run of 1.2's line drawer 0x1017ed1d (the picked part's outline, lib3d_render.cpp 0x10045d6b): the renderer
 * vertices are its pixels, already placed and clipped (gfx.h Gfx_LineRun); each drawn as an hgvk point of corner 0's
 * colour (as the flat modes read it) at the pixel's centre, so exactly 1.2's pixels are lit, in painter's order (no
 * depth test or write): 1.2 wrote these pixels over whatever the picture held, in the order drawn.
 */
void ShellRender_Run(const void *verts, int count)
{
    const uint8_t *src = static_cast<const uint8_t *>(verts);

    if (!Vk_IsReady() || verts == nullptr || count <= 0)
        return;
    if (!Reserve(&g_scratch, &g_scratchCap, count))
        return;
    for (int i = 0; i < count; i++) {
        ReadVertex(&g_scratch[i], src + (size_t)i * kVertexStride, 0, 1, src);
        PixelCentre(&g_scratch[i]);
    }
    Vk_AddDraw(HGVK_POINTS, 0, 0, 0, 1, nullptr, g_scratch, count);
}
