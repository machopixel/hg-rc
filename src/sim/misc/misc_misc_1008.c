#include "misc_defs_4.h"

// FUNCTION: HGSIM 0x1008d405
void __cdecl Pane_TouchRect(const void *obj)
{
    const volatile int32_t *p = (const volatile int32_t *)obj;

    /* Only the reads are kept, so that a bad pointer faults as before. */
    (void)p[1];
    (void)p[2];
    (void)p[3];
    (void)p[4];
}
