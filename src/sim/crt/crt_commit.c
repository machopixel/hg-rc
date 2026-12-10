#include "crt_get.h"
#include "crt_is.h"
#include "../util/access.h"
#include "../../platform/plat.h"
#include "crt_f.h"
#include "../files/crt_str.h"
#include "crt_c.h"
#include "crt_get_2.h"
#include "crt_str_2.h"
#include "../data/crt.h"
#include "../data/crt9.h"
#include "../data/records10.h"



// FUNCTION: HGSIM 0x10104aa0
void __cdecl Crt_FreeBuf(CrtStream *stream)
{
    uint32_t flags = stream->flag;

    if ((flags & 0x83u) != 0 && (flags & 8u) != 0) {
        Heap_FreeBlock(stream->base);
        stream->flag &= 0xfffffbf7u;
        stream->ptr = 0;
        stream->base = 0;
        stream->cnt = 0;
    }
}

/* 1.2 (0x100e2e40, a later C runtime): when the 0x1000-byte buffer cannot be allocated the stream gets its own
   2-byte buffer (+0x14) instead of none (1.0 returned 0). */
// FUNCTION: HGSIM 0x10104ae0
int __cdecl Crt_StBuf(CrtStream *stream)
{
    uint32_t slot;
    uint8_t *buf;

    if (Crt_IsATty((uint32_t)stream->file) == 0)
        return 0;
    if (stream == &g_crtIob[1])
        slot = 0;
    else if (stream == &g_crtIob[2])
        slot = 1;
    else
        return 0;
    g_crtFlushCount += 1u;
    if ((stream->flag & 0x10cu) != 0)
        return 0;
    if (g_crtStdBuffers[slot] == 0)
        g_crtStdBuffers[slot] = (uint8_t *)Heap_Malloc(0x1000);
    if (g_crtStdBuffers[slot] == 0) {
        buf = (uint8_t *)&stream->charbuf;
        stream->base = buf;
        stream->ptr = buf;
        stream->bufsiz = 2;
        stream->cnt = 2;
    } else {
        buf = g_crtStdBuffers[slot];
        stream->bufsiz = 0x1000;
        stream->base = buf;
        stream->ptr = buf;
        stream->cnt = 0x1000;
    }
    stream->flag |= 0x1102u;
    return 1;
}

// FUNCTION: HGSIM 0x10104b80
void __cdecl Crt_FtBuf(int release, CrtStream *stream)
{
    if (release != 0) {
        if ((stream->flag & 0x1000u) != 0) {
            Crt_FlushStream(stream);
            stream->flag &= 0xffffeeffu;
            stream->bufsiz = 0;
            stream->ptr = 0;
            stream->base = 0;
        }
    } else if ((stream->flag & 0x1000u) != 0) {
        Crt_FlushStream(stream);
    }
}

// FUNCTION: HGSIM 0x101056f0
int __cdecl Crt_Commit(uint32_t fd)
{
    uint8_t *block;
    uint32_t err;

    if (fd < g_crtHandleCount) {
        block = g_crtHandleBlocks[(int32_t)fd >> 5];
        if ((U8(block, (fd & 0x1fu) * 8u + 4u) & 1) != 0) {
            if (Plat_FileFlush(Crt_GetOsfHandle(fd)) != 0)
                err = 0;
            else
                err = Plat_FileLastError();     /* C runtime replacement, files */
            if (err == 0)
                return 0;
            g_crtDosErrno = err;
        }
    }
    g_crtErrno = 9;
    return -1;
}

// FUNCTION: HGSIM 0x10105fb0
void __cdecl Crt_IoTerm(void)
{
    int i;
    uint8_t *block;

    for (i = 0; i < 0x40; i++) {
        block = g_crtHandleBlocks[i];
        if (block != 0) {
            Heap_FreeBlock((void *)(uintptr_t)block);
            g_crtHandleBlocks[i] = 0;
        }
    }
}
