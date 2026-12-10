/* The screen: its mode, sizes, the line and drawing surfaces, the display rectangle, the HUD font (were HGSIM.DLL
   .data). */
#ifndef HG_SIM_DATA_SCREEN9_H
#define HG_SIM_DATA_SCREEN9_H


#include <stddef.h>
#include <stdint.h>
#include "../view/screen_types.h"

struct ScreenMode;
typedef struct Screen {
    struct ScreenMode *modeRecord;  /* the screen mode record (width, height) */
    uint32_t height;
    uint32_t refresh;  /* the renderer's slot 0x20 runs after the frame when set */
    uint8_t pad0c[0x8];   /* 1.2: two words (1.0 had four) */
    uint32_t lineSurface;  /* the surface record the lines are drawn on (8 words) */
    uint32_t lineWidth1;
    uint32_t lineHeight1;
    uint8_t pad28[0x4];
    uint32_t lineLeft;
    uint32_t lineTop;
    uint32_t lineRight;
    uint32_t lineBottom;
    uint32_t lastY;  /* the height - 1 */
    uint32_t pixelCount;  /* width * height */
    uint32_t width;
    uint8_t pad48[0x14];
    ScreenRect pane;   /* the drawing pane: the image it draws into (rect, below) and the clip rectangle */
    uint32_t lastX;  /* the width - 1 */
    int32_t centreX;
    int32_t centreY;
    GfxImage rect;     /* the screen's image (pixels, width - 1, height - 1) */
    void *rectHeader;  /* with rect, the GfxScreenImage Gdi_SetupBitmap fills: the bitmap header (never read) */
    uint32_t rectWord;  /* cleared by Gdi_SetupBitmap */
    uint8_t pad90[0xc];
    uint8_t order[800];  /* the sorted index list */
} Screen;
/* rect, rectHeader and rectWord are laid out as a GfxScreenImage on every target */
typedef char ScreenImageLayout[offsetof(Screen, rectHeader) - offsetof(Screen, rect) == offsetof(GfxScreenImage, header) &&
                               offsetof(Screen, rectWord) - offsetof(Screen, rect) == offsetof(GfxScreenImage, word10) ? 1 : -1];
extern Screen g_screen;  /* (was 0x109e3da4) */
typedef struct HudFont {
    const char *image;  /* the HUD font image's name */
    uint8_t pad04[0x18];  /* 1.2: the style at +0x1c */
    uint8_t style[256];  /* the HUD text style (the colour at +0xe) and the text it builds */
} HudFont;
/* the style byte that holds the text colour */
#define HUD_STYLE_COLOUR 0xe
extern HudFont g_hudFont;  /* (was 0x109b9900) */

#endif
