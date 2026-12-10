#include <stdarg.h>
#include <string.h>
#include "crt_f.h"
#include "crt_c.h"
#include "crt_get.h"
#include "../util/access.h"
#include "crt_f_2.h"
#include "hg_format.h"
#include "crt_ch.h"
#include "../data/crt.h"
#include "../data/records10.h"

/* C runtime replacement, formatting: the text formatted by SDL3's formatter (crt/hg_format.h), then written to the
 * stream (fwrite, with the stream's text mode) inside the original's temporary-buffer bracket. The character count, or
 * -1 when the stream refused some of it. */
static int w7q_vprint(void *stream, const char *format, va_list args)
{
    char small[512];
    char *text = small;
    int n, temp;
    va_list again;

    va_copy(again, args);
    n = hg_vformat(small, sizeof small, format, args);
    if (n >= (int)sizeof small) {
        text = (char *)Heap_Malloc((uint32_t)n + 1);
        if (text == NULL) {
            va_end(again);
            return -1;
        }
        hg_vformat(text, (size_t)n + 1, format, again);
    }
    va_end(again);
    temp = Crt_StBuf(stream);
    if (n > 0 && Crt_FWrite(text, 1, (uint32_t)n, stream) != (uint32_t)n)
        n = -1;
    Crt_FtBuf(temp, stream);
    if (text != small)
        Heap_FreeBlock((void *)text);
    return n;
}

// FUNCTION: HGSIM 0x100fd7e0
int __cdecl Crt_FPrintf(void *stream, const char *format, ...)
{
    va_list args;
    int written;

    va_start(args, format);
    written = w7q_vprint(stream, format, args);
    va_end(args);
    return written;
}

// FUNCTION: HGSIM 0x100fdc80
int __cdecl Crt_Printf(const char *format, ...)
{
    va_list args;
    int written;

    va_start(args, format);
    written = w7q_vprint(((uint8_t *)&g_crtIob[1]), format, args);     /* stdout */
    va_end(args);
    return written;
}

// FUNCTION: HGSIM 0x100fe240
int __cdecl Crt_FFlush(CrtStream *stream)
{
    if (stream == 0)
        return Crt_FlushAll(0);
    if (Crt_FlushStream(stream) != 0)
        return -1;
    if ((stream->flag & 0x4000u) != 0)
        return Crt_Commit((uint32_t)stream->file) != 0 ? -1 : 0;
    return 0;
}

// FUNCTION: HGSIM 0x100fe290
int __cdecl Crt_FlushStream(CrtStream *stream)
{
    uint32_t flags = stream->flag;
    int result = 0;

    if ((flags & 3u) == 2 && (flags & 0x108u) != 0) {
        int count = (int)(stream->ptr - stream->base);

        if (count > 0) {
            int done = Crt_Write((uint32_t)stream->file, (const uint8_t *)stream->base, count);

            flags = stream->flag;
            if (done == count) {
                if ((flags & 0x80u) != 0) {
                    stream->cnt = 0;
                    stream->flag = flags & 0xfffffffdu;
                    stream->ptr = stream->base;
                    return 0;
                }
            } else {
                result = -1;
                stream->flag = flags | 0x20u;
            }
        }
    }
    stream->cnt = 0;
    stream->ptr = stream->base;
    return result;
}

/* The flag byte of a file handle in the handle table (blocks of 32 eight-byte entries at 0x10ac3720). */
static uint8_t W7q_HandleFlags(int32_t fd)
{
    return U8(g_crtHandleBlocks[fd >> 5], (uint32_t)(fd & 0x1f) * 8u + 4u);
}

// FUNCTION: HGSIM 0x100fe970
int32_t __cdecl Crt_FTell(CrtStream *stream)
{
    int32_t fd = stream->file;
    int32_t pos;
    int32_t offset;
    uint32_t flags;
    uint8_t *next;
    uint8_t *buf;

    if (stream->cnt < 0)
        stream->cnt = 0;
    pos = Crt_LSeek(fd, 0, 1);
    if (pos < 0)
        return -1;
    flags = stream->flag;
    if ((flags & 0x108u) == 0)
        return pos - stream->cnt;
    next = stream->ptr;
    buf = stream->base;
    offset = (int32_t)(next - buf);
    if ((flags & 3u) != 0) {
        if ((W7q_HandleFlags(fd) & 0x80) != 0) {
            uint8_t *q;

            for (q = buf; q < next; q++)
                if (*q == '\n')
                    offset++;
        }
    } else if ((flags & 0x80u) == 0) {
        g_crtErrno = 0x16;
        return -1;
    }
    if (pos == 0)
        return offset;
    if (((uint8_t)stream->flag & 1) != 0) {
        uint32_t left = (uint32_t)stream->cnt;
        uint32_t read;

        if (left == 0)
            return pos;
        read = (uint32_t)(next - buf) + left;
        if ((W7q_HandleFlags(fd) & 0x80) != 0) {
            if (Crt_LSeek(fd, 0, 2) == pos) {
                uint8_t *p = stream->base;
                uint8_t *stop = p + read;

                for (; p < stop; p++)
                    if (*p == '\n')
                        read++;
                if ((stream->flag & 0x2000u) != 0)
                    read++;
            } else {
                Crt_LSeek(fd, pos, 0);
                flags = stream->flag;
                if (read <= 0x200 && (flags & 8u) != 0 && (flags & 0x400u) == 0)
                    read = 0x200;
                else
                    read = (uint32_t)stream->bufsiz;
                if ((W7q_HandleFlags(fd) & 4) != 0)
                    read++;
            }
        }
        pos -= (int32_t)read;
    }
    return pos + offset;
}
