#ifndef HG_SIM_CRT_CRT_F_4_H
#define HG_SIM_CRT_CRT_F_4_H
#include <stdint.h>
#include "../data/crtstream.h"
#include "../files/crt_f.h"
#include "../util/access.h"

/* ---- crt/crt_f_4.c ---- */
/*
 * sprintf: formats into buf through a string stream record on the stack (flags 0x42, 0x7fffffff bytes left)
 * with 0x10100fd0, then stores the closing 0 (through 0x100ff030 when no byte is left). Returns what the
 * formatting engine returned.
 */
int __cdecl Crt_SPrintf(char *buf, const char *format, ...);

/*
 * fclose without locking: for a stream with flag 0x40 (a string stream) only clears the flags and returns -1.
 * Streams in use (0x83) are flushed (Crt_FlushStream), their buffer freed (Crt_FreeBuf) and their handle closed
 * (0x101049c0); a close error gives -1, otherwise a temporary-name block (+0x1c) is freed. The flags are cleared.
 * Returns the flush result, -1 or -1 after a close error.
 */
int __cdecl Crt_FClose(CrtStream *stream);

/* _fsopen: takes a free stream (Crt_GetStream) and opens name on it (Crt_OpenFile); 0 when no stream is free. */
CrtStream *__cdecl Crt_FSOpen(const char *name, const char *mode, uint32_t share);

#endif
