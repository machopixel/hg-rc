#include "model_point.h"
#include "../data/modelobject.h"
#include "../util/access.h"
#include "../data/mesh.h"

// FUNCTION: HGSIM 0x1000942e
void __cdecl Model_SetLevel(MdlPtr obj, int16_t value)
{
    obj->level = (uint16_t)value;
}

