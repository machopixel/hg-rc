#include "../misc/world_reset.h"
#include "../data/resstream.h"
#include <stdint.h>
#include "obj_floor.h"
#include "../ai/group_profile.h"
#include "sceneobj_all.h"
#include "../gear/model_alloc.h"
#include "../misc/fns_100d.h"
#include "look_alloc.h"
#include "str_compare.h"
#include "../files/crt_str.h"
#include "../util/access.h"
#include "cache_dump.h"
#include "world_read.h"
#include "keyboard_flush.h"
#include "../data/world.h"
#include "../data/crt9.h"
#include "../data/records10.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "../debug/debug_log.h"
#include "../debug/error_system.h"
#include "../files/res_free.h"
#include "../gear/wtb_set_3.h"
#include "../mission/mission_free.h"
#include "world_add.h"
#include "world_reset_2.h"
#include "../files/res_parse.h"
static const char g_textWorldLoadName[4] = "%s";  /* "%s" (was 0x10152614) */

// FUNCTION: HGSIM 0x100e122f
int __cdecl World_Reset(const char *s)
{
    int result = 0;
    union { uint8_t b[0x10]; ResKey k; } record;   /* the world file's resource key */
    ResStream out;
    ResStream *found;
    int digit;
    int i;

    Group_ResetAll();
    for (i = 0; i < 0x96; i++)
        g_worldLoad.gearModelSlots[i] = 0xffffffffu;
    g_worldLoad.gearModelCount = (int32_t)(u32a)(0);
    g_worldLoad.gearModelAt = (int32_t)(u32a)(0);
    Wtb_SetOffset(0, 0, 0);
    if (g_crtMbCurMax > 1)
        digit = Crt_IsCType((int)(signed char)s[0], 4);
    else
        digit = U16(((const uint8_t *)g_crtCtypeAt[0]) + (uint32_t)((int32_t)(uint8_t)s[0] * 2), 0) & 4; /* unsigned index: 1.2 used the signed character */
    if (digit != 0)
        record.k.id = (int16_t)Crt_AToI(s);
    else
        record.k.id = -1;
    Str_CopyN(record.k.name, s, 0xc);
    record.k.name[0xc] = 0;
    World_SetOffset(0);
    found = Res_ParseEntry(record.b, &out);
    if (found != 0 && Model_AllocBuffers() != 0) {
        result = World_ReadFile(found);
        Res_FreeData(found);
        Mission_FreeBlocks();
        Model_FreeBuffers();
        if (SceneObj_AllUsed() == 0)
            Error_System(0x4b, 0);
    }
    if (result == 0) {
        Error_System(0xb, g_textWorldLoadName, record.k.name);
        return 0;
    }
    return 1;
}
