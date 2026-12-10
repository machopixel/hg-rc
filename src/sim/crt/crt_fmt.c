#include "crt_fmt.h"
#include "../util/access.h"
#include "crt_c.h"
#include "crt_f_2.h"
#include "crt_ch.h"
#include "fmt_double.h"
#include "crt_str_2.h"
#include <string.h>
#include "../data/crt.h"
#include "../data/records10.h"


// FUNCTION: HGSIM 0x10100620
void *__cdecl Search_Binary(const void *key, uint8_t *base, uint32_t num, uint32_t width,
                            int(__cdecl *compare)(const void *, const void *))
{
    uint8_t *lo = base;
    uint8_t *hi = lo + (num - 1) * width;   /* num 0: below lo on 32-bit (the dword wraps), past it on 64-bit; the loop returns 0 either way */
    uint32_t n = num;

    while (lo <= hi) {
        uint32_t half = n >> 1;
        uint32_t odd;
        uint8_t *mid;
        int r;

        if (half == 0) {
            if (n == 0)
                return 0;
            return compare(key, lo) == 0 ? lo : 0;
        }
        odd = n & 1;
        mid = lo + width * (odd != 0 ? half : half - 1);
        r = compare(key, mid);
        if (r == 0)
            return mid;
        if (r < 0) {
            hi = mid - width;
            n = odd != 0 ? half : half - 1;
        } else {
            lo = mid + width;
            n = half;
        }
    }
    return 0;
}

// FUNCTION: HGSIM 0x10100730
int32_t __cdecl File_GetLength(uint32_t fd)
{
    if (fd < g_crtHandleCount) {
        uint8_t *table = g_crtHandleBlocks[(int32_t)fd >> 5];

        if ((U8(table, (fd & 0x1f) * 8 + 4) & 1) != 0) {
            int32_t here = Crt_LSeek(fd, 0, 1);
            int32_t end;

            if (here == -1)
                return -1;
            end = Crt_LSeek(fd, 0, 2);
            if (here != end)
                Crt_LSeek(fd, here, 0);
            return end;
        }
    }
    g_crtErrno = 9;
    g_crtDosErrno = 0;
    return -1;
}
