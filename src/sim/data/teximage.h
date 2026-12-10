/* Texture images and their frame entries:
   - a .TEX image (1.2's, 3D mode): TexHeader (0xc bytes), paletteCount palette entries of 4 bytes, the pixels;
   - a 1.0 image: PlainImage (width, height), the pixels from +4 (the game palette);
   - a frame entry of the texture name table (W31_NAME, 0x1c bytes): its name, value, kind and loaded image.
   atNNN: meaning not clear yet. */
#ifndef HG_SIM_DATA_TEXIMAGE_H
#define HG_SIM_DATA_TEXIMAGE_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
typedef struct TexHeader {
    uint8_t at000[6];
    int16_t width;          /* +0x6 */
    int16_t height;         /* +0x8 */
    int16_t paletteCount;   /* +0xa */
} TexHeader;

typedef struct PlainImage {
    int16_t width;
    int16_t height;
} PlainImage;

typedef struct TexFrame {
    char name[0x12];
    int16_t value;          /* +0x12 */
    uint32_t kind;          /* +0x14: W31_KIND_TEX for a .TEX image, else 0 */
    uint8_t *image;         /* +0x18: the loaded image, 0 none */
} TexFrame;
#pragma pack(pop)

typedef char TexHeader_Size[sizeof(TexHeader) == 0xc ? 1 : -1];
typedef char PlainImage_Size[sizeof(PlainImage) == 4 ? 1 : -1];
typedef char TexFrame_image_At[offsetof(TexFrame, image) == 0x18 ? 1 : -1];
#if UINTPTR_MAX == 0xffffffffu
typedef char TexFrame_Size[sizeof(TexFrame) == 0x1c ? 1 : -1];
#endif

#define TEXH(p) ((const TexHeader *)(const void *)(p))
/* a .TEX image's palette and pixels */
#define TEX_PALETTE(p) ((uint8_t *)(p) + sizeof(TexHeader))
#define TEX_PIXELS(p) (TEX_PALETTE(p) + TEXH(p)->paletteCount * 4)
#define PIMG(p) ((const PlainImage *)(const void *)(p))
/* a 1.0 image's pixels */
#define PIMG_PIXELS(p) ((uint8_t *)(p) + sizeof(PlainImage))
#define TFRAME(p) ((TexFrame *)(void *)(p))

#endif
