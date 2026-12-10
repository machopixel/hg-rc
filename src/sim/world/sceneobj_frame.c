#include "sceneobj_frame.h"
#include "../data/sceneobject.h"
#include "../util/access.h"
#include "sceneobj_list.h"
#include "../sound/mono_clear.h"
#include "../files/cache_compare.h"
#include "../files/crt_f.h"
#include "../crt/crt_fmt.h"
#include "../ai/debug_file.h"
#include "../hud/cache_load.h"
#include "sceneobj_load.h"
#include "keyboard_flush.h"
#include "../view/detail.h"
#include "../data/platform.h"
#include "../data/scene.h"
#include "../data/texts.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "sceneobj_link_2.h"

typedef void(__cdecl *Fn100b469d)(void);
typedef void(__cdecl *Fn1003b534)(void);
typedef void(__cdecl *Fn100bc280)(uint32_t a, uint32_t b);
typedef void(__cdecl *Fn100b48de)(int index, uint32_t value);
typedef uint8_t *(__cdecl *Fn10100620)(const void *key, uint32_t base, uint32_t count, uint32_t size, const void *compare);
typedef void(__cdecl *Fn100fc780)(char *buf, const char *format, uint32_t a, uint32_t b);
typedef void(__cdecl *Fn1005f9aa)(char *buf);

// FUNCTION: HGSIM 0x100b388a
void __cdecl SceneObj_FrameUpdate(void)
{
    if (g_sceneObjs.loadPending != 0) {
        g_sceneObjs.entryFlag = 1;
        SceneObj_PropagateHidden();
        g_sceneObjs.loadPending = 0;
        g_sceneObjs.entryFlag = g_sceneObjs.loadPending;
    }
    View_UpdateGearLods();
    SceneObj_UpdateLists();
}

// FUNCTION: HGSIM 0x100b418e
void __cdecl SceneObj_LoadAll(void)
{
    int i;

    for (i = 0; i < ((int32_t)g_sceneObjs.fieldCount); i++)
        SceneObj_LoadModel(i, (SOBJ_AT(i))->value);
}
