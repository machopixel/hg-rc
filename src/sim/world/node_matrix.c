#include "../render/light_set_2.h"
#include "../data/scenenode.h"
#include "../misc/math_abs.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/records9.h"
#include "node_matrix.h"

// FUNCTION: HGSIM 0x100aa807
uint8_t *__cdecl Node_Matrix(NodePtr p)
{
    return NADDR(p, local);
}
