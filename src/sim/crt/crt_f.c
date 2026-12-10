#include "crt_c.h"
#include "../util/access.h"
#include <stdarg.h>
#include "../../platform/plat.h"
#include "crt_f_2.h"
#include "fmt_double.h"
#include "hg_format.h"
#include "crt_f.h"
#include "crt_get_2.h"
#include "../data/crt.h"
#include "../data/records10.h"


// FUNCTION: HGSIM 0x100fe310
int __cdecl Crt_FlushAll(int mode)
{
    int done = 0;
    int failed = 0;
    int i;

    for (i = 0; i < g_crtStreamCount; i++) {
        void *stream = g_crtStreams[i];
        uint8_t flags;

        if (stream == 0)
            continue;
        flags = U8(stream, 0xc);
        if ((flags & 0x83) == 0)
            continue;
        if (mode == 1) {
            if (Crt_FFlush(stream) != -1)
                done++;
        } else if (mode == 0 && (flags & 2) != 0) {
            if (Crt_FFlush(stream) == -1)
                failed = -1;
        }
    }
    return mode == 1 ? done : failed;
}

// FUNCTION: HGSIM 0x100fe450
int __cdecl Crt_FScanF(CrtStream *a, const char *b, ...)
{
    va_list rest;
    char *text;
    uint32_t size = 0, cap = 0x1000, got;
    int result;

    /* C runtime replacement, formatting: the rest of the stream (read with fread, in the stream's mode) scanned by
     * SDL_vsscanf. The stream is read to its end, not only as far as the format needs. */
    text = (char *)Heap_Malloc(cap + 1);
    if (text == NULL)
        return -1;
    while ((got = Crt_FRead(text + size, 1, cap - size, a)) != 0) {
        size += got;
        if (size == cap) {
            char *more = (char *)Heap_Realloc(text, cap * 2 + 1);

            if (more == NULL)
                break;
            text = more;
            cap *= 2;
        }
    }
    text[size] = 0;
    va_start(rest, b);
    result = size == 0 ? -1 : hg_vscan(text, b, rest);
    va_end(rest);
    Heap_FreeBlock((void *)text);
    return result;
}

// FUNCTION: HGSIM 0x100fe770
char *__cdecl Stream_ReadLine(char *buf, int n, CrtStream *f)
{
    char *p = buf;

    if (n <= 0)
        return 0;
    while (--n != 0) {
        uint32_t left = (uint32_t)f->cnt - 1;
        int c;

        f->cnt = (int32_t)(left);
        if ((int32_t)left >= 0) {
            uint8_t *src = f->ptr;

            c = *src;
            f->ptr = src + 1;
        } else {
            c = Crt_FilBuf(f);
        }
        if (c == -1) {
            if (p == buf)
                return 0;
            break;
        }
        *p++ = (char)c;
        if ((uint8_t)c == '\n')
            break;
    }
    *p = 0;
    return buf;
}
