/* The pack reader's unpackers by kind (the original called each method's Uncompress through a function pointer in
   the unpacker table; ours are called by name). */
#include "../gear/heap_alloc.h"
#include "../util/unpack.h"
#include "../data/pack.h"
#include "win_unpack.h"

/* The archive's unpackers, in the shape the pack reader calls them (Pack_ReadItem): ours instead of the DLLs' Uncompress
 * (src/sim/util/unpack.c). */
static int W4v_UnpackPkware(void *out, uint32_t *size, const void *packed, uint32_t packedSize)
{
    return Unpack_Pkware((uint8_t *)out, size, (const uint8_t *)packed, packedSize);
}

static int W4v_UnpackZlib(void *out, uint32_t *size, const void *packed, uint32_t packedSize)
{
    return Unpack_Zlib((uint8_t *)out, size, (const uint8_t *)packed, packedSize);
}

/* a method the archive names that is neither: every entry packed with it fails to load (the original waited for its
 * DLL for ever) */
static int W4v_UnpackUnknown(void *out, uint32_t *size, const void *packed, uint32_t packedSize)
{
    (void)out, (void)size, (void)packed, (void)packedSize;
    return 1;
}

/* Unpacks with the unpacker of that kind (the pack reader, Pack_ReadItem). An unset one (a method above the archive's
   unpacker count): the original jumped to address 0; here the entry fails to load, as with an unknown method. */
int Pack_Unpack(uint32_t kind, void *out, uint32_t *size, const void *packed, uint32_t packedSize)
{
    switch (kind) {
    case PACK_UNPACKER_PKWARE:
        return W4v_UnpackPkware(out, size, packed, packedSize);
    case PACK_UNPACKER_ZLIB:
        return W4v_UnpackZlib(out, size, packed, packedSize);
    default:
        return W4v_UnpackUnknown(out, size, packed, packedSize);
    }
}
