/*
 * Game functions of HGSIM.DLL around 0x10050000..0x1005ffff with uninitialised locals in the original (the
 * model loader and its callers), settled by the shipped data.
 */
#ifndef HG_SIM_UNSORTED_1005_W14_H
#define HG_SIM_UNSORTED_1005_W14_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

struct DesignRecord;
/*
 * Builds a gear record obj from its design (GDF resource): the flags +0xbcb / +0xbcf / +0xbd3 and +0x613 from the
 * design, then for each of its parts (design +0xb0 of them, 0x6c bytes each from design +0xc8: kind, sub-kind, size,
 * flags word, the system word and 20 more words) the totals of its kind's tables (1 cockpit and sensors, 2 the
 * chassis: armour, class 1..5 by sub-kind, the chassis columns and jump jets, 3 / 4 armour, 5 / 6 engine, 7 the
 * locomotion, 8..16 a weapon mount: its POF segment found in the model (Tree_FindByNameUpper, "the POF seg %s is missing"
 * when not), a weapon slot +0x84 and a link +0x8c filled), and the system entry +0x88 of each kind 1..16. Then the
 * weight, GearStat_StepRatio / GearStat_RatioFactor / GearStat_RatioStep for the top speed and the scale of the 17 systems, the speed
 * +0x4d4, the class +0xbdb, the totals +0xbab..+0xbe7, the jump jets +0x510.., and Gear_CountParts. Returns 1.
 */
int __cdecl Gear_BuildFromDesign(GearPtr obj, struct DesignRecord *design);

/*
 * Builds a gear record from a design: a gear design (kind +0x8c == 2) goes to Gear_BuildFromDesign; any other (the old part
 * format, kinds 1..0x2c) sums its parts' words into the class, armour, sensors, weights and the system entries +0x88,
 * fills a weapon slot and links for each mount kind (0x21..0x2c, POF segments "pof_...", Tree_FindByNameUpper), takes the
 * flags +0xbcb / +0xbcf / +0xbd3 / +0x613 from the design header, and ends with Gear_CountParts and
 * Gear_ClampScaled(obj, weight, weight sum). Returns 1 (or the answer of Gear_BuildFromDesign).
 */
int __cdecl Gear_BuildDesign(GearPtr obj, struct DesignRecord *design);

#endif
