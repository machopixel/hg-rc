#include "screenshot_code.h"
#include "../gear/net_on.h"
#include "../view/camera_reset.h"
#include "../view/camera_path_2.h"
#include "../misc/filerec_copy.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../data/files.h"
#include "../data/screen9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "screenshot_write.h"
static const char g_formatScreenshot[12] = "hg%04d.tga";  /* "hg%04d.tga" (was 0x1013b2d0) */

// FUNCTION: HGSIM 0x100473e4
void __cdecl Screenshot_Save(void)
{
    char name[16];
    int32_t number = g_screenshotNumber;

    if (number >= 1000)
        return;
    g_screenshotNumber = (int32_t)(u32a)((uint32_t)number + 1u);
    Crt_SPrintf(name, g_formatScreenshot, number);          /* "hg%04d.tga" */
    Screenshot_WriteTga(name, (int32_t)(g_screen.lastX + 1u), (int32_t)(g_screen.lastY + 1u),
                        (int32_t)(g_screen.rect.maxX + 1u), BYTES(g_screen.rect.pixels));
}

/* The byte table at 0x1004b9ef folded with the jump table at 0x1004b95b: code -> result. */
static const uint8_t W9f_CodeMap[0x5f] = {
    0, 2, 2, 1, 0, 4, 4, 4, 4, 0, 0, 0, 0, 3, 3, 3, 3, 0, 0, 0, 0, 0, 6, 6, 6, 0, 0, 5, 5, 5, 0, 0,
    7, 14, 16, 13, 15, 0, 11, 9, 0, 12, 10, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 6, 5,
    5, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 6, 5, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4,
};

// FUNCTION: HGSIM 0x1004b8b0
uint32_t __cdecl Screenshot_CodeMap(uint32_t code)
{
    if (code > 0x5e)
        return 0;
    return W9f_CodeMap[code];
}
