/* A bounds-checked reader over one world-file chunk.
 * It covers the chunk's bytes, limited to the real end of the loaded file, and decodes little-endian fields into
 * typed records; a read past the end sets ok = 0 and gives 0 instead of reading on. VWSP is its first user; the
 * other chunk handlers still read through their packed structs. */
#ifndef HG_SIM_WORLD_WC_READER_H
#define HG_SIM_WORLD_WC_READER_H

#include <stddef.h>
#include <stdint.h>

typedef struct WcReader {
    const uint8_t *p;           /* the next byte */
    size_t left;                /* the bytes left in the chunk (and in the file) */
    int ok;                     /* 0 once a read ran past the end */
} WcReader;

/* a reader over the chunk at c: its size word's bytes, but no further than the file's end */
static inline WcReader Wc_ReaderForChunk(const uint8_t *c, const uint8_t *fileEnd)
{
    WcReader r;
    size_t avail = fileEnd > c ? (size_t)(fileEnd - c) : 0;
    size_t size = avail >= 8 ? (size_t)((uint32_t)c[4] | (uint32_t)c[5] << 8 | (uint32_t)c[6] << 16 | (uint32_t)c[7] << 24) : 0;

    r.p = c;
    r.left = size < avail ? size : avail;
    r.ok = 1;
    return r;
}

static inline uint32_t Wc_U32(WcReader *r)
{
    uint32_t v;

    if (!r->ok || r->left < 4) {
        r->ok = 0;
        return 0;
    }
    v = (uint32_t)r->p[0] | (uint32_t)r->p[1] << 8 | (uint32_t)r->p[2] << 16 | (uint32_t)r->p[3] << 24;
    r->p += 4;
    r->left -= 4;
    return v;
}

static inline int32_t Wc_I32(WcReader *r)
{
    return (int32_t)Wc_U32(r);
}

static inline void Wc_Skip(WcReader *r, size_t n)
{
    if (!r->ok || r->left < n) {
        r->ok = 0;
        return;
    }
    r->p += n;
    r->left -= n;
}

#endif
