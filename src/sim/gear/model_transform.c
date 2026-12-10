#include "../view/mat3x4_invert.h"
#include "../view/view.h"
#include "../render/render_defs_3.h"
#include "../util/hudobj_init.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "model_transform.h"

// FUNCTION: HGSIM 0x100b403d
void __cdecl Model_TransformPoint(float *p)
{
    int32_t index = g_nodeNext;

    if (index != -1)
        Mat3x4_TransformPoint(g_nodeRecords[index].matrix, p, p + 1, p + 2);
}
