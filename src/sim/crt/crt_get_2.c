#include "crt_str_2.h"
#include "../data/crtstream.h"
#include "../util/access.h"
#include "crt_c.h"
#include "../data/crt.h"
#include "../data/crt9.h"


// FUNCTION: HGSIM 0x10107020
void __cdecl Crt_GetBuf(CrtStream *stream)
{
    void *block;

    g_crtFlushCount++;
    block = Heap_Malloc(0x1000);
    stream->base = (uint8_t *)block;
    if (block != 0) {
        stream->flag |= 8;
        stream->bufsiz = 0x1000;
        stream->ptr = stream->base;
        stream->cnt = 0;
    } else {
        stream->flag |= 4;
        stream->bufsiz = 2;
        stream->base = (uint8_t *)&stream->charbuf;
        stream->ptr = (uint8_t *)&stream->charbuf;
        stream->cnt = 0;
    }
}
