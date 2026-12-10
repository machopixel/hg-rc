/* src/platform/sim_platform.h: the game's heaps, our own (src/sim/crt/hg_winheap.c). */
#include "../../platform/sim_platform.h"
#include "../crt/hg_winheap.h"

#ifndef _WIN32
#define __stdcall
#endif

struct HgWinHeap *__cdecl SimPlat_HeapCreate(uint32_t options, uint32_t initial, uint32_t maximum)
{
    return Hg_HeapCreate(options, initial, maximum);
}

void *__cdecl SimPlat_HeapAlloc(struct HgWinHeap *heap, uint32_t flags, uint32_t bytes)
{
    return Hg_HeapAlloc(heap, flags, bytes);
}

int32_t __cdecl SimPlat_HeapDestroy(struct HgWinHeap *heap)
{
    return Hg_HeapDestroy(heap);
}

/* GetSystemMetrics, SendMessageA, ShowCursor, GetDC, ReleaseDC, GetDeviceCaps, PeekMessageA and MessageBoxA are the
   platform layer's now (platform/plat.h), and so are GlobalAlloc,
   GlobalSize, GlobalFree, GetSystemTime and GlobalMemoryStatus ("The last original code", step 2);
   SetEnvironmentVariableA is gone. */
