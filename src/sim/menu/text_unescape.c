#include "../files/lang_decorate.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "../crt/crt_str.h"
#include "../files/crt_str.h"
#include "../crt/crt_c.h"
#include "../files/crt_f.h"
#include "../data/lang.h"
#include "../data/crt9.h"
#include "../crt/crt_str_2.h"
#include "text_unescape.h"
static const char g_formatOctal[4] = "%o";  /* "%o" (was 0x10150970) */
static const char g_formatHex[4] = "%x";  /* "%x" (was 0x10150974) */

/* Character class of c (a signed char, like the original indexes the table) under `mask`. */
static int W9h_Class(char c, int mask)
{
    if (g_crtMbCurMax > 1)
        return Crt_IsCType((int)(int8_t)c, mask);
    return U16(((const uint8_t *)g_crtCtypeAt[0]), (int32_t)(uint8_t)c * 2) & mask; /* unsigned index: 1.2 used the signed character */
}

// FUNCTION: HGSIM 0x100b6f6a
char *__cdecl Text_Unescape(char *text)
{
    char digits[4];
    int32_t value = 0;
    uint32_t i = 0, j = 0;
    int32_t k;
    char c;

    if (text == 0)
        return 0;
    while (text[i] != 0) {
        c = text[i];
        if (c >= 10 && c <= 13) {
            i++;
            continue;
        }
        if (c != '\\' || c < 10) {
            text[j++] = text[i++];
            continue;
        }
        i++;
        switch (text[i]) {
        case 0:
            break;
        case 'a':
            text[j++] = 7;
            i++;
            break;
        case 'b':
            text[j++] = 8;
            i++;
            break;
        case 'f':
            text[j++] = 0xc;
            i++;
            break;
        case 'n':
            text[j++] = 0xa;
            i++;
            break;
        case 'r':
            text[j++] = 0xd;
            i++;
            break;
        case 't':
            text[j++] = 9;
            i++;
            break;
        case 'v':
            text[j++] = 0xb;
            i++;
            break;
        case '\'':
            text[j++] = '\'';
            i++;
            break;
        case '"':
            text[j++] = '"';
            i++;
            break;
        case '\\':
            text[j++] = '\\';
            i++;
            break;
        case '?':
            text[j++] = '?';
            i++;
            break;
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
            k = 0;
            while (W9h_Class(text[i], 4) != 0 && text[i] != '8' && text[i] != '9' && k < 3) {
                digits[k++] = text[i];
                i++;
            }
            digits[k] = 0;
            Crt_SScanF(digits, g_formatOctal, &value);
            text[j++] = (char)value;
            break;
        case 'x':
            k = 0;
            i++;
            while (W9h_Class(text[i], 0x80) != 0 && k < 3) {
                digits[k++] = text[i];
                i++;
            }
            digits[k] = 0;
            if (k == 0) {
                text[j++] = '\\';
                text[j++] = 'x';
            } else {
                Crt_SScanF(digits, g_formatHex, &value);
                text[j++] = (char)value;
            }
            break;
        default:
            text[j++] = '\\';
            text[j++] = text[i];
            i++;
            break;
        }
    }
    text[j] = 0;
    return text;
}
