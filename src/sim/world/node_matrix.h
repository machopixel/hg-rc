#ifndef HG_SIM_WORLD_NODE_MATRIX_H
#define HG_SIM_WORLD_NODE_MATRIX_H
#include "../util/access.h"
#include <stdint.h>
#include "../render/light_set_2.h"

/* p + 0xc. */
uint8_t *__cdecl Node_Matrix(NodePtr p);

#endif
