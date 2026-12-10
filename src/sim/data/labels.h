/* The HUD's shape labels, named (was HGSIM.DLL data 0x101362e0..0x1013809f). */
#ifndef HG_SIM_DATA_LABELS_H
#define HG_SIM_DATA_LABELS_H


#include <stdint.h>

#define HUD_LABEL_SETS 4    /* layout (0 or 1) + 2 * the HUD preset [0x101c64f0] */
#define HUD_LABELS 0x77

/* The names of the HUD's shapes, per set; the table 0x109e8480 points at the current set's (Cockpit_LoadLayout, Hud_GlitchTick,
   Sim_1006a12d). Up to 8 characters each, in 16-byte entries. */
extern char g_hudLabels[HUD_LABEL_SETS][HUD_LABELS][16];

/* The current set: the name per shape, a pointer into g_hudLabels, which the HUD draws by
   (Cockpit_LoadLayout fills it; Hud_GlitchTick changes single names, Score_RecordKill all of them) (was 0x109e8480). */
extern char * g_hudShapeNames[HUD_LABELS];

#endif
