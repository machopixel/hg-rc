#include <stdarg.h>
#include "../data/crtstream.h"
#include <string.h>
#include "../files/crt_f.h"
#include "crt_c.h"
#include "crt_f.h"
#include "crt_get.h"
#include "crt_get_2.h"
#include "hg_format.h"
#include "crt_ch.h"
#include "crt_f_4.h"

/* The string stream record of sprintf; only the first four fields are set, like the original. */
struct W8zStrStream {
    char *ptr;
    int32_t cnt;
    char *base;
    int32_t flag;
    int32_t file;
    int32_t charbuf;
    int32_t bufsiz;
    char *tmpfname;
};

// FUNCTION: HGSIM 0x100fc780
int __cdecl Crt_SPrintf(char *buf, const char *format, ...)
{
    va_list args;
    int written;

    /* C runtime replacement, formatting: SDL3's formatter (crt/hg_format.h), unbounded as the original */
    va_start(args, format);
    written = hg_vformat(buf, 0x7fffffff, format, args);
    va_end(args);
    return written;
}

// FUNCTION: HGSIM 0x100fd760
int __cdecl Crt_FClose(CrtStream *stream)
{
    int result = -1;
    uint32_t flags = stream->flag;

    if ((flags & 0x40) != 0) {
        stream->flag = 0;
        return -1;
    }
    if ((flags & 0x83) != 0) {
        result = Crt_FlushStream(stream);
        Crt_FreeBuf(stream);
        if (Crt_Close(stream->file) < 0) {
            stream->flag = 0;
            return -1;
        }
        if (stream->tmpfname != 0) {
            Heap_FreeBlock((void *)stream->tmpfname);
            stream->tmpfname = 0;
        }
    }
    stream->flag = 0;
    return result;
}

// FUNCTION: HGSIM 0x100fd820
CrtStream *__cdecl Crt_FSOpen(const char *name, const char *mode, uint32_t share)
{
    CrtStream *stream = Crt_GetStream();

    if (stream == 0)
        return 0;
    return Crt_OpenFile(name, mode, share, stream);
}
