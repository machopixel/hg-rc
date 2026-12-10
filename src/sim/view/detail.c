/*
 * The detail settings the game runs with. Always on (no
 * hgrc.cfg switch).
 */
#include "detail.h"
#include "../data/drawsort.h"
#include "../data/units.h"
#include <float.h>
#include "view.h"
#include "../fx/fx_switch.h"
#include "../render/light_set.h"
#include "../weapon/cd_drive.h"
#include "../files/settings_get_3.h"
#include "../render/light_set_2.h"
#include "../misc/plugin_load.h"
#include "../hud/render_submit.h"
#include "camera_make.h"
#include "mat3x4_invert.h"
#include "../world/node_world.h"
#include "../render/scene_offer.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../files/settings_hud.h"
#include "../files/settings_set_4.h"
#include "../gear/gear_set.h"
#include "../render/render_project.h"
#include "../world/world_all.h"


typedef int(__cdecl *SetGearLodFn)(int id, int level);

/*
 * UpdateGearLods, run every frame. The original gives level 0 to the nearest
 * gear only, level 1 to the next two and to others within 13000 x LOD scale
 * (six at most), then 2 or 3 by distance. Its rules that do not depend on
 * distance stay: the player's gear always 0, and other gears with flag 2
 * always 1.
 */
void __cdecl View_UpdateGearLods(void)
{
    SetGearLodFn setGearLod = (SetGearLodFn)Gear_SetLod;
    int count = *((int *)&g_unitCount);                             /* number of gears in the mission */
    int player = *((int *)&g_playerSelf);                            /* index of the player's gear */
    int i;

    for (i = 0; i < count; i++) {
        UnitPtr gear = PTRTAB(i);                                    /* its number, flags and LOD word (1.0 +0x24) */
        int level = i != player && (gear->flags.s16 & 2) ? 1 : 0;

        if ((int)gear->at024 != level && setGearLod(gear->number.s32, level))
            gear->at024 = (uint32_t)level;
    }
}

/* Option setters, value 0 off / 1 on (-1 asks for the current value). */

/* The two texture setters take (unused, value): the value is the second argument
 * and is stored at +0x14 / +0x18 of the settings saved to HGSND.CFG. */
int __cdecl View_SetTextures(int unused, int value)
{
    (void)value;
    Settings_SetTextures((uint32_t)unused, 1);
    return 1;       /* the original leaves the value it was given in eax */
}

int __cdecl View_SetTerrainTextures(int unused, int value)
{
    (void)value;
    Settings_SetTerrainTextures(unused, 1);
    return 1;       /* the original leaves the value it was given in eax */
}

int __cdecl View_SetParticles(int value)
{
    /* the C switch (1.0's original keeps 1.0's record size, wrong for 1.2's particle pool) */
    return Fx_Switch(value == -1 ? -1 : 1);
}

int __cdecl View_SetLights(int value)
{
    return Light_Switch(value == -1 ? -1 : 1);
}

int __cdecl View_SetShadows(int value)
{
    return Settings_HudItems(value == -1 ? -1 : 1);
}

/*
 * SetCurrentCamera (0x100d1f90): copies the camera into the globals the renderer uses. The main camera gets a far
 * plane past the whole map; sub-objects are drawn at any distance; the polygon soft limit follows the bigger buffers
 * (RenderInit writes 2900 there after allocating them).
 */
#define VIEW_FAR 1000000.0f
#define VIEW_POLY_SOFT_LIMIT (VIEW_POLY_SORT_ENTRIES - 100)

void __cdecl View_SetCurrentCamera(void *camera)
{
    if (camera == (void *)&g_mainCamera) {           /* the main camera; +0x40 its far plane */
        float *farPlane = (float *)((unsigned char *)camera + 0x40);

        if (*farPlane < VIEW_FAR)
            *farPlane = VIEW_FAR;
    }
    Camera_MakeCurrent(camera);
    Render_WrapPluginRender();
    g_viewDepthScale = FLT_MAX;             /* (far - near) / 2: sub-objects drawn within it */
    g_polyLimit = (uint32_t)(int32_t)(VIEW_POLY_SOFT_LIMIT);
}

/* CameraViewport (0x100d2306): the camera's projection, with the LOD scale at +0xb8 (model LOD switch distances
   are multiplied by it) at its finest. */
void __cdecl View_CameraViewport(void *camera)
{
    Camera_Viewport((uint8_t *)camera);
    *(float *)((unsigned char *)camera + 0xB8) = 1e20f;
}

/* AllocPolyBuffers (0x100a8816), called once by RenderInit with (1024, 3000): larger buffers, so a whole-map view
   does not drop polygons. */
