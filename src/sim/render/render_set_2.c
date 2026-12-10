#include "../fx/data_unscramble.h"
#include "../data/renderstate.h"
#include "../data/records9.h"
#include "render_set_2.h"

// FUNCTION: HGSIM 0x100332e9
void __cdecl Render_SetForceSubmit(int unused, int value)
{
    (void)unused;
    g_renderOptions.forceSubmit = value == 0;
}

// FUNCTION: HGSIM 0x1003cba3
int32_t __cdecl Sky_NightFlag(int unused)
{
    (void)unused;
    return *((int32_t *)&g_entryBlock.word);
}
