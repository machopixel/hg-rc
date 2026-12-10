/*
 * Functions at 0x10031acd..0x1003ca04: the collision-tree queries, the table of collision records at g_entries,
 * object state set-up, the window mode switch and the DirectSound error names.
 */
#ifndef HG_SIM_UNSORTED_1003_W7M_H
#define HG_SIM_UNSORTED_1003_W7M_H

#include <stdint.h>
#include "../data/entries.h"
#include "../util/access.h"

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

#ifndef HG_SIM_W7M_FLOAT_ACCESS
#define HG_SIM_W7M_FLOAT_ACCESS
/* A float of the original's data at a byte offset (may alias anything, like the U32 family in util/access.h). */
typedef float HG_MAY_ALIAS w7m_f32;
#define W7M_F(p, off) (*(w7m_f32 *)(BYTES(p) + (off)))
static inline float W7m_Float(uint32_t bits)
{
    union {
        uint32_t u;
        float f;
    } v;
    v.u = bits;
    return v.f;
}
static inline uint32_t W7m_Bits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;
    v.f = f;
    return v.u;
}
#endif

/* Fills the 0x44-byte collision record rec from obj (kind 1 or 2 from the type bits, bounds via Model_BoundingBox). */
int __cdecl Entry_Fill(EntryRecord *rec, const struct ModelObject *obj);
/* Rebuilds the collision record table at g_entries (count, then records) from the object lists. Returns 1, or 0
 * when a record could not be filled or the table (200 records) is full. */
int __cdecl Entry_Rebuild(void);
/*
 * Collects the records of the table at g_entries that are in use and closer than radius to (x, y, z), sorted by
 * distance (qsort), into the index list at 0x109e3e40; *list = that list. Returns their count (0 when the table
 * is empty or list is NULL).
 */
int __cdecl Entry_CollectNear(float x, float y, float z, float radius, u32a **list);

#endif
