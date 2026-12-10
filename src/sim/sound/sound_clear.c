#include "../gear/model_set.h"
#include "../data/soundnames.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "sound_clear.h"

// FUNCTION: HGSIM 0x1000df50
void __cdecl Sound_ClearNames(void)
{
    int i;

    *((uint32_t *)&g_nameEntryCount) = 0;
    for (i = 0; i < 0x100; i++) {
        SOUND_FILE_NAME(i)->uses = 0;
        SOUND_FILE_NAME(i)->name[0] = 0;
    }
}

// FUNCTION: HGSIM 0x1000e510
uint8_t *__cdecl Sound_NameText(int index)
{
    return (uint8_t *)SOUND_FILE_NAME(index)->name;
}
