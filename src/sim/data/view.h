/* The view's data, named (were HGSIM.DLL data addresses). */
#ifndef HG_SIM_DATA_VIEW_H
#define HG_SIM_DATA_VIEW_H

#include "viewstate.h"

#include <stdint.h>

/* The inset view's projection (Camera_PushOverride sets it from a view preset; its clip test Render_SphereVisible and its screen
   projections Render_ProjectInset / Render_ProjectPoint read it) (was 0x1036f1c0..0x1036f1db). */
typedef struct InsetProjection {
    float xHigh;                /* -scale / [0x1012b938] */
    float xLow;                 /* its negative */
    float yHigh;                /* the height * scale / the width / [0x1012b938] */
    float yLow;                 /* its negative */
    uint32_t zero;              /* set to 0 */
    float depth;
    float scale;                /* the scale / the preset's width: the divisor of the screen projection */
} InsetProjection;

extern InsetProjection g_insetProjection;

/* What Camera_PushOverride saves for Camera_PopOverride to take back: the dword [0x1017e650], the flag [0x1017d14c], the camera
   record [0x1014cae0] (0xe0 bytes) and the 0x68 bytes at 0x1014cae8 (were 0x1036f078, 0x1036f0cc, 0x1036f0e0,
   0x1036f1e0). */

/* The cells the object pass walks (View_VisibleCells / View_VisibleCellsOriginal / World_AllCells fill it, World_CellsNear for a
   point): grid cell lists, nearest ring first, ended by a 0; 82 cells at most (was 0x1036f2a0..0x1036f3eb). */
#define VISIBLE_CELLS_MAX 82
struct CellHead;
extern struct CellHead * g_visibleCells[VISIBLE_CELLS_MAX + 1];

/* The visible-cell walk's working values (View_VisibleCellsOriginal / View_VisibleCells, World_CellsNear, World_InitRings's reset), in
   the original's order (was 0x1036f3ec..0x1036f40f), and the quarter of a cell World_CellsNear picks (was 0x1036f248). */
typedef struct CellWalk {
    int32_t step;               /* the step within the phase */
    int32_t startA;             /* the first phase's start in its ring table (by the camera's octant) */
    int32_t startB;             /* the second phase's */
    int32_t row;                /* the camera's (or the point's) grid row */
    int32_t phase;              /* 0 or 1 */
    int32_t col;                /* its grid column */
    int32_t corner;             /* World_CellsNear's corner counter, 0..4 */
    int32_t phaseSteps[2];      /* the steps of each phase (2 / 3 or 4 / 4) */
} CellWalk;

extern CellWalk g_cellWalk;
extern uint32_t g_cellQuarter;  /* u * 2 + v: the quarter of the cell the point lies in */

/* Set once the display has been locked for 16-bit drawing (was 0x1017b984). */
extern int32_t g_displayLocked;

/* cos and sin of atan(i / 16) for i < 0x320: Math_BuildFovTables fills them, Camera_Viewport (the camera's field of view) reads them
   (was 0x10370d20 and 0x1036f860). */
#define FOV_STEPS 0x320
extern float g_fovCos[FOV_STEPS];
extern float g_fovSin[FOV_STEPS];

#endif
