#ifndef HG_SIM_MISSION_NAMEGROUP_ENSURE_H
#define HG_SIM_MISSION_NAMEGROUP_ENSURE_H
#include <stdint.h>
#include "../weapon/weapon_check.h"

/*
 * Makes sure a name group is known: for kind (+0x40) 3 looks the name (+0x20) up among the first [0x1017e6cc]
 * groups of the table 0x10ac1b00 (0xe bytes each, group number +0; names 0x300 bytes apart at 0x10a51ac0),
 * else among groups 0x100..[0x10152480]-1 with Str_CompareN. A found index goes to [out+0x40]. Otherwise a new
 * group is registered (kind 3: textures name+number for the numbers +0x4c..+0x50, Texture_SetGroup, fields from
 * 0xb5 / +0x54; other kinds: Texture_Register of the name) and its index goes to [out+0x40]; the counters stop at
 * 0xff / 0x1ff. Returns 0 for a null info or an empty name, else 1.
 */
int __cdecl NameGroup_Ensure(void *info, void *out);

/*
 * Builds a name record (word +8 and the 12 characters +0xa of src); a record whose word is -1 or -2 and whose
 * name starts with '^' takes the next name of the list [0x1017e688] (12-byte entries, names at +8; position
 * 0x1017e690, count 0x1017f118) or reports error 0x39 (no list) / 0x3b (list used up) through 0x100bc280 and gives up. Then
 * finds the object with 0x100278c0 (error 0x34 when missing), calls visit(object), releases it with
 * Res_FreeData and returns visit's answer & 1 (0 when nothing was visited).
 */
int __cdecl NameRecord_Build(void *src, W7qVisitFn visit);

#endif
