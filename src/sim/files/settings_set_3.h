#ifndef HG_SIM_FILES_SETTINGS_SET_3_H
#define HG_SIM_FILES_SETTINGS_SET_3_H
#include "../weapon/fx_new.h"
#include <stdint.h>
#include "../fx/fx_new.h"
#include "../routines.h"

/* [[0x1015d1b8] + 0x64] = value. The first argument is not used. */
void __cdecl Settings_SetWord64(int unused, uint32_t value);

/* Settings_HudItems(-1). The argument is not used. */
int __cdecl Settings_GetShadows(int unused);

/* Settings_HudItems(value); then [[0x1015d1b8] + 0x30] = value. The first argument is not used. */
void __cdecl Settings_SetShadows(int unused, int value);

/* Settings_SetEffects(a, b); Render_SetForceSubmit(a, b); [[0x1015d1b8] + 0x1c] = b. */
void __cdecl Settings_SetDetail(int a, int b);

#endif
