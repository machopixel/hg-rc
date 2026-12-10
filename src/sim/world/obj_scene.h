#ifndef HG_SIM_WORLD_OBJ_SCENE_H
#define HG_SIM_WORLD_OBJ_SCENE_H
#include <stdint.h>
#include "../view/obj_scene.h"

/* ---- world/obj_scene.c ---- */
/*
 * The colour-selection word of a scene object for the current world ([0x1014c4c8 + 4 * [0x1015d1ac]], whose
 * dword +0x74 points at a table of words): 0 without a world, object or `arg`; the object's class bits (word
 * +0 & 0xf000) when they are 0x8000 or 0x9000; otherwise 0xf0 when [0x1014cb28] is set, or-ed with a table
 * word chosen by the record at object +0x24 (its word +2): class 0x100 = table[Unit_SideOf(record word
 * +0x24)], 0x200 = table[3 + Target_SideOf(record word +0x24)], 0x400 = table[6], 0x800 = 1; else by its bits
 * 0xf0: 0x10/0x20/0x60 = `fallback` (replacing the 0xf0), 0x40/0x50/0x80 = table[7/8/9], others = 1.
 */
struct ModelPoly;
struct SceneVertex;
struct ProjVertex;
struct MeshBlock;
uint32_t __cdecl Obj_SceneColour(const struct ModelPoly *obj, const void *arg, uint32_t fallback);

#endif
