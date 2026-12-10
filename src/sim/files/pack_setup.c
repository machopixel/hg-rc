#include "../gear/heap_alloc.h"
#include "../util/access.h"
#include "../../platform/force.h"
#include "../../platform/plat.h"
#include "../data/pack.h"
#include "../data/state9.h"
#include "../data/strings10.h"
#include "pack_setup.h"

/* a method name against a DLL name, letter case aside (as Windows matched the file name) */
static int W4v_SameName(const char *a, const char *b)
{
    for (; *a != 0 || *b != 0; a++, b++) {
        char x = *a >= 'A' && *a <= 'Z' ? (char)(*a + 32) : *a, y = *b >= 'A' && *b <= 'Z' ? (char)(*b + 32) : *b;

        if (x != y)
            return 0;
    }
    return 1;
}

// FUNCTION: HGSIM 0x100bcc50
int __cdecl Pack_SetupUnpackers(void)
{
    uint32_t i;

    for (i = 1; i < g_pack.unpackerCount + 1u; i++) {
        PackUnpacker *entry = &g_pack.unpackers[i];
        uint32_t kind = PACK_UNPACKER_UNKNOWN;

        if (W4v_SameName(entry->name, "pkware.dll"))
            kind = PACK_UNPACKER_PKWARE;
        else if (W4v_SameName(entry->name, "zlib.dll"))
            kind = PACK_UNPACKER_ZLIB;
        entry->library = 0;                     /* no library handle */
        entry->kind = kind;
    }
    return 1;
}
