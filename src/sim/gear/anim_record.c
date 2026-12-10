#include "../ai/anim_record.h"
#include "../data/animslot.h"
#include "../ai/image_free.h"
#include "../util/access.h"
#include "../data/world.h"
#include "../data/tables9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../files/image_free.h"
#include "anim_record.h"
static const char g_strV63SPINN[12] = "V63SPINN";  /* V63SPINN (was 0x10131c6c) */
static const char g_strV13SPINN[12] = "V13SPINN";  /* V13SPINN (was 0x10131c78) */
static const char g_strSNWALKNF[12] = "SNWALKNF";  /* SNWALKNF (was 0x10131cd8) */
static const char g_strSNWALKNB[12] = "SNWALKNB";  /* SNWALKNB (was 0x10131ce4) */
static const char g_strSNSTANDN[12] = "SNSTANDN";  /* SNSTANDN (was 0x10131ccc) */
static const char g_strSNSKATEN[12] = "SNSKATEN";  /* SNSKATEN (was 0x10131cfc) */
static const char g_strSNRUNNIN[12] = "SNRUNNIN";  /* SNRUNNIN (was 0x10131cf0) */
static const char g_strSNFARIGHB[12] = "SNFARIGH";  /* SNFARIGH (was 0x10131d14) */
static const char g_strSNFARIGH[12] = "SNFARIGH";  /* SNFARIGH (was 0x10131cc0) */
static const char g_strSNFALEFTB[12] = "SNFALEFT";  /* SNFALEFT (was 0x10131d08) */
static const char g_strSNFALEFT[12] = "SNFALEFT";  /* SNFALEFT (was 0x10131cb4) */
static const char g_strSAWALKNF[12] = "SAWALKNF";  /* SAWALKNF (was 0x10131c90) */
static const char g_strSAWALKNB[12] = "SAWALKNB";  /* SAWALKNB (was 0x10131c9c) */
static const char g_strSASTANDN[12] = "SASTANDN";  /* SASTANDN (was 0x10131c84) */
static const char g_strSARUNNIN[12] = "SARUNNIN";  /* SARUNNIN (was 0x10131ca8) */

// FUNCTION: HGSIM 0x1001b902
AnimEntry *__cdecl Anim_RecordOfId(int id)
{
    int row = id & 0xff;
    int group = (id & 0xf00) >> 8;
    int table = id & 0xff000;
    AnimEntry *result = 0;
    int i;

    switch (table) {
    case 0:
        i = row + group * 0x1a;
        if (i >= 0 && i < 0x4e)
            result = ANIM_ENTRY(g_recordsA, i);
        break;
    case 0x1000:
        i = row + group * 0x1a;
        if (i >= 0 && i < 0x4e)
            result = ANIM_ENTRY(g_scratch750, i);
        break;
    case 0x2000:
        switch (row) {
        case 0:    result = (g_recordsB); break;
        case 4:    result = (ANIM_ENTRY(g_recordsB, 5)); break;
        case 5:    result = (ANIM_ENTRY(g_recordsB, 6)); break;
        case 9:    result = (ANIM_ENTRY(g_recordsB, 4)); break;
        case 0xa:  result = (ANIM_ENTRY(g_recordsB, 1)); break;
        case 0xe:  result = (ANIM_ENTRY(g_recordsB, 2)); break;
        case 0x12: result = (ANIM_ENTRY(g_recordsB, 3)); break;
        default: break;
        }
        break;
    case 0x3000:
        switch (row) {
        case 0:    result = (ANIM_ENTRY(g_recordsB, 10)); break;
        case 4:    result = (ANIM_ENTRY(g_recordsB, 14)); break;
        case 5:    result = (ANIM_ENTRY(g_recordsB, 15)); break;
        case 0xa:  result = (ANIM_ENTRY(g_recordsB, 11)); break;
        case 0xe:  result = (ANIM_ENTRY(g_recordsB, 12)); break;
        case 0x12: result = (ANIM_ENTRY(g_recordsB, 13)); break;
        default: break;
        }
        break;
    case 0x4000:
        result = (g_recordsC);
        break;
    case 0x5000:
        result = (ANIM_ENTRY(g_recordsC, 1));
        break;
    default:
        break;
    }
    return result;
}

/* One registration: the name is the text at `name` (an address of the DLL's data). */
struct W9bAnimName {
    const char *name;
    int16_t id;
    int8_t reload;
};

/* The 22 ids of each of the three gear groups (0x000, 0x100, 0x200), in the original's order. */
static const int16_t W9b_GearIds[22] = {
    0, 1, 2, 3, 4, 5, 8, 9, 0xa, 0xe, 0xb, 0xc, 0xf, 0x10, 0xd, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x19,
};

static const struct W9bAnimName W9b_Stand3[6] = {
    {g_strSASTANDN, 0x3000, 0}, {g_strSAWALKNF, 0x300a, 0}, {g_strSAWALKNB, 0x300e, 0},
    {g_strSARUNNIN, 0x3012, 0}, {g_strSNFALEFT, 0x3004, 0}, {g_strSNFARIGH, 0x3005, 0},
};

static const struct W9bAnimName W9b_Stand2[7] = {
    {g_strSNSTANDN, 0x2000, 0}, {g_strSNWALKNF, 0x200a, 0}, {g_strSNWALKNB, 0x200e, 0}, {g_strSNRUNNIN, 0x2012, 0},
    {g_strSNSKATEN, 0x2009, 0}, {g_strSNFALEFTB, 0x2004, 0}, {g_strSNFARIGHB, 0x2005, 0},
};

/* The 16 ids of each of the three 0x1xxx groups (0x1000, 0x1100, 0x1200). */
static const int16_t W9b_OtherIds[16] = {
    0, 1, 2, 3, 4, 5, 0xa, 0xe, 0xb, 0xc, 0xf, 0x10, 0x12, 0x13, 0x14, 0x18,
};

static void W9b_Register(const struct W9bAnimName list[], int count)
{
    int i;

    for (i = 0; i < count; i++)
        Image_LoadById(list[i].name, list[i].id, list[i].reload);
}

// FUNCTION: HGSIM 0x1001d0fa
void __cdecl Anim_RegisterNames(void)
{
    int g, i;

    if (g_missionHasGearG != 0) {
        /* names 0x10131954.. in steps of 12; ids 4 and 5 of each group without reload */
        for (g = 0; g < 3; g++) {
            for (i = 0; i < 22; i++) {
                int id = W9b_GearIds[i];

                Image_LoadById(g_animNames[g][i], (g << 8) | id,
                             (id == 4 || id == 5) ? 0 : 1);
            }
        }
    }
    if (g_missionHasV63 != 0)
        Image_LoadById((g_strV63SPINN), 0x4017, 0);
    if (g_missionHasV13 != 0)
        Image_LoadById((g_strV13SPINN), 0x5017, 0);
    if (g_missionHasGearSA != 0)
        W9b_Register(W9b_Stand3, 6);
    if (g_missionHasGearSN != 0)
        W9b_Register(W9b_Stand2, 7);
    if (g_missionHasGearD != 0) {
        /* the dismounts' names (g_dismountAnimNames, was 0x10131d20 in steps of 12) */
        for (g = 0; g < 3; g++) {
            for (i = 0; i < 16; i++) {
                int id = W9b_OtherIds[i];

                Image_LoadById(g_dismountAnimNames[g][i], 0x1000 | (g << 8) | id,
                             (id == 4 || id == 5) ? 0 : 1);
            }
        }
    }
}
