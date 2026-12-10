#include "../hud/gfx_draw_2.h"
#include "../data/shape.h"
#include "../view/screen_types.h"
#include "gfx_int.h"
#include "../util/access.h"
#include "../data/gfxdata.h"
#include "gfx_encode.h"

/*
 * The shape encoder's state (DLL data): [0x1015365d] the output (0: only measure), [0x10153661] the pending
 * transparent count, [0x10153665] the current row's start, [0x10153669] the source position after the current
 * packet, [0x1015366d] the output position, [0x10153671] the source position, [0x10153685] / [0x10153689] /
 * [0x1015368d] / [0x10153691] the bounding box (x0, y0, x1, y1).
 */
#define ENC_OUT g_gfxEncoder.out
#define ENC_SKIP g_gfxEncoder.skip
#define ENC_ROW g_gfxEncoder.row
#define ENC_END g_gfxEncoder.end
#define ENC_DST g_gfxEncoder.dst
#define ENC_SRC g_gfxEncoder.src
#define ENC_X0 g_gfxEncoder.x0
#define ENC_Y0 g_gfxEncoder.y0
#define ENC_X1 g_gfxEncoder.x1
#define ENC_Y1 g_gfxEncoder.y1

/* The pending transparent cells as skip packets {1, count} of at most 255. */
static void W37_EncodeSkips(uint8_t **dst, const uint8_t **src)
{
    int32_t n = ENC_SKIP, k;

    if (n == 0)
        return;
    do {
        k = n < 0xff ? n : 0xff;
        n -= k;
        if (ENC_OUT != 0) {
            (*dst)[0] = 1;
            (*dst)[1] = (uint8_t)k;
        }
        *dst += 2;
        *src += k;
    } while (n != 0);
    ENC_SKIP = 0;
}

/* The packet's cell count (the source up to [0x10153669] less `back` cells) and the box's x range. */
static int32_t W37_EncodeSpan(const uint8_t *src, int32_t back, int32_t xpos, int32_t *grew)
{
    int32_t n = DIFF((int32_t)(ENC_END - src), back);
    int32_t x = ADD(xpos, (int32_t)(src - ENC_ROW));

    if (x < ENC_X0)
        ENC_X0 = x;
    x = DIFF(ADD(x, n), 1);
    *grew = x > ENC_X1;
    if (*grew)
        ENC_X1 = x;
    return n;
}

// FUNCTION: HGSIM 0x100eae93
void __cdecl Gfx_EncodePacket(int32_t mode, int32_t back, int32_t xpos)
{
    uint8_t *dst = ENC_DST;
    const uint8_t *src = ENC_SRC;
    int32_t n, k, grew;

    switch (mode) {
    case 0:                             /* row start */
        ENC_SKIP = 0;
        src = ENC_END;
        break;
    case 2:                             /* a run of equal cells: {count * 2, cell} */
        W37_EncodeSkips(&dst, &src);
        n = W37_EncodeSpan(src, back, xpos, &grew);
        if (grew && n == 0)
            break;
        do {
            k = n < 0x7f ? n : 0x7f;
            if (ENC_OUT != 0) {
                dst[0] = (uint8_t)(k + k);
                dst[1] = src[0];
            }
            dst += 2;
            src += k;
            n -= k;
        } while (n != 0);
        break;
    case 1:                             /* different cells: {count * 2 + 1, cells} */
        W37_EncodeSkips(&dst, &src);
        n = W37_EncodeSpan(src, back, xpos, &grew);
        if (grew && n == 0)
            break;
        do {
            uint32_t j;

            k = n < 0x7f ? n : 0x7f;
            if (ENC_OUT != 0) {
                dst[0] = (uint8_t)(k + k + 1);
                dst++;
                for (j = 0; j < (uint32_t)k; j++)
                    *dst++ = *src++;
            } else {
                dst++;
                src += k;
                dst += k;
            }
            n -= k;
        } while (n != 0);
        break;
    case 3:                             /* transparent cells, kept pending */
        ENC_SKIP = DIFF((int32_t)(ENC_END - src), back);
        break;
    case 4:                             /* row end */
        if (ENC_OUT != 0)
            dst[0] = 0;
        dst++;
        break;
    }
    ENC_DST = dst;
    ENC_SRC = src;
}

