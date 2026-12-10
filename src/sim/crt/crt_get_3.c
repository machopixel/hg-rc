#include <string.h>
#include "../../platform/plat.h"
#include "crt_get_2.h"
#include "crt_get.h"
#include "crt_str_2.h"
#include "crt_c.h"
#include "../util/access.h"
#include "crt_ch.h"
#include "fmt_double.h"
#include "../data/crt.h"
#include "../data/records10.h"



/* Slot of handle number fh in the handle table (block fh >> 5, eight bytes per slot). */
static uint8_t *handle_slot(uint32_t fh)
{
    return g_crtHandleBlocks[(int32_t)fh >> 5] + (fh & 0x1f) * 8u;
}

// FUNCTION: HGSIM 0x10104be0
CrtStream *__cdecl Crt_OpenFile(const char *name, const char *mode, uint32_t share, CrtStream *stream)
{
    uint32_t oflag;
    uint32_t sflag = g_crtCommitMode;
    uint32_t more = 1;
    uint32_t seenCommit = 0;
    uint32_t seenAccess = 0;
    int32_t fh;

    switch (mode[0]) {
    case 'r':
        oflag = 0;
        sflag |= 1;
        break;
    case 'w':
        oflag = 0x301;
        sflag |= 2;
        break;
    case 'a':
        oflag = 0x109;
        sflag |= 2;
        break;
    default:
        return 0;
    }
    for (mode++; *mode != 0 && more; mode++) {
        switch (*mode) {
        case '+':
            if (oflag & 2)
                more = 0;
            else {
                oflag = (oflag & ~1u) | 2;
                sflag = (sflag & ~3u) | 0x80;
            }
            break;
        case 'b':
            if (oflag & 0xc000)
                more = 0;
            else
                oflag |= 0x8000;
            break;
        case 't':
            if (oflag & 0xc000)
                more = 0;
            else
                oflag |= 0x4000;
            break;
        case 'c':
            if (seenCommit)
                more = 0;
            else {
                seenCommit = 1;
                sflag |= 0x4000;
            }
            break;
        case 'n':
            if (seenCommit)
                more = 0;
            else {
                seenCommit = 1;
                sflag &= ~0x4000u;
            }
            break;
        case 'S':
            if (seenAccess)
                more = 0;
            else {
                seenAccess = 1;
                oflag |= 0x20;
            }
            break;
        case 'R':
            if (seenAccess)
                more = 0;
            else {
                seenAccess = 1;
                oflag |= 0x10;
            }
            break;
        case 'T':
            if (oflag & 0x1000)
                more = 0;
            else
                oflag |= 0x1000;
            break;
        case 'D':
            if (oflag & 0x40)
                more = 0;
            else
                oflag |= 0x40;
            break;
        default:
            more = 0;
            break;
        }
    }
    fh = Crt_SOpen(name, oflag, share, 0x1a4);
    if (fh < 0)
        return 0;
    g_crtFlushCount++;
    stream->flag = sflag;
    stream->cnt = 0;
    stream->ptr = 0;
    stream->base = 0;
    stream->tmpfname = 0;
    stream->file = (int32_t)((uint32_t)fh);
    return stream;
}

// FUNCTION: HGSIM 0x10104db0
CrtStream *__cdecl Crt_GetStream(void)
{
    int32_t n = g_crtStreamCount;
    CrtStream *found = 0;
    int32_t i;

    for (i = 0; i < n; i++) {
        CrtStream *s = g_crtStreams[i];

        if (s == 0) {
            g_crtStreams[i] = Heap_Malloc(sizeof(CrtStream));
            s = g_crtStreams[i];
            if (s != 0)
                found = s;
            break;
        }
        if (((uint8_t)s->flag & 0x83) == 0) {
            found = g_crtStreams[i];
            break;
        }
    }
    if (found != 0) {
        found->cnt = 0;
        found->flag = 0;
        found->base = 0;
        found->ptr = 0;
        found->tmpfname = 0;
        found->file = -1;
    }
    return found;
}

// FUNCTION: HGSIM 0x10105100
void __cdecl Crt_DosMapErr(uint32_t oserr)
{
    uint32_t i;

    g_crtDosErrno = oserr;
    for (i = 0; i < 0x2d; i++) {       /* the 0x2d pairs of the table */
        if (oserr == (*(u32a *)(((uint8_t *)g_crtErrnoMap) + (i * 8)))) {
            g_crtErrno = (*(u32a *)(((uint8_t *)g_crtErrnoMap + 0x4) + (i * 8)));
            return;
        }
    }
    if (oserr >= 0x13 && oserr <= 0x24)
        g_crtErrno = 0xd;
    else if (oserr >= 0xbc && oserr <= 0xca)
        g_crtErrno = 8;
    else
        g_crtErrno = 0x16;
}

