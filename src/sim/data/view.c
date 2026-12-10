/* The view's data (see view.h). All zero in the DLL's stored data. */
#include "view.h"

uint32_t g_cellQuarter;

typedef char InsetProjectionSize[sizeof(InsetProjection) == 0x1c ? 1 : -1];     /* the layout above */
typedef char CellWalkSize[sizeof(CellWalk) == 0x24 ? 1 : -1];
int32_t g_displayLocked = 0;
InsetProjection g_insetProjection = {0};
struct CellHead * g_visibleCells[VISIBLE_CELLS_MAX + 1] = {0};
CellWalk g_cellWalk = {0};
float g_fovSin[FOV_STEPS] = {0};
float g_fovCos[FOV_STEPS] = {0};
