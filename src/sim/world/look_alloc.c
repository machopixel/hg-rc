#include "look_alloc.h"
#include "../data/looknode.h"
#include "../util/access.h"
#include "../gear/heap_alloc.h"
#include "str_compare.h"
#include "../menu/str_c.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "../crt/heap_alloc_3.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
static const char g_strDEFAULTTLUT[16] = "DEFAULT TLUT";  /* DEFAULT TLUT (was 0x10152488) */
static const char g_strDEFAULTMLUT[16] = "DEFAULT MLUT";  /* DEFAULT MLUT (was 0x10152498) */


// FUNCTION: HGSIM 0x100da45c
void __cdecl Look_AllocLists(void)
{
    g_listBlockA = (MltRecord *)Heap_AllocRaw(sizeof(MltRecord));
    g_listBlockB = (TltRecord *)Heap_AllocRaw(sizeof(TltRecord));
    Mem_Fill(g_listBlockA, 0, sizeof(MltRecord));
    Mem_Fill(g_listBlockB, 0, sizeof(TltRecord));
    g_listBlockB->mlt = g_listBlockA;
    g_listBlockA->kind.u32 = 0;
    Str_Cat(g_listBlockB->name, (const char *)((uint8_t *)g_strDEFAULTTLUT));
    Str_Cat(g_listBlockA->name, (const char *)((uint8_t *)g_strDEFAULTMLUT));
}
