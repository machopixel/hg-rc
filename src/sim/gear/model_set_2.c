#include "../data/mesh.h"
#include "model_set.h"
#include "../data/modelobject.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/records10.h"

#define U16(p, off) (*(uint16_t *)(BYTES(p) + (off)))

// FUNCTION: HGSIM 0x1000941e
void __cdecl Model_SetKey(MdlPtr obj, int value)
{
    obj->key = (uint16_t)value;
}

// FUNCTION: HGSIM 0x1000971b
void __cdecl Model_SetMaskWord(void *word, uint32_t mask)
{
    U16(word, 0) = (uint16_t)((mask & 0x10F) | (U16(word, 0) & 0xFEF0u) | 0x8000u);
}
