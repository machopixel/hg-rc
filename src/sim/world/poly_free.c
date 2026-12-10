#include "../core/poly_free.h"
#include "box_new.h"
#include "../util/access.h"
#include "../data/scene.h"
#include "../crt/box_new.h"
#include "poly_free.h"

// FUNCTION: HGSIM 0x100a87f0
void __cdecl Poly_FreeBuffers(void)
{
    if (g_polySort.buffer != 0) {
        Heap_Free_100285a3(BYTES(g_polySort.buffer));
        g_polySort.buffer = 0;
    }
}
