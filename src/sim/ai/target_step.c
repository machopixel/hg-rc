#include "target_step.h"
#include "../util/access.h"
#include "ai_state.h"
#include "hud_draw_2.h"
#include "../data/game9.h"

typedef uint32_t(__cdecl *Fn100c4b67)(void *p);
typedef uint32_t(__cdecl *Fn100c4a1f)(void *p);
typedef uint32_t(__cdecl *Fn100ca670)(uint32_t a, uint32_t b, uint32_t flags);

// FUNCTION: HGSIM 0x100c4d63
uint32_t __cdecl Ai_TargetInRange(UnitPtr p)
{
    uint32_t result;

    if (p == 0)
        return 0;
    result = Ai_TargetInRangeOther(p);
    if (result == 0)
        result = Ai_TargetInRangeOwn(p);
    return result;
}

// FUNCTION: HGSIM 0x100cbdb8
uint32_t __cdecl Target_Step(UnitPtr a, uint32_t b, int c)
{
    uint32_t flags = 1;

    if (c != 0)
        flags |= 0x100;
    Target_StepSelection((void *)(uintptr_t)a, (int32_t)b, flags);
    return 0;   /* the callee is void; the original gave back its leftover eax, which nothing reads */
}

// FUNCTION: HGSIM 0x100cbdea
uint32_t __cdecl Target_StepCurrentNav(uint32_t a)
{
    Target_StepSelection((void *)(uintptr_t)PTRTAB(g_playerSelf), (int32_t)a, 4);
    return 0;   /* the callee is void; the original gave back its leftover eax, which nothing reads */
}
