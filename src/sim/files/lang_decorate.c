#include "lang_decorate.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "../crt/crt_str.h"
#include "crt_str.h"
#include "../crt/crt_c.h"
#include "crt_f.h"
#include "../data/lang.h"
#include "../data/crt9.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_compare.h"
static const char g_textBlanksB[8] = " \n\015\011\013\014";  /* " \n\015\011\013\014" (was 0x10150978) */
static const char g_formatNumbered[8] = "%d: %s";  /* "%d: %s" (was 0x10150980) */

// FUNCTION: HGSIM 0x100b7430
void __cdecl Lang_Decorate(const void *unused, char **text, uint32_t flags, uint32_t number)
{
    char *out;
    uint32_t len, i, j;
    int32_t k;

    (void)unused;
    if ((flags & 1) != 0 || (flags & 8) != 0) {
        len = Str_Length(*text);
        i = 0;
        j = 0;
        out = (char *)Heap_Malloc(len * 2 + 1);
        if (out == 0)
            return;
        while ((*text)[i] != 0) {
            out[j++] = (*text)[i];
            switch ((*text)[i]) {
            case '!':
                out[j++] = (char)0xa1;
                break;
            case '?':
                out[j++] = (char)0xbf;
                break;
            case 'A':
                out[j++] = (char)0xc4;
                break;
            case 'E':
                out[j++] = (char)0xcb;
                break;
            case 'I':
                out[j++] = (char)0xcf;
                break;
            case 'O':
                out[j++] = (char)0xd6;
                break;
            case 'U':
                out[j++] = (char)0xdc;
                break;
            case 'a':
                out[j++] = (char)0xe4;
                break;
            case 'e':
                out[j++] = (char)0xeb;
                break;
            case 'i':
                out[j++] = (char)0xef;
                break;
            case 'o':
                out[j++] = (char)0xf6;
                break;
            case 'u':
                out[j++] = (char)0xfc;
                break;
            case 'y':
                out[j++] = (char)0xff;
                break;
            default:
                break;
            }
            i++;
        }
        out[j++] = '&';
        out[j] = 0;
        Heap_FreeBlock((void *)*text);
        *text = out;
    }
    if ((flags & 2) != 0) {
        len = Str_Length(*text);
        for (k = 0; k < (int32_t)len; k++) {
            if (Crt_StrChr(g_textBlanksB, (int)(int8_t)(*text)[k]) == 0)
                (*text)[k] = '*';
        }
        (*text)[0] = '$';
        (*text)[(int32_t)len - 1] = '$';
    }
    if ((flags & 4) != 0) {
        len = Str_Length(*text);
        out = (char *)Heap_Malloc(len + 10);
        if (out == 0)
            return;
        Crt_SPrintf(out, g_formatNumbered, number, *text);
        Heap_FreeBlock((void *)*text);
        *text = out;
    }
}