int __cdecl View_AllocPolyBuffers(int arenaKiB, int sortEntries)
{
    if (arenaKiB < VIEW_POLY_ARENA_KIB)
        arenaKiB = VIEW_POLY_ARENA_KIB;
    if (sortEntries < VIEW_POLY_SORT_ENTRIES)
        sortEntries = VIEW_POLY_SORT_ENTRIES;
    return Poly_AllocBuffers(arenaKiB, sortEntries);
}

/*
 * SortByDepth (0x100a4700): quicksort of the inclusive range, farthest first. The same partitioning as the original
 * (Scene_SortByDepth), so the result (including the order of equal depths) is identical, but it recurses only into
 * the smaller half, so the stack stays small with the bigger buffers. Like the original it may read the depth one
 * entry past last; the sort array is followed by spare space.
 */
static void View_SortRange(SortEntry e[], int32_t first, int32_t last)
{
    while (last > first) {
        int32_t i = first, j = last + 1;
        SortEntry t;
        float pivot = e[first].depth.f32;

        for (;;) {
            do {
                i++;
            } while (e[i].depth.f32 > pivot && i <= last);
            do {
                j--;
            } while (!(e[j].depth.f32 >= pivot) && j >= first);
            if (i >= j)
                break;
            t = e[i];
            e[i] = e[j];
            e[j] = t;
        }
        t = e[first];
        e[first] = e[j];
        e[j] = t;

        if (j - first < last - j) {
            if (first < j - 1)
                View_SortRange(e, first, j - 1);
            first = j + 1;
        } else {
            if (j + 1 < last)
                View_SortRange(e, j + 1, last);
            last = j - 1;
        }
    }
}

/* first .. last (inclusive) are entries of one sort list; as indices from first, the same steps */
void __cdecl View_SortByDepth(SortEntry *first, SortEntry *last)
{
    int32_t n = (int32_t)(&last[0] - &first[0]);     /* the entries between them */

    View_SortRange(first, 0, n);
}

/*
 * VisibleCells (0x10087d83): the list of grid cells the object pass walks. The original (View_VisibleCellsOriginal)
 * takes the camera's cell and the 5 or 8 cells in front of it, which is what limits the view to about 55k-111k units.
 * This lists every cell, nearest ring first, so if the polygon buffers ever fill it is the far scenery that is
 * dropped. The fall-backs are the original's.
 */
#define VIEW_GRID_CELLS 9
#define VIEW_GRID_CELL_SIZE 55562.0f
#define VIEW_GRID_ORIGIN_X 254008.0f
#define VIEW_GRID_ORIGIN_Z 246044.5f
#define VIEW_CELL_LIST_MAX 82


void __cdecl View_VisibleCells(const float *camera)
{
    CellHead **list = g_visibleCells;                          /* null-ended, 82 entries at most */
    int count = 0, row, col, ring;

    if (g_world.gridOn == 0 || camera == NULL) {     /* the grid off, or no camera */
        list[0] = g_world.currentCell;
        list[1] = 0;
        return;
    }
    /* As the original: truncate, add 0.5, truncate again. */
    row = (int)((float)(int)((camera[0] + VIEW_GRID_ORIGIN_X) / VIEW_GRID_CELL_SIZE) + 0.5f);
    col = (int)((float)(int)((camera[2] + VIEW_GRID_ORIGIN_Z) / VIEW_GRID_CELL_SIZE) + 0.5f);
    g_cellWalk.row = row;
    g_cellWalk.col = col;
    if (row < 0 || row >= VIEW_GRID_CELLS || col < 0 || col >= VIEW_GRID_CELLS) {
        World_AllCells();     /* every cell */
        return;
    }

    for (ring = 0; ring < VIEW_GRID_CELLS; ring++) {
        int r, c;

        if (ring > 0 && g_world.oneCell != 0)       /* one cell only */
            break;
        for (r = row - ring; r <= row + ring; r++) {
            for (c = col - ring; c <= col + ring; c++) {
                GridCell *cell;
                CellHead *entry;
                void *volume;

                if (r != row - ring && r != row + ring && c != col - ring && c != col + ring)
                    continue; /* inside the ring: listed already */
                if (r < 0 || r >= VIEW_GRID_CELLS || c < 0 || c >= VIEW_GRID_CELLS)
                    continue;
                cell = &g_world.cells[r][c];
                entry = cell->head.entry;
                if (entry == NULL || entry->objects == NULL)
                    continue; /* empty cell */
                volume = (void *)(uintptr_t)cell->volume;
                /* The camera's own cell is always listed, as in the original. */
                if (ring > 0 && volume != NULL && Render_ObjectFilter(volume) != 0 /* 0 = visible */)
                    continue;
                if (count < VIEW_CELL_LIST_MAX)
                    list[count++] = entry;
            }
        }
    }
    list[count] = 0;
}