// FUNCTION: HGSIM 0x100ead0a
void __cdecl Gfx_EncodeRow(uint32_t count, uint32_t key, int32_t xpos)
{
    const uint8_t *src = ENC_ROW;
    uint8_t cur, k = (uint8_t)key;
    uint32_t n = count;
    int32_t state;
    int differ;

/* The next cell: `differ` when it differs from the last one, which it then becomes. */
#define NEXT()                                                                                                     \
    do {                                                                                                           \
        uint8_t b_ = *src++;                                                                                       \
        n--;                                                                                                       \
        differ = b_ != cur;                                                                                        \
        cur = b_;                                                                                                  \
    } while (0)
#define EMIT(mode_, back_)                                                                                         \
    do {                                                                                                           \
        ENC_END = src;                                                                                             \
        Gfx_EncodePacket((mode_), (back_), xpos);                                                                      \
    } while (0)

    ENC_END = src;
    Gfx_EncodePacket(0, 0, xpos);
    state = 5;
    if (n == 0)
        goto end;
    cur = *src++;
    n--;
    if (cur == k)
        goto skip;
literal:
    state = 1;
    if (n == 0)
        goto end;
    NEXT();
    if (!differ)
        goto run;
    if (cur == k) {
        EMIT(1, 1);
        goto skip;
    }
    for (;;) {
        if (n == 0)
            goto end;
        NEXT();
        if (cur == k) {
            EMIT(1, 1);
            goto skip;
        }
        if (differ)
            continue;
        if (n == 0)
            goto end;
        NEXT();
        if (cur == k) {
            EMIT(1, 1);
            goto skip;
        }
        if (differ)
            continue;
        EMIT(1, 3);                     /* three equal cells end the literal */
        break;
    }
run:
    state = 2;
    if (n == 0)
        goto end;
    NEXT();
    if (!differ)
        goto run;
    EMIT(2, 1);
    if (cur != k)
        goto literal;
skip:
    state = 3;
    if (n == 0)
        goto end;
    NEXT();
    if (!differ)
        goto skip;
    EMIT(3, 1);
    goto literal;
end:
    EMIT(state, 0);
    Gfx_EncodePacket(4, 0, xpos);
#undef NEXT
#undef EMIT
}

// FUNCTION: HGSIM 0x100ea9f5
int32_t __cdecl Gfx_EncodeShape(const struct ScreenRect *pane, uint32_t key, int32_t x, int32_t y, uint8_t *out)
{
    GfxImage *window = (GfxImage *)(uintptr_t)pane->image;
    int32_t pitch, cx0, cy0, cx1, cy1, width, row, left, k;
    uint8_t *buffer, *p;

    if (window->maxX < 0 || window->maxY < 0)
        return -1;
    pitch = ADD(window->maxX, 1);
    cx0 = pane->left > 0 ? pane->left : 0;
    cy0 = pane->top > 0 ? pane->top : 0;
    cx1 = pane->right < window->maxX ? pane->right : window->maxX;
    cy1 = pane->bottom < window->maxY ? pane->bottom : window->maxY;
    if (cx1 < cx0 || cy1 < cy0)
        return -2;
    buffer = (uint8_t *)(uintptr_t)window->pixels;
    ENC_OUT = out;
    if (out != 0) {
        SHAPE_W(out)->header = ((uint32_t)pane->right - (uint32_t)pane->left) << 16 | (uint16_t)((uint16_t)pane->bottom - (uint16_t)pane->top);
        SHAPE_W(out)->at004 = (uint32_t)x << 16 | (uint16_t)y;
        SHAPE_W(out)->x0 = 0;
        SHAPE_W(out)->y0 = 0;
        SHAPE_W(out)->x1 = -1;   /* 0xffffffff */
        SHAPE_W(out)->y1 = -1;
    }
    x = ADD(x, pane->left);
    y = ADD(y, pane->top);
    width = DIFF(ADD(cx1, 1), cx0);
    ENC_X0 = 0x7fffffff;
    ENC_Y0 = 0x7fffffff;
    ENC_X1 = -0x7fffffff;
    ENC_Y1 = -0x7fffffff;
    /* the box of the cells that are not `key` (repe scasb from each end of every row) */
    ENC_ROW = buffer + HG_OFF32((uint32_t)cy0 * (uint32_t)pitch + (uint32_t)cx0);
    for (row = cy0; row <= cy1; row++) {
        p = (uint8_t *)ENC_ROW;
        ENC_END = ENC_ROW;
        for (k = 0; k < width && p[k] == (uint8_t)key; k++)
            ;
        if (k < width) {
            left = width - k - 1;       /* the scan's count left */
            if (ENC_Y0 >= row)
                ENC_Y0 = row;
            if (ENC_Y1 <= row)
                ENC_Y1 = row;
            if (DIFF(cx1, left) < ENC_X0)
                ENC_X0 = DIFF(cx1, left);
            ENC_END = ENC_ROW + width - 1;
            for (k = width - 1; p[k] == (uint8_t)key; k--)
                ;
            if (ADD(cx0, k) > ENC_X1)
                ENC_X1 = ADD(cx0, k);
        }
        ENC_ROW += pitch;
    }
    if (out != 0) {
        SHAPE_W(out)->x0 = DIFF(ENC_X0, x);
        SHAPE_W(out)->y0 = DIFF(ENC_Y0, y);
        SHAPE_W(out)->x1 = DIFF(ENC_X1, x);
        SHAPE_W(out)->y1 = DIFF(ENC_Y1, y);
    }
    ENC_DST = (uint8_t *)SHAPE_ROWS(out);   /* the rows follow the header */
    width = DIFF(ADD(ENC_X1, 1), ENC_X0);
    ENC_ROW = buffer + HG_OFF32((uint32_t)ENC_Y0 * (uint32_t)pitch + (uint32_t)ENC_X0);
    for (row = ENC_Y0; row <= ENC_Y1; row++) {
        Gfx_EncodeRow((uint32_t)width, key, cx0);
        ENC_ROW += pitch;
    }
    return (int32_t)(ENC_DST - out);
}
