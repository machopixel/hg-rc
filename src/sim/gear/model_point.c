#include "../world/model_point.h"
#include "../data/modelobject.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "../data/mesh.h"
#include "../data/weapons.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "model_point.h"

// FUNCTION: HGSIM 0x100093be
void __cdecl Model_SetLevelWord(uint16_t *p, uint32_t v)
{
    if (p == 0)
        return;
    p[0] = (uint16_t)((v & 0x7ef0) | (p[0] & 0x810f) | 0x8000);
}

