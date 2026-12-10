#include "../gear/gearflags_bit10.h"
#include "../util/access.h"
#include "../data/camera.h"
#include "../data/force.h"
#include "../data/gear.h"
#include "force_request12.h"

/* One "effect code" record: flags, angle, code (in value); bit 2 = new code. */
static void W2k_FfCode(ForceRecord *rec, uint32_t a, uint32_t code)
{
    rec->flags |= 1;
    rec->angle = a;
    if (rec->value != code) {
        rec->flags |= 2;
        rec->value = code;
    }
}

/* The jolt record (rec[3]): flag, angle, strength, code; bit 3 = new code. */
static void W2k_FfJolt(uint32_t a, uint32_t code, uint32_t strength)
{
    g_forceTable.rec[3].flags |= 1;
    g_forceTable.rec[3].angle = a;
    if (g_forceTable.rec[3].code != code) {
        g_forceTable.rec[3].flags |= 8;
        g_forceTable.rec[3].code = code;
        g_forceTable.rec[3].value = strength;
    }
}

// FUNCTION: HGSIM12 0x100382fb
void __cdecl Force_Request12(unsigned kind, int32_t a, uint32_t b, uint32_t c)
{
    if (c > 100)
        c = 100;
    if (b > 100)
        b = 100;
    if (a > 0x167)
        a = 0x167;
    else if (a < 0)
        a += 0x168;
    switch (kind) {
    case 0:
        W2k_FfJolt((uint32_t)a, 0x1e, 0xa);
        break;
    case 1:
        W2k_FfJolt((uint32_t)a, 0x3c, 0x14);
        break;
    case 2:
        W2k_FfJolt((uint32_t)a, 0x78, 0x1e);
        break;
    case 3:
        W2k_FfCode(&g_forceTable.rec[2], (uint32_t)a, 0x1e);
        break;
    case 4:
        W2k_FfCode(&g_forceTable.rec[2], (uint32_t)a, 0x21);
        break;
    case 5:
        W2k_FfCode(&g_forceTable.rec[2], (uint32_t)a, 0x23);
        break;
    case 6:
        W2k_FfCode(&g_forceTable.rec[2], (uint32_t)a, 0x2d);
        break;
    case 7:
        W2k_FfCode(&g_forceTable.rec[2], (uint32_t)a, 0x32);
        break;
    case 8:
        W2k_FfCode(&g_forceTable.rec[2], (uint32_t)a, 0x37);
        break;
    case 9:
    case 11:
        W2k_FfCode(&g_forceTable.rec[4], (uint32_t)a, 0x1e);
        break;
    case 10:
        W2k_FfJolt((uint32_t)a, 0x78, 0x28);
        break;
    case 12:
        g_forceTable.rec[5].flags |= 1;
        g_forceTable.rec[5].angle = (uint32_t)a;
        g_forceTable.rec[5].value = b;
        break;
    case 13:
        g_forceTable.rec[6].flags |= 1;
        if (g_forceTable.rec[6].value != b) {
            g_forceTable.rec[6].flags |= 2;
            g_forceTable.rec[6].value = b;
        }
        break;
    case 14:
        g_forceTable.rec[1].flags |= 1;
        g_forceTable.rec[1].angle = (uint32_t)a;
        g_forceTable.rec[1].value = b;
        break;
    case 15:
        g_forceTable.rec[7].flags |= 1;
        if (g_forceTable.rec[7].value != b) {
            g_forceTable.rec[7].flags |= 2;
            g_forceTable.rec[7].value = b;
        }
        if (g_forceTable.rec[7].angle != (uint32_t)a) {
            g_forceTable.rec[7].flags |= 4;
            g_forceTable.rec[7].angle = (uint32_t)a;
        }
        break;
    case 16:
        g_forceTable.rec[0].flags |= 1;
        g_forceTable.rec[0].angle = (uint32_t)a;
        g_forceTable.rec[0].value = b;
        if (g_forceTable.rec[0].level != c) {
            g_forceTable.rec[0].flags |= 0x10;
            g_forceTable.rec[0].level = c;
        }
        break;
    case 17:
        g_forceTable.rec[8].flags |= 1;
        if (g_forceTable.rec[8].angle != (uint32_t)a) {
            g_forceTable.rec[8].flags |= 4;
            g_forceTable.rec[8].angle = (uint32_t)a;
        }
        break;
    default:
        break;
    }
}
