#include "../data/units.h"
#include "../data/gearblock.h"
#include "../world/str_compare.h"
#include "../crt/crt_str.h"
#include "../util/access.h"
#include "crt_f.h"
#include "../crt/crt_f_2.h"
#include "../gfx/resource_load.h"
#include "../hud/gfx_draw_2.h"
#include "../data/files.h"
#include "../data/menu.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_compare.h"
#include "path_in.h"

// FUNCTION: HGSIM 0x100474db
char *__cdecl Path_InFolder(const char *name)
{
    char *buf = (g_pathBuffer);
    int i;

    for (i = 0; i < 0x50; i++)
        buf[i] = 0;
    /* 1.2 wrote "folder\name" here when HEAVYGEARPATH had set a folder; the variable is no longer read, so the
       folder is always empty and the name is used as it is */
    Str_Copy(buf, name);
    return (g_pathBuffer);
}
