#ifndef HG_SIM_WIN_WIN_UNPACK_H
#define HG_SIM_WIN_WIN_UNPACK_H
#include <stdint.h>

/* Unpacks with the unpacker of kind `kind` (PACK_UNPACKER_*, data/pack.h); 0 when it worked. */
int Pack_Unpack(uint32_t kind, void *out, uint32_t *size, const void *packed, uint32_t packedSize);

#endif
