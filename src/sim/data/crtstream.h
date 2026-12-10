/* A C run time stream (the DLL's FILE, the MSVC run time's _iobuf, 0x20 bytes): g_crtIob's entries and every stream
   the run time (crt/) opens. The crt routines take it as a CrtStream. */
#ifndef HG_SIM_DATA_CRTSTREAM_H
#define HG_SIM_DATA_CRTSTREAM_H

#include <stddef.h>
#include <stdint.h>

typedef struct CrtStream {
    uint8_t *ptr;                   /* +0x0: the next character in the buffer */
    int32_t cnt;                    /* +0x4: characters left in it */
    uint8_t *base;                  /* +0x8: the buffer */
    uint32_t flag;                  /* +0xc */
    int32_t file;                   /* +0x10: the low-level handle number, -1 none */
    uint32_t charbuf;               /* +0x14: the one-character buffer */
    int32_t bufsiz;                 /* +0x18 */
    char *tmpfname;                 /* +0x1c */
} CrtStream;
#if UINTPTR_MAX == 0xffffffffu
#endif

#endif
