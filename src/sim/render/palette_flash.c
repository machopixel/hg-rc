#include "../util/access.h"
#include "../hud/hud_draw_9.h"
#include "../fx/palette_load.h"
#include "palette_flash.h"
#include "palette_load_2.h"

// FUNCTION: HGSIM 0x10061b62
uint32_t __cdecl Palette_Flash(void)
{
    return Palette_Fade(0x11, 0x16a, 1);
}
