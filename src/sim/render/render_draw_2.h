/*
 * The renderer group of HGSIM.DLL.
 */
#ifndef HG_SIM_RENDER_W22_H
#define HG_SIM_RENDER_W22_H

#include "../data/attach.h"
#include "../util/access.h"
#include <stdint.h>
#include "../data/drawsort.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Draws entry idx (0 .. [0x1017d1c8] - 1) of the 0x34-byte draw-item table 0x101c57e0, by its kind +4:
 * - kind 1 (with [0x1014d1d8] set): the object +8, skipped when it is the player's ([0x1017b8c8] at +4) and
 *   [0x1015ef0c] is set. An object of type 1 or 9 (+0) whose position +0x58..+0x60, projected by View_TransformPoint, lies
 *   beyond the depth [0x1012bab0] (or any type 9), and whose model +0x48 has a sprite +0x8c, is drawn as that sprite
 *   (Render_ClipSquare with the entry's +0x14..+0x1c and the sprite's half size +0x50); otherwise the model is drawn with
 *   Scene_DrawNode(entry, model);
 * - kinds 2 and 6: drawn by 0x100ac9ab(entry) when 0x100585c4(-1) answers non-zero.
 */
void __cdecl Render_DrawItem(int32_t idx);

/*
 * Hands the queued polygon rec to the display: its +0 (signed word) vertex pointers from +0x10 are copied into the
 * plugin vertex array 0x101c9ec0 (0x24 bytes each: x / y as floats of the vertex's integer screen +0x18 / +0x1c, z
 * +8, light +0x3c at +0x10, u / v +0x20 / +0x24 at +0x1c / +0x20, the byte +0x2b in the top of +0x18). Then:
 * - one vertex and [0x1014cb00] set: a point through the graphics library 0x100e84f0 (unless the colour word +2 is
 *   0x1000);
 * - two vertices and [0x1014cafc] set: a line through 0x100ef727 (accelerated, the colour through the table
 *   0x101659e0) or 0x100e86a1;
 * - otherwise the driver's polygon slot [0x1014cb4c](count, vertices, flags), by the display kind [0x1014cb1c]:
 *   0 also draws 0x1009fada when bit 0 of +0xc is set, 1 draws the plain kinds twice (flags 0xf0, then flags with
 *   0xa000), 4 skips the colour 0x10, others add 0xa000 to the flags.
 * The library functions are plain cdecl.
 */
void __cdecl Render_SubmitPolygon(DrawRecord *rec);

/*
 * The display driver's polygon routine (the slot [0x1014cb4c]): count plugin vertices (0x24 bytes) drawn by the kind
 * flags & 0xf000:
 * - 0 (flat colour flags & 0xff) and 0x1000 (Gouraud, colour +0x10 of each vertex plus flags & 0xf0): the colour
 *   bytes +0x14..+0x16 from the palette 0x10185760 scaled by [0x10143fdc..fe4] >> 8, +0x10 0xff (and +0x18
 * 0xff000000 for kind 0), then the renderer [0x109e3d30] in mode 0xd (the software side is gone);
 * - 0x4000: fog in +0x10 ((u32)+0x10 / [0x1012ba14] * [0x1012ba18] + [0x1012ba20], truncated; 0xff minus that unless
 *   [0x1017d108]), then mode 0xd;
 * - 0xa000: lines, accelerated with [0x1017b948] (mode 0x10) or through 0x100a2b8c round the polygon;
 * - 0x2000 / 0x7000 / 0xb000..0xe000: 0x10006744(colour, count, vertices, 1 for 0xb000.., else 0) with [0x1014caf4];
 *   0x5000 / 0x6000: 0x10006609 (0x6000 with [0x1014cb34] set to 1 around it); 0x3000: 0x10098f30(flags, count,
 *   vertices, -1); 0x8000 / 0x9000: 0x10090f17 / 0x100ad96e (flags & 0xfff).
 *
 * Deviations: the record handed to the renderer as its texture argument has 0 where the
 * original never writes it (neither renderer reads that argument in modes 0xd and 0x10); the fourth of the seven
 * arguments the original pushes to 0x10006609 is its never-written local [ebp-4], 0 here (0x10006609 reads three).
 */
struct DrawVertex;
void __cdecl Render_DriverPolygon(int32_t count, struct DrawVertex *verts, uint32_t flags);

/*
 * The star of an item (the 0x34-byte draw-item entry: position +0x14..+0x1c, size +0x2c, each truncated): four
 * 4-vertex fans of 0x58-byte clip vertices drawn by 0x100ac738, each from the centre (u 24.0) to three points at the
 * size s or s + s / 2 (u 16.0) in the x / z plane. [0x101c9ea8] is cleared first.
 * The original never writes the clip vertices' +0..+8 and +0x31..+0x57; they are 0 here.
 */
void __cdecl Render_DrawItemStar(AttachItem *item);

/*
 * The sky band (with the sky texture name [0x1017d0b0] set): four 0x58-byte clip vertices around the camera
 * [0x1014cae0], from its heading +0xc (wrapped into [0x1012ba28] .. [0x1012ba30]) and pitch ([0x1012ba2c] - +0x10)
 * through Math_SinTable, at the radius [0x1014c9c8], the top [0x1012ba38] above and the bottom [0x1012ba3c] below the
 * camera height +4; u / v from the position past the cell [0x1014c9e8] boundary below the nearest corner plus the
 * scroll [0x1017d104] (advanced, as [0x1014c9f4], by [0x1015dc80] * [0x1014c9f8] / [0x1012ba40] and reset at
 * [0x1012ba44]); then the camera position is added, the band clipped by Render_ClipPolygon with [0x1014cb34] cleared
 * and drawn by 0x100a0339 with the sky texture (loaded once by 0x100ba7d5 into [0x1017d100]).
 * The original never writes the clip vertices' +0..+8 (nothing reads them): 0 here.
 */
void __cdecl Render_DrawSky(void);

/*
 * The view background: the horizon test of the four screen corners ([0x10185bd0] / [0x10185bec] left / right,
 * [0x10185bf0] / [0x10185be0] top / bottom) by 0x10052e60 picks one of 16 cases; the sky ([0x10138c74], with
 * [0x1014cb04]) and the ground ([0x10138c78] with [0x1014cb08], else 0) are drawn as quads / triangles / pentagons
 * (0x100a291d / 0x100a29da / 0x100a2823) split where the horizon crosses the edges (0x10052f3a / 0x10052edc). With
 * [0x1014cb0c] some cases also give a haze band (its width and depth from the view matrix through 0x1005fbb0),
 * drawn with [0x1014caec] (unless [0x1017d0ac]) through the renderer in mode 2 with the haze texture (loaded once
 * into [0x1017d0fc]) or the driver's polygon slot [0x1014cb4c]. With the sky flag +0x38 of [0x1015d1b8] it then
 * draws the sky band (Render_DrawSky).
 * The original never writes the haze vertices' alpha bytes: 0 here (unread in modes 2 / 0xd).
 */
void __cdecl Render_DrawBackground(void *view);
int __cdecl Render_DrawMarkerQuad(FxPtr obj);

#endif
