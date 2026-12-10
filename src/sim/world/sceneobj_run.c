#include "../files/array_binary.h"
#include "../data/sceneobject.h"
#include "../ai/timer_run.h"
#include "str_compare.h"
#include "bits_of.h"
#include "../files/cache_compare.h"
#include "../data/texts.h"
#include "../routines.h"
#include "../data/records9.h"
#include "../core/timer_run.h"
#include "sceneobj_run.h"

// FUNCTION: HGSIM 0x100b42d5
void __cdecl SceneObj_RunTimers(int n)
{
    Timer_RunAll(SOADDR(SOBJ_AT(n), at084));
}
