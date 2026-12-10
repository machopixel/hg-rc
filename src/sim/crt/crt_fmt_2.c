#include "crt_ch.h"
#include "fmt_double.h"
#include "crt_ld12.h"
#include "crt_f_2.h"
#include "crt_to.h"
#include "../files/crt_str.h"
#include "../util/access.h"
#include "hg_format.h"
#include "../data/crt9.h"
#include "../data/records10.h"
#include "crt_str_2.h"


// FUNCTION: HGSIM 0x101006c0
int32_t __cdecl Crt_VSPrintf(char *buf, const char *fmt, void *args)
{
    /* C runtime replacement, formatting: SDL3's formatter (crt/hg_format.h), unbounded as the original */
    return hg_vformat(buf, 0x7fffffff, fmt, (va_list)args);
}
