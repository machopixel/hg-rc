#include "../ai/image_free.h"
#include "../data/radio.h"
#include "../data/state9.h"
#include "../ai/image_load.h"
#include "../world/str_compare.h"
#include "../crt/heap_free.h"
#include "../util/access.h"
#include "../ai/anim_record.h"
#include "../ai/unit_pick.h"
#include "../ai/unit_anim.h"
#include "../hud/ai_choose.h"
#include "../world/keyboard_flush.h"
#include "../ai/target_step.h"
#include "../data/radio.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "../debug/error_system.h"
#include "radio_free.h"
static const char g_radioQueueBugText[24] = "RemoveBettyQueue: bug";

// FUNCTION: HGSIM 0x1001ffc8
RadioRequest *__cdecl Radio_FreeEntry(RadioRequest *obj)
{
    RadioRequest *req = (RadioRequest *)obj;
    void *old = req->next;

    req->inUse = 0;
    req->next = 0;
    if (req->firstData != 0)
        Heap_Free_100461d0(req->firstData);
    if (req->secondData != 0)
        Error_System(0x20, g_radioQueueBugText);
    return old;
}
