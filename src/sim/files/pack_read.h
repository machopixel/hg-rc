#ifndef HG_SIM_FILES_PACK_READ_H
#define HG_SIM_FILES_PACK_READ_H
#include <stdint.h>
#include "../crt/crt_c.h"
#include "../crt/crt_f.h"
#include "../hud/cache_load.h"
#include "../misc/pack_read.h"

/*
 * Reads the item at pos of the pack: the header (fseek, fread), name (8) and ext (3 + 0) when asked for, *size and
 * *packed. Stored items are read into a new block (cache heap 0x1017b914 while allocating). Packed ones are read
 * into the buffer 0x1017b958 when it is set and the packed size is below 0x1017b95c (signed), else into a
 * temporary block, and unpacked into a new block of *size bytes; a failing unpacker gives 0 (block freed).
 * The heap selector 0x1017b8f8 is put back to 0x1017b900 as in the original. Returns the block.
 * A short header read uses the buffer's previous contents, as in the original (the buffer is a local).
 */
void *__cdecl Pack_ReadItem(uint32_t pos, uint32_t *size, uint32_t *packed, char *name, char *ext);

/*
 * Finds name in the pack: type list of ext plus the language letter g_pack.language ("%s%c" into 8 bytes, so ext must
 * be at most 6 characters), else of ext; the item by name (compare 0x100bcba7), retried in the list of ext.
 * Returns the item's data (Pack_ReadItem; the size into *outSize when given) or 0.
 */
void *__cdecl Pack_Find(const char *name, const char *ext, uint32_t *outSize);

/*
 * Reads the directory of the pack file name ("rb", the whole file: _filelength, fread) into the tables described
 * above; returns 1, or 0 when the file does not open. The file is closed and the read block freed.
 */
int __cdecl Pack_ReadDirectory(const char *name);

/*
 * Reads the archive entry at offset of the open archive [g_pack.file]: its 0x16-byte header (12-byte tag, compression
 * word +0xc, unpacked size +0xe, packed size +0x12) to tag (8 bytes) / type (3 characters) when given, the sizes to
 * *unpacked / *packed, then the data into a new block (malloc, the heap [0x1017b914] when set, else [0x1017b900]):
 * stored as it is, or unpacked by the decoder [g_pack.unpackers[].kind + 0x20 * compression] (from the buffer [0x1017b958] when
 * it holds the packed size, else from a temporary block). Returns the block, 0 when the decoder fails.
 */
void *__cdecl Pack_ReadItem(uint32_t offset, uint32_t *unpacked, uint32_t *packed, char *tag, char *type);

#endif
