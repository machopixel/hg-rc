#include "input_binding.h"
#include "../util/access.h"
#include "../crt/crt_get_2.h"
#include "../ai/group_set.h"
#include "../crt/crt_c.h"
#include "../data/input.h"



// FUNCTION: HGSIM 0x10053620
void *__cdecl Input_BindingByName(const char *name)
{
    uint32_t i;

    for (i = 0; i < INPUT_BINDINGS; i++) {
        if (Str_CompareNoCase(g_inputBindings[i].name, name) == 0)
            return (void *)&g_inputBindings[i];
    }
    return 0;
}