// FUNCTION: HGSIM 0x10105a60
int32_t __cdecl Crt_FilBuf(CrtStream *stream)
{
    uint32_t flags = stream->flag;
    int32_t got;
    uint8_t c;

    if ((flags & 0x83) == 0 || (flags & 0x40) != 0)
        return -1;
    if (flags & 2) {
        stream->flag = flags | 0x20;
        return -1;
    }
    flags |= 1;
    stream->flag = flags;
    if ((flags & 0x10c) == 0)
        Crt_GetBuf(stream);
    else
        stream->ptr = stream->base;
    got = Crt_Read((uint32_t)stream->file, (uint8_t *)stream->base, (uint32_t)stream->bufsiz);
    stream->cnt = (int32_t)((uint32_t)got);
    if (got == 0 || got == -1) {
        stream->cnt = 0;
        stream->flag |= got != 0 ? 0x20u : 0x10u;
        return -1;
    }
    flags = stream->flag;
    if ((flags & 0x82) == 0) {
        uint32_t fh = (uint32_t)stream->file;
        uint8_t *slot = fh == 0xffffffffu ? (uint8_t *)g_crtBadHandle : handle_slot(fh);

        if ((U8(slot, 4) & 0x82) == 0x82)
            stream->flag = flags | 0x2000;
    }
    if ((uint32_t)stream->bufsiz == 0x200 && (stream->flag & 8) != 0 && (stream->flag & 0x400) == 0)
        stream->bufsiz = (int32_t)(0x1000);
    stream->cnt = (int32_t)((uint32_t)got - 1u);
    c = *stream->ptr++;
    return c;
}

/* Marks the 32 slots of a new block unused: handle -1, flags 0, the byte 10. */
static void init_block(uint8_t *block, uint8_t *const *tableEntry)
{
    uint8_t *q;

    for (q = block; q < *tableEntry + 0x100; q += 8) {
        U8(q, 4) = 0;
        U32(q, 0) = 0xffffffffu;
        U8(q, 5) = 10;
    }
}

// FUNCTION: HGSIM 0x10105db0
uint32_t __cdecl Crt_IoInit(void)
{
    uint8_t *block;
    uint32_t std;

    block = (uint8_t *)Heap_Malloc(0x100);
    if (block == 0)
        Crt_AMsgExit(0x1b);
    g_crtHandleBlocks[0] = block;
    g_crtHandleCount = 0x20;
    if (block < block + 0x100)
        init_block(block, g_crtHandleBlocks);
    /* The original took the handles a C-runtime parent passes in STARTUPINFO's lpReserved2 (GetStartupInfoA;
       GetFileType for those without flag 8). The game is never started that way (the launcher's sim child gets an
       empty STARTUPINFO), so that part is gone with its Windows calls. */
    for (std = 0; std < 3; std++) {
        uint8_t *slot = g_crtHandleBlocks[0] + std * 8;

        if (U32(slot, 0) == 0xffffffffu) {
            uint32_t h;
            uint32_t type;

            U8(slot, 4) = 0x81;
            h = Plat_StdHandle((int)std);      /* GetStdHandle in the original */
            if (h != 0xffffffffu && (type = Plat_FileType(h)) != 0) {
                type &= 0xff;
                U32(slot, 0) = h;
                if (type == 2)
                    U8(slot, 4) |= 0x40;
                else if (type == 3)
                    U8(slot, 4) |= 8;
            } else
                U8(slot, 4) |= 0x40;
        } else
            U8(slot, 4) |= 0x80;
    }
    return g_crtHandleCount;            /* SetHandleCount, which on Win32 answers its argument */
}

// FUNCTION: HGSIM 0x10109890
uint32_t __cdecl Crt_GetOsfHandle(uint32_t fh)
{
    if (fh < g_crtHandleCount) {
        uint8_t *slot = handle_slot(fh);

        if (U8(slot, 4) & 1)
            return U32(slot, 0);
    }
    g_crtErrno = 9;
    g_crtDosErrno = 0;
    return 0xffffffffu;
}
