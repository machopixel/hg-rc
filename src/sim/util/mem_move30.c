#include "../files/mem_move30.h"
#include "hudobj_init.h"
#include "mem_move30.h"

// FUNCTION: HGSIM 0x10060209
void *__cdecl Mem_Move30(const void *src, void *dst)
{
    return Mem_MoveRet(dst, src, 0x30);
}
