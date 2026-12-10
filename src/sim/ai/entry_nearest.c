#include "entry_nearest.h"
#include "../misc/fns.h"
#include "ai_fp.h"
#include "../data/entries.h"
#include "../data/consts10.h"
#include "entry_claim.h"
static const float g_entryKZero = 0.0f;  /* (was 0x1011131c) */

#define ENTRY_COUNT g_entries.count

// FUNCTION: HGSIM 0x100335fd
double __cdecl Entry_DistSq(const void *entry, float x, float y, float z)
{
    float dx, dy, dz;

    if (entry == 0)
        return (double)g_entryKZero;
    dx = (float)((double)((const EntryRecord *)entry)->pos[0] - (double)x);
    dy = (float)((double)((const EntryRecord *)entry)->pos[1] - (double)y);
    dz = (float)((double)((const EntryRecord *)entry)->pos[2] - (double)z);
    return ((double)dx * (double)dx + (double)dy * (double)dy) + (double)dz * (double)dz;
}

// FUNCTION: HGSIM 0x1003366e
int __cdecl Entry_Between(const void *entry, float ax, float ay, float az, float bx, float by, float bz)
{
    float px = ((const EntryRecord *)entry)->pos[0], py = ((const EntryRecord *)entry)->pos[1], pz = ((const EntryRecord *)entry)->pos[2];
    float d1x = (float)((double)ax - (double)px);
    float d1y = (float)((double)ay - (double)py);
    float d1z = (float)((double)az - (double)pz);
    float d2x = (float)((double)bx - (double)px);
    float d2y = (float)((double)by - (double)py);
    float d2z = (float)((double)bz - (double)pz);
    float dot = (float)(((double)d1x * (double)d2x + (double)d1y * (double)d2y) + (double)d1z * (double)d2z);

    return !(dot >= g_entryKZero) ? 1 : 2;
}

// FUNCTION: HGSIM 0x10033d75
int __cdecl Entry_Nearest(float x, float y, float z)
{
    int32_t count = ENTRY_COUNT;
    int32_t best = 0;
    int32_t j;
    uint8_t *entry;
    float bestDist;

    if (count == 0)
        return -1;
    entry = (uint8_t *)g_entries.rec;
    while (Entry_InUse(entry) != 0 && best < count) {
        entry += 0x44;
        best++;
    }
    bestDist = (float)Entry_DistSq(entry, x, y, z);
    entry += 0x44;
    for (j = best; j < count; j++) {
        if (Entry_InUse(entry) == 0) {
            double d = Entry_DistSq(entry, x, y, z);
            float f = (float)d;

            if (!(d >= (double)bestDist)) {
                bestDist = f;
                best = j;
            }
        }
        entry += 0x44;
    }
    return best;
}

