#include "gear_walk.h"
#include "gear_defer.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../files/crt_str.h"
#include "../crt/crt_str_2.h"
#include "../crt/crt_get_2.h"
#include "../data/world.h"
#include "../data/strings9.h"
static const char g_strSOL[8] = "SOL_";  /* SOL_ (was 0x10144098) */
static const char g_strPOF[8] = "POF_";  /* POF_ (was 0x10144088) */
static const char g_strEYE[8] = "EYE_";  /* EYE_ (was 0x10144090) */
static const char g_strDUM[8] = "DUM_";  /* DUM_ (was 0x101440a0) */

#define W18W_NO_PARENT 0xffffffffu
#define MODEL_NAME(n, k) ((const char *)(n)->models + (uint32_t)(k) * 0x20u)

// FUNCTION: HGSIM 0x1005ab44
void __cdecl Gear_WalkParts(uint32_t parent, int32_t *counter, const uint8_t *table, int32_t row, const DesignItem *node,
                          int32_t field)
{
    uint16_t flags = 0x100;
    int32_t entry;
    char first;

    if (node == 0)
        return;
    /* model name k at models + k * 0x20 (an entry past the six reaches at13c, as in 1.2) */
    first = MODEL_NAME(node, field)[0];
    entry = (first == 'g' || first == 'G') ? field + 1 : field;
    if ((int8_t)MODEL_NAME(node, entry)[0] != 0) {
        const char *name = MODEL_NAME(node, entry);
        uint32_t index = (uint32_t)*counter;
        float transform[9];
        char *upper;

        transform[0] = transform[1] = transform[2] = 1.0f;
        transform[3] = transform[4] = transform[5] = 0.0f;
        transform[6] = (float)((double)FL(table, (uint32_t)row * 0x48u + 0x24) - node->pos[0]);
        transform[7] = (float)((double)FL(table, (uint32_t)row * 0x48u + 0x28) - node->pos[1]);
        transform[8] = (float)((double)FL(table, (uint32_t)row * 0x48u + 0x2c) - node->pos[2]);
        upper = Crt_StrUpper(Crt_StrDup(name));
        if (Crt_StrStr(upper, (const char *)(g_strPOF)) != 0 ||
            Crt_StrStr(upper, (const char *)(g_strEYE)) != 0 ||
            Crt_StrStr(upper, (const char *)(g_strSOL)) != 0 ||
            Crt_StrStr(upper, (const char *)(g_strDUM)) != 0)
            flags = (uint16_t)(flags | 0x70);
        Gear_DeferPart(name, (int)index, (int)parent, -1, node->mapped.u16, flags, transform, (uint32_t)field);
        *counter += 1;
        Gear_WalkParts(parent, counter, table, row + 1, node->parent, field);
        Gear_WalkParts(index, counter, (const uint8_t *)node->parts, 0, node->child, field);
    } else {
        if ((int8_t)node->models[0][0] != 0) {
            *counter += 1;
            g_deferredCount += 1;
        }
        Gear_WalkParts(parent, counter, table, row + 1, node->parent, field);
        Gear_WalkParts(W18W_NO_PARENT, counter, (const uint8_t *)node->parts, 0, node->child, field);
    }
}
