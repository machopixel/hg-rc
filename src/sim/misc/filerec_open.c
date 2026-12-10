#include "filerec_open.h"
#include "../data/filerec.h"
#include "../world/node_world.h"
#include "../util/access.h"
#include "fns.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../files/crt_f.h"
#include "../crt/crt_f_2.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "../files/pack_open.h"

// FUNCTION: HGSIM 0x100ae68f
int __cdecl FileRec_Close(FileRec *rec)
{
    int result = Crt_FClose(rec->stream);

    if (result != 0)
        return result;
    Heap_FreeBlock(rec);
    return 0;
}
