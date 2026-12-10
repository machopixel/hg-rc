#include "../menu/screen_publish.h"
#include "../view/screen_types.h"
#include <stdint.h>
#include "../world/slot_delete.h"
#include "../util/access.h"
#include "../data/display.h"
#include "../data/records9.h"
#include "palette_clear.h"

// FUNCTION: HGSIM 0x100877a5
void __cdecl Palette_ClearSource(void)
{
    g_paletteSource->pixels = 0;
}
