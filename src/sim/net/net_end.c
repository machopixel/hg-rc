#include "../view/camera_path_2.h"
#include "../util/access.h"
#include "net_send.h"
#include "../crt/crt_c.h"
#include "../gfx/resource_load.h"
#include "../mission/objective_evaluate.h"
#include "../data/camera.h"
#include "../data/menu.h"
#include "../data/records9.h"
#include "net_end.h"

// FUNCTION: HGSIM 0x10041a16
void __cdecl Net_EndGame(void)
{
    if (g_w34NetOver != 0)          /* 1.2 (0x10035801): ignored once the game is over */
        return;
    Objective_EvaluateAll();
    if (g_gameOver == 0) {
        g_gameOver = 1;
        g_endStarted = 0;
        g_endQuitTick = 0;
    }
}
