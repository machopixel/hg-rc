/* The records of a .WTB geometry file as Wtb_ReadObject reads them: the 0x20-byte object header, then vertexCount
   0x2c-byte vertices, then polyCount polygons of 0x38 bytes
   (up to 4 corners) or 0x3e bytes (more). Packed: the polygon's doubles sit at odd offsets. atNNN: not read. */
#ifndef HG_SIM_DATA_WTBFILE_H
#define HG_SIM_DATA_WTBFILE_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
typedef struct WtbHeader {
    uint32_t magic;             /* +0x0: g_wtbMagic */
    int32_t checksum;           /* +0x4: of the geometry (W12W_Fold sums) */
    uint8_t name[0x10];         /* +0x8: negated bytes when the first is above 0x80 */
    int16_t vertexCount;        /* +0x18 */
    int16_t polyCount;          /* +0x1a */
    int16_t kind;               /* +0x1c: 1 or 2 (g_wtb.kind1 / 2), bits 0x3000 aside */
    uint16_t at01e;
} WtbHeader;

typedef struct WtbVertex {
    float pos[3];               /* +0x0: scaled by g_wtb.scale, moved by g_wtbOffset* */
    double normal[3];           /* +0xc: negated */
    union {
        uint32_t u32;           /* the model vertex's uv[0] */
        float f32;              /* in the checksum */
        uint8_t b[4];           /* b[1..3]: red, green, blue */
    } word24;                   /* +0x24 */
    union {
        uint32_t u32;           /* the model vertex's uv[1] */
        float f32;              /* in the checksum */
    } word28;                   /* +0x28 */
} WtbVertex;

typedef struct WtbPoly {
    char material[0x10];        /* +0x0: the material's look-up name (upper-cased) */
    uint16_t sum10;             /* +0x10: in the checksum */
    uint8_t at012;
    uint8_t rgb[3];             /* +0x13: written: the material's colour (kind-4 materials) */
    double normal[3];           /* +0x16: negated */
    uint16_t count;             /* +0x2e: corners */
    uint16_t corners[4];        /* +0x30: vertex indices; 7 of them (0x3e bytes) past 4 corners */
} WtbPoly;
#pragma pack(pop)

#define WF_AT(type, member, off) typedef char type##_##member##_At[offsetof(type, member) == (off) ? 1 : -1]
WF_AT(WtbHeader, vertexCount, 0x18);
WF_AT(WtbHeader, kind, 0x1c);
typedef char WtbHeader_Size[sizeof(WtbHeader) == 0x20 ? 1 : -1];
WF_AT(WtbVertex, normal, 0xc);
WF_AT(WtbVertex, word24, 0x24);
WF_AT(WtbVertex, word28, 0x28);
typedef char WtbVertex_Size[sizeof(WtbVertex) == 0x2c ? 1 : -1];
WF_AT(WtbPoly, sum10, 0x10);
WF_AT(WtbPoly, rgb, 0x13);
WF_AT(WtbPoly, normal, 0x16);
WF_AT(WtbPoly, count, 0x2e);
WF_AT(WtbPoly, corners, 0x30);
typedef char WtbPoly_Size[sizeof(WtbPoly) == 0x38 ? 1 : -1];
#undef WF_AT

/* the corner k of a polygon (k may pass 3 in a 0x3e-byte polygon) */
#define WTB_CORNER(p, k) (*(uint16_t *)(void *)((uint8_t *)&(p)->corners + (uint32_t)(k) * 2u))

#endif
