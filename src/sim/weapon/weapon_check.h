/*
 * Functions of HGSIM.DLL at 0x100d191d..0x100db259.
 *
 * Callees (original addresses): 0x100c398d (record, block) 0x100bc280 (error code, format) the game's error report
 * 0x100278c0 (name record, out buffer) -> object 0x100599a0 (name) -> object
 */
#ifndef HG_SIM_UNSORTED_100D_W7Q_H
#define HG_SIM_UNSORTED_100D_W7Q_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

typedef void(__cdecl *W7qRecordFn)(void *record, void *block);
typedef void(__cdecl *W7qErrorFn)(int code, const void *format);
typedef void *(__cdecl *W7qFindNamedFn)(const void *name, void *out);
typedef void *(__cdecl *W7qLoadNamedFn)(const char *name);
struct ResStream;
typedef int(__cdecl *W7qVisitFn)(struct ResStream *object);

/* ---- weapon/weapon_check.c ---- */
/*
 * Walks the records of the block (0x128 bytes each from [block+0x84]) in the order Weapon_SelectNext(block, 0)
 * selects them (selection dword +0x4fc, restored at the end), starting with the record after the selected one,
 * until the selection comes round again; each record with state (+8) 1 is set up as in Weapon_CheckLocks.
 */
void __cdecl Weapon_ForEachSelected(GearPtr block);
/*
 * For records 0..[block+0x4f8]-1: a record with state (+8) 1 whose type entry (0xd6 bytes at g_weaponDefs,
 * number +4) has kind (+0x10) 0x3d while its +0x20 is not -2 sets flag 0x800 in the block's word +0x562;
 * other such records get state 2. Then +0x2c comes from the type entry, +0x10 is cleared, 0x100c398d(record,
 * block) runs, and +0x18/+0x1c get the low byte / bits 0xf00 of the dword +0xf0 of [block] when the type has
 * bit 1 at +0x86 and the block's word +0x560 has 0x80 (else 0). Nothing for a null block.
 */
void __cdecl Weapon_CheckLocks(GearPtr block);

#endif
