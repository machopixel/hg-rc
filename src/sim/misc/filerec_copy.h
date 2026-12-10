/*
 * Functions at 0x100470c7..0x1004e886: small record files (low-level _open/_write), copies between plain files and
 * scrambled record files, the screenshot TGA writer and parts of the GIF writer, the chat line editor, an
 * animation-frame step and the 16 x 64 brightness table.
 */
#ifndef HG_SIM_UNSORTED_1004_W8V_H
#define HG_SIM_UNSORTED_1004_W8V_H

#include <stdint.h>
#include "../libm/hg_math.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

/* C library pow(x, y); result in st(0). */
#define W8V_POW hg_pow

/* The low-level I/O open mode used for the record files: _O_WRONLY | _O_CREAT | _O_TRUNC | _O_BINARY. */
#define W8V_O_WRITE_NEW 0x8101u

int __cdecl NetSave_LoadFile(const char *name, void **out);
int __cdecl NetSave_Save(const char *name, const void *data);
int __cdecl FileRec_CopyToFile(const char *path, const char *name);

#endif
