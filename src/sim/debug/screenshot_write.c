#include "../misc/filerec_copy.h"
#include "../gear/gearflags_bit10.h"
#include "../gfx/resource_load.h"
#include "../util/access.h"
#include "../gfx/pixel_split.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../gear/gearstat_weighted.h"
#include "../data/files.h"
#include "../data/menu.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "screenshot_write.h"
#include "../render/pixel_split.h"
static const char g_modeWriteShot[4] = "w+b";  /* "w+b" (was 0x1013b2cc) */

/*
 * Writes a 16-bit uncompressed TGA (type 2, 16 bits per pixel, top-left origin) of width x height pixels;
 * every pixel word goes through Pixel_Split (to 8:8:8) and is packed again as 5:5:5. stride is in bytes.
 */
// FUNCTION: HGSIM 0x100472af
/* the TGA file header (18 bytes, little-endian, packed) */
#pragma pack(push, 1)
typedef struct TgaHeader {
    uint8_t idLength;           /* +0x0 */
    uint8_t colourMapType;      /* +0x1 */
    uint8_t imageType;          /* +0x2: 2 true-colour */
    uint8_t colourMap[5];       /* +0x3: [4] the map entry size */
    uint16_t originX;           /* +0x8 */
    uint16_t originY;           /* +0xa */
    uint16_t width;             /* +0xc */
    uint16_t height;            /* +0xe */
    uint8_t bitsPerPixel;       /* +0x10 */
    uint8_t descriptor;         /* +0x11: 0x20 top-down */
} TgaHeader;
#pragma pack(pop)
typedef char TgaHeader_Size[sizeof(TgaHeader) == 0x12 ? 1 : -1];

int __cdecl Screenshot_WriteTga(const char *name, int32_t width, int32_t height, int32_t stride, const uint8_t *pixels)
{
    TgaHeader hdr;
    uint32_t pixel;
    const uint8_t *p;
    CrtStream *f;
    int32_t x, y;

    f = Crt_FOpen(name, g_modeWriteShot);
    if (f == 0)
        return -1;
    Mem_Fill(&hdr, 0, sizeof(hdr));
    hdr.idLength = 0;
    hdr.colourMap[4] = 0x10;
    hdr.originX = 0;
    hdr.originY = 0;
    hdr.width = (uint16_t)width;
    hdr.height = (uint16_t)height;
    hdr.bitsPerPixel = 0x10;
    hdr.descriptor = 0x20;
    hdr.imageType = 2;
    Crt_FWrite(&hdr, 1, sizeof(hdr), f);
    for (y = 0; y < height; y++) {
        p = pixels;
        for (x = 0; x < width; x++) {
            pixel = Pixel_Split(U16(p, 0));
            pixel = ((pixel >> 19) & 0x1f) << 10 | ((pixel >> 11) & 0x1f) << 5 | ((pixel >> 3) & 0x1f);
            Crt_FWrite(&pixel, 2, 1, f);
            p += 2;
        }
        pixels += stride;
    }
    Crt_FClose(f);
    return 0;
}
