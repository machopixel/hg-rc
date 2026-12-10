#ifndef HG_VIEW_DETAIL_H
#define HG_VIEW_DETAIL_H

/*
 * The detail settings the game runs with (all on, the finest gear level). Always on: the maximum view distance and
 * the finest level
 * of detail, with no switch (the words "nodetail" / "nolod" are gone).
 */
#include <stdint.h>
#include "../data/drawsort.h"

/* UpdateGearLods (0x1003b534), every frame: every gear level 0, the player's 0, other gears with flag 2 level 1. */
void __cdecl View_UpdateGearLods(void);
/* The option setters, value 0 off / 1 on (-1 asks): textures (0x100988fc) and terrain textures (0x100989a1) take
   (unused, value) and return the value; particles (0x10090d15), lights (0x100585c4), shadows (0x100ac603). */
int __cdecl View_SetTextures(int unused, int value);
int __cdecl View_SetTerrainTextures(int unused, int value);
int __cdecl View_SetParticles(int value);
int __cdecl View_SetLights(int value);
int __cdecl View_SetShadows(int value);
/* SetCurrentCamera (0x100d1f90): the main camera's far plane past the whole map, sub-objects at any distance,
   the bigger polygon soft limit; CameraViewport (0x100d2306): the LOD scale at its finest. */
void __cdecl View_SetCurrentCamera(void *camera);
void __cdecl View_CameraViewport(void *camera);
/* AllocPolyBuffers (0x100a8816): RenderInit's polygon arena and sort buffer, at least these. */
#define VIEW_POLY_ARENA_KIB 16384
#define VIEW_POLY_SORT_ENTRIES 32000
int __cdecl View_AllocPolyBuffers(int arenaKiB, int sortEntries);
/* SortByDepth (0x100a4700): the draw list's depth sort, first..last inclusive, 8-byte entries, farthest first. */
void __cdecl View_SortByDepth(SortEntry *first, SortEntry *last);
/* VisibleCells (0x10087d83): every non-empty grid cell, nearest ring first, into the list g_visibleCells. */
void __cdecl View_VisibleCells(const float *camera);

#endif
