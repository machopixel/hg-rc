#include "../net/net_send.h"
#include "hudobj_init.h"
#include "../world/str_compare.h"
#include "access.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../crt/str_compare.h"

// FUNCTION: HGSIM 0x10028571
void *__cdecl Mem_MoveRet(void *dst, const void *src, uint32_t n)
{
    return Mem_Move(dst, src, n);
}

// FUNCTION: HGSIM 0x1002858a
void *__cdecl Mem_FillRet(void *dst, int c, uint32_t n)
{
    return Mem_Fill(dst, c, n);
}
