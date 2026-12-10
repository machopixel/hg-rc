#ifndef HG_SIM_RENDER_SCENE_FLUSH_H
#define HG_SIM_RENDER_SCENE_FLUSH_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../world/node_turn.h"

/*
 * Flushes the deferred list (entries at [0x1017d168], counts [0x1017d134], [0x101c9ea0], [0x1017d130]) through
 * 0x100a539e; the last [0x1017d130] entries with the render state 0x1014cae8 saved (Hud_SavePaneA) and changed,
 * then restored. Clears the three counts.
 */
void __cdecl Scene_FlushDeferred(void);

#endif
