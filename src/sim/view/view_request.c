#include "../fx/view_request.h"
#include "../util/access.h"
#include "../data/state9.h"
#include "view_request.h"

// FUNCTION: HGSIM 0x1009b362
void __cdecl View_RequestNext(void)
{
    if (g_gameMode == 4 && g_modeRequest == 4)
        g_modeRequest = (int32_t)(u32a)(5);
    else if (g_gameMode <= 2 && g_modeRequest <= 2)
        g_modeRequest = (int32_t)(u32a)(3);
}

// FUNCTION: HGSIM 0x1009b2fc
void __cdecl View_RequestNextIf4(void)
{
    if (g_gameMode == 4)
        View_RequestNext();
}
