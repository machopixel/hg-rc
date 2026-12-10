/* Screen points and rectangles, as the view helpers (viewrect.c) take them. Before, the helpers took int32_t pointers,
   so a single int could be passed where a point was read and
   written: Cockpit_Setup passed one int to Rect_ScalePoint, whose second write landed on the saved frame pointer (the
   crash). With these types, a pointer to anything else does not compile without a cast.
   Layouts as the original's data holds them; the sizes are checked below. */
#ifndef HG_SIM_VIEW_SCREEN_TYPES_H
#define HG_SIM_VIEW_SCREEN_TYPES_H

#include <stdint.h>

#include <stddef.h>
/* A byte offset worked out in 32 bits (as 1.2 does, wrapping), added to a pointer as a signed distance: a negative
   offset must step back also where a pointer is wider than 32 bits. */
#define HG_OFF32(u) ((ptrdiff_t)(int32_t)(uint32_t)(u))

/* a point in screen pixels or in 16.16 fractions of a rect (the helpers say which) */
typedef struct ScreenPoint {
    int32_t x, y;
} ScreenPoint;
typedef char ScreenPointSize[sizeof(ScreenPoint) == 8 ? 1 : -1];

/* a rectangle: four corners after a first word that is not a coordinate. In a pane (the drawing code's rect, a HUD
   panel's pane, g_shapePane) that word points to the image it draws into (GfxImage); the rect helpers never read it,
   except View_CenterRect, which copies the record. */
struct GfxImage;
typedef struct ScreenRect {
    struct GfxImage *image;
    int32_t left, top, right, bottom;
} ScreenRect;
#if UINTPTR_MAX == 0xffffffffu
typedef char ScreenRectSize[sizeof(ScreenRect) == 0x14 ? 1 : -1];
#endif

/* the image a pane draws into (a pane's first word points to it; Gdi_SetupBitmap fills one): its pixels, then its
   width - 1 and height - 1 (the clip limits of every gfx routine). The words after +8 are not read by the drawing
   code. */
typedef struct GfxImage {
    uint8_t *pixels;
    int32_t maxX, maxY;
} GfxImage;
#if UINTPTR_MAX == 0xffffffffu
typedef char GfxImageSize[sizeof(GfxImage) == 0xc ? 1 : -1];
#endif
/* the screen's image as Gdi_SetupBitmap fills it (g_screen.rect and the two words after it): the image, then the
   bitmap header it presents (never read) and a word it clears */
typedef struct GfxScreenImage {
    GfxImage image;
    void *header;
    uint32_t word10;
} GfxScreenImage;
#if UINTPTR_MAX == 0xffffffffu
typedef char GfxScreenImageSize[sizeof(GfxScreenImage) == 0x14 ? 1 : -1];
#endif
/* the image of a pane */
#define GFX_IMAGE(pane) ((pane)->image)
/* a pane / rect held as a dword or a byte pointer (a record field, a g_screen word) */

/* Until the records and data that hold points and rects are typed themselves (later), callers reach them through
   these. _OF takes a named object (an array or a struct) and does not compile unless the object has exactly the
   size of a point / rect, so a single int (or a pointer) cannot pass for one; _AT takes a record pointer and a byte
   offset, where the size cannot be checked: the place says it is a field of that record. */
#define SCREEN_SIZE_CHECK(obj, size) (0 * sizeof(char[sizeof(obj) == (size) ? 1 : -1]))
#define SCREEN_POINT_OF(obj) ((ScreenPoint *)(void *)&(obj) + SCREEN_SIZE_CHECK(obj, sizeof(ScreenPoint)))
#define SCREEN_RECT_OF(obj) ((ScreenRect *)(void *)&(obj) + SCREEN_SIZE_CHECK(obj, sizeof(ScreenRect)))
#define SCREEN_POINT_AT(p, off) ((ScreenPoint *)(void *)((uint8_t *)(uintptr_t)(p) + (off)))
#define SCREEN_RECT_AT(p, off) ((ScreenRect *)(void *)((uint8_t *)(uintptr_t)(p) + (off)))

#endif
