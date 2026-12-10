#include "sceneobj_list.h"
#include "../data/sceneobject.h"
#include "../util/access.h"
#include "../data/scene.h"
#include "../data/records9.h"

#define RECORD(i) (SOBJ_AT((i)))
#define LIST(i) (&(RECORD(i))->at084)

// FUNCTION: HGSIM 0x100b41dc
struct TimerNode *__cdecl SceneObj_AddTask(int index, WorldTaskRt task, uint32_t interval, char *arg)
{
    return Timer_Add(LIST(index), task, interval, arg);
}

// FUNCTION: HGSIM 0x100b4213
void __cdecl SceneObj_UpdateLists(void)
{
    int i;

    for (i = 0; i < ((int32_t)g_sceneObjs.fieldCount); i++) {
        if (((RECORD(i))->flags & 0x800) == 0 && (RECORD(i))->at084 != 0)
            Timer_RunDue(LIST(i));
    }
}

// FUNCTION: HGSIM 0x100b42aa
void __cdecl SceneObj_ListClear(int index)
{
    Timer_RemoveAll(LIST(index));
}
