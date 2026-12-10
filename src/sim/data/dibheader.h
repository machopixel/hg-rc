/* The bitmap header the game fills for its window bitmap (g_bitmapHeader; Dib_InitHeader): the layout of a Windows
   BITMAPINFOHEADER, 0x28 bytes. */
#ifndef HG_SIM_DATA_DIBHEADER_H
#define HG_SIM_DATA_DIBHEADER_H

#include <stddef.h>
#include <stdint.h>

typedef struct DibHeader {
    uint32_t size;              /* +0x0: 0x28 */
    uint32_t width;             /* +0x4 */
    uint32_t height;            /* +0x8: minus the height (top-down rows) */
    uint16_t planes;            /* +0xc: 1 */
    uint16_t bitCount;          /* +0xe: 8 */
    uint32_t compression;       /* +0x10 */
    uint32_t sizeImage;         /* +0x14 */
    uint32_t xPelsPerMeter;     /* +0x18 */
    uint32_t yPelsPerMeter;     /* +0x1c */
    uint32_t clrUsed;           /* +0x20 */
    uint32_t clrImportant;      /* +0x24 */
} DibHeader;

typedef char DibHeader_Size[sizeof(DibHeader) == 0x28 ? 1 : -1];
typedef char DibHeader_clrUsed_At[offsetof(DibHeader, clrUsed) == 0x20 ? 1 : -1];

#endif
