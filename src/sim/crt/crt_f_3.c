#include <string.h>
#include "crt_f_2.h"
#include "crt_f.h"
#include "crt_ch.h"
#include "crt_get_2.h"
#include "crt_str_2.h"
#include "crt_is.h"
#include "../util/access.h"
#include "../../platform/plat.h"
#include "crt_c.h"
#include "hg_format.h"
#include "../data/crt.h"
#include "../data/records10.h"



// FUNCTION: HGSIM 0x100fe830
uint32_t __cdecl Crt_FRead(void *buf, uint32_t size, uint32_t count, CrtStream *stream)
{
    uint8_t *p = buf;
    uint32_t total = size * count;
    uint32_t left = total;
    uint32_t bufsize;

    if (total == 0)
        return 0;
    bufsize = (stream->flag & 0x10c) ? (uint32_t)stream->bufsiz : 0x1000;
    do {
        if ((stream->flag & 0x10c) && (uint32_t)stream->cnt != 0) {
            uint32_t n = (uint32_t)stream->cnt;

            if (left < n)
                n = left;
            memcpy(p, (const void *)stream->ptr, n);
            left -= n;
            stream->cnt -= (int32_t)(n);
            stream->ptr += n;
            p += n;
        } else if (left >= bufsize) {
            uint32_t n = bufsize != 0 ? left - left % bufsize : left;
            int32_t r = Crt_Read((uint32_t)stream->file, p, n);

            if (r == 0) {
                stream->flag |= 0x10;
                return (total - left) / size;
            }
            if (r == -1) {
                stream->flag |= 0x20;
                return (total - left) / size;
            }
            left -= (uint32_t)r;
            p += r;
        } else {
            int32_t c = Crt_FilBuf(stream);

            if (c == -1)
                return (total - left) / size;
            *p++ = (uint8_t)c;
            left--;
            bufsize = (uint32_t)stream->bufsiz;
        }
    } while (left != 0);
    return count;
}

// FUNCTION: HGSIM 0x100febc0
uint32_t __cdecl Crt_FWrite(const void *buf, uint32_t size, uint32_t count, CrtStream *stream)
{
    const uint8_t *p = buf;
    uint32_t total = size * count;
    uint32_t left = total;
    uint32_t bufsize;

    if (total == 0)
        return 0;
    bufsize = (stream->flag & 0x10c) ? (uint32_t)stream->bufsiz : 0x1000;
    do {
        uint32_t buffered = stream->flag & 0x108;

        if (buffered && (uint32_t)stream->cnt != 0) {
            uint32_t n = (uint32_t)stream->cnt;

            if (left < n)
                n = left;
            memcpy((void *)stream->ptr, p, n);
            left -= n;
            stream->cnt -= (int32_t)(n);
            stream->ptr += n;
            p += n;
        } else if (left >= bufsize) {
            uint32_t n;
            int32_t w;

            if (buffered && Crt_FlushStream(stream) != 0)
                return (total - left) / size;
            n = bufsize != 0 ? left - left % bufsize : left;
            w = Crt_Write((uint32_t)stream->file, p, n);
            if (w == -1) {
                stream->flag |= 0x20;
                return (total - left) / size;
            }
            left -= (uint32_t)w;
            p += w;
            if ((uint32_t)w < n) {
                stream->flag |= 0x20;
                return (total - left) / size;
            }
        } else {
            if (Crt_FlushBuf((int8_t)*p, stream) == -1)
                return (total - left) / size;
            p++;
            left--;
            bufsize = (uint32_t)stream->bufsiz;
            if ((int32_t)bufsize <= 0)
                bufsize = 1;
        }
    } while (left != 0);
    return count;
}

// FUNCTION: HGSIM 0x100feb20
int32_t __cdecl Crt_FSeek(CrtStream *stream, int32_t offset, uint32_t origin)
{
    uint32_t f = stream->flag;

    if ((f & 0x83) == 0 || (origin != 0 && origin != 1 && origin != 2)) {
        g_crtErrno = 0x16;
        return -1;
    }
    stream->flag = f & ~0x10u;
    if (origin == 1) {
        offset = (int32_t)((uint32_t)offset + (uint32_t)Crt_FTell(stream));
        origin = 0;
    }
    Crt_FlushStream(stream);
    f = stream->flag;
    if (f & 0x80)
        stream->flag = f & ~3u;
    else if ((f & 1) && (f & 8) && (f & 0x400) == 0)
        stream->bufsiz = (int32_t)(0x200);
    return Crt_LSeek((uint32_t)stream->file, offset, origin) == -1 ? -1 : 0;
}

// FUNCTION: HGSIM 0x100ff030
int32_t __cdecl Crt_FlushBuf(int32_t ch, void *stream)
{
    CrtStream * s= stream;
    uint32_t f = s->flag;
    uint32_t fh = (uint32_t)s->file;
    int32_t n, written;

    if ((f & 0x82) == 0 || (f & 0x40)) {
        s->flag = f | 0x20;
        return -1;
    }
    if (f & 1) {
        s->cnt = 0;
        if ((f & 0x10) == 0) {
            s->flag = f | 0x20;
            return -1;
        }
        s->ptr = s->base;
        s->flag = f & ~1u;
    }
    f = s->flag;
    s->cnt = 0;
    f = (f & ~0x10u) | 2u;
    s->flag = f;
    if ((f & 0x10c) == 0) {
        if ((s != &g_crtIob[1] && s != &g_crtIob[2]) || Crt_IsATty(fh) == 0)
            Crt_GetBuf(s);
    }
    if (s->flag & 0x108) {
        uint8_t *base = s->base;

        n = (int32_t)(s->ptr - base);
        s->ptr = base + 1;
        s->cnt = s->bufsiz - 1;
        if (n > 0) {
            written = Crt_Write(fh, base, (uint32_t)n);
            *s->base = (uint8_t)ch;
        } else {
            uint8_t *slot = fh == 0xffffffffu ? (uint8_t *)g_crtBadHandle
                                              : g_crtHandleBlocks[(int32_t)fh >> 5] + (fh & 0x1fu) * 8u;

            written = 0;
            if (U8(slot, 4) & 0x20)
                Crt_LSeek(fh, 0, 2);
            *s->base = (uint8_t)ch;
        }
    } else {
        uint8_t c = (uint8_t)ch;

        n = 1;
        written = Crt_Write(fh, &c, 1);
    }
    if (written != n) {
        s->flag |= 0x20;
        return -1;
    }
    return ch & 0xff;
}

// FUNCTION: HGSIM 0x100fdb30
int32_t __cdecl Crt_Remove(const char *path)
{
    uint32_t err = Plat_FileDelete(path) ? 0 : Plat_FileLastError();     /* C runtime replacement, files */

    if (err != 0) {
        Crt_DosMapErr(err);
        return -1;
    }
    return 0;
}
