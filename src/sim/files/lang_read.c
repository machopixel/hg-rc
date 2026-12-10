#include "../hud/cache_load.h"
#include "../data/langtable.h"
#include "../data/crtstream.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "../menu/str_c.h"
#include "../crt/crt_str.h"
#include "crt_str.h"
#include "../crt/crt_c.h"
#include "../crt/crt_f.h"
#include "../crt/crt_str_2.h"
#include "../crt/fmt_double.h"
#include "crt_f.h"
#include "../crt/crt_f_2.h"
#include "../misc/filerec_copy.h"
#include "lang_decorate.h"
#include "cache_compare.h"
#include "../data/lang.h"
#include "../data/crt9.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_c.h"
#include "../crt/str_compare.h"
#include "lang_read.h"
#include "../menu/text_unescape.h"
#include "../util/str_compare.h"
static const char g_textSpace[4] = " ";  /* " " (was 0x1015096c) */
static const char g_textBlanks[8] = " \n\015\011\013\014";  /* " \n\015\011\013\014" (was 0x10150964) */
static const char g_tagTranslated[16] = ":TRANSLATED:";  /* ":TRANSLATED:" (was 0x10150920) */
static const char g_tagOptions[12] = ":OPTIONS:";  /* ":OPTIONS:" (was 0x10150930) */
static const char g_tagEnglish[12] = ":ENGLISH:";  /* ":ENGLISH:" (was 0x10150914) */
static const char g_optXtdElbon[12] = "xtdelbon";  /* "xtdelbon" (was 0x10150958) */
static const char g_optStars[8] = "stars";  /* "stars" (was 0x10150948) */
static const char g_optLineNum[8] = "linenum";  /* "linenum" (was 0x10150950) */
static const char g_optElbonian[12] = "elbonian";  /* "elbonian" (was 0x1015093c) */
static const char g_nameTempTextB[12] = "temp.txt";  /* "temp.txt" (was 0x10150904) */
static const char g_nameTempText[12] = "temp.txt";  /* "temp.txt" (was 0x101508f8) */
static const char g_nameLangText[12] = "lang.txt";  /* "lang.txt" (was 0x101508e4) */
static const char g_modeReadLang[4] = "r";  /* "r" (was 0x10150910) */
static const char g_extTxt[8] = ".txt";  /* ".txt" (was 0x101508f0) */

// FUNCTION: HGSIM 0x100b69d0
void *__cdecl Lang_ReadFile(const char *name)
{
    int32_t room = 0;
    char *eng = 0;
    char *tr = 0;
    uint32_t opt = 0;
    int lines = 0;
    int temp = 0;
    CrtStream *stream;
    LangTable *table;
    LangPair *items;

    if (name == 0)
        name = g_nameLangText;
    if (Crt_StrStr(name, g_extTxt) == 0
        && FileRec_CopyToFile(g_nameTempText, name) == 0) {
        name = g_nameTempTextB;
        temp = 1;
    }
    stream = Crt_FOpen(name, g_modeReadLang);
    if (stream == 0) {
        table = 0;
    } else {
        table = (LangTable *)Heap_Calloc(sizeof(LangTable), 1);
        if (table != 0) {
            while (Lang_ReadBlock(stream, &eng, &tr, &opt, &lines) != 0) {
                if (!(room > (int32_t)table->count)) {
                    room = room != 0 ? (int32_t)((uint32_t)room << 1) : 100;
                    items = (LangPair *)Heap_Realloc(table->pairs, (uint32_t)room * (uint32_t)sizeof(LangPair));
                    if (items == 0) {
                        Heap_FreeBlock((void *)eng);
                        Heap_FreeBlock((void *)tr);
                        break;
                    }
                    table->pairs = items;
                }
                LANG_PAIR(table, table->count)->english = eng;
                LANG_PAIR(table, table->count)->translated = tr;
                table->count = table->count + 1;
                tr = 0;
                eng = 0;
            }
            Crt_QSort((uint8_t *)table->pairs, table->count, (uint32_t)sizeof(LangPair), ((W7qCompareFn)Str_CompareIndirect));
        }
        Crt_FClose(stream);
    }
    if (temp != 0)
        Crt_Remove(name);
    return table;
}

// FUNCTION: HGSIM 0x100b6ba0
int __cdecl Lang_ReadBlock(void *stream, char **eng, char **tr, uint32_t *opt, int *lines)
{
    char line[0x100];
    char *o;
    int32_t i;
    int upper;

    for (;;) {
        if (Stream_ReadLine(line, 0x100, stream) == 0)
            return 0;
        *lines = *lines + 1;
        if (Crt_StrNICmp((const uint8_t *)line, (const uint8_t *)g_tagEnglish, 9) == 0) {
            *eng = Lang_ReadJoined(stream, lines);
            continue;
        }
        if (Crt_StrNICmp((const uint8_t *)line, (const uint8_t *)g_tagTranslated, 0xc) == 0) {
            *tr = Lang_ReadJoined(stream, lines);
            if (*eng == 0)
                continue;
            if (*tr == 0) {
                *tr = (char *)Heap_Malloc(Str_Length(*eng) + 1);
                if (*tr == 0)
                    return 0;
                Str_Copy(*tr, *eng);
            }
            if (*opt != 0)
                Lang_Decorate(eng, tr, *opt, *lines);
            return 1;
        }
        if (Crt_StrNICmp((const uint8_t *)line, (const uint8_t *)g_tagOptions, 9) != 0)
            continue;
        o = Lang_ReadJoined(stream, lines);
        if (o == 0)
            continue;
        for (i = 0; i < (int32_t)Str_Length(o); i++) {
            if (g_crtMbCurMax > 1)
                upper = Crt_IsCType((int8_t)o[i], 1);
            else
                upper = U16(((const uint8_t *)g_crtCtypeAt[0]), (int32_t)(uint8_t)o[i] * 2) & 1; /* unsigned index: 1.2 used the signed character */
            if (upper != 0)
                o[i] = (char)((int8_t)o[i] + 0x20);
        }
        if (Crt_StrStr(o, g_optElbonian) != 0)
            *opt |= 1;
        if (Crt_StrStr(o, g_optStars) != 0)
            *opt |= 2;
        if (Crt_StrStr(o, g_optLineNum) != 0)
            *opt |= 4;
        if (Crt_StrStr(o, g_optXtdElbon) != 0)
            *opt |= 8;
        Heap_FreeBlock((void *)o);
    }
}

// FUNCTION: HGSIM 0x100b6e5e
char *__cdecl Lang_ReadJoined(void *stream, int *lines)
{
    char line[0x100];
    char *text = 0;
    uint32_t len;

    while (Stream_ReadLine(line, 0x100, stream) != 0) {
        len = Str_Length(line);
        *lines = *lines + 1;
        if (Crt_StrSpn(line, g_textBlanks) == len)
            return Text_Unescape(text);
        if (text != 0) {
            text = (char *)Heap_Realloc(text, Str_Length(text) + len + 2);
            if (text == 0)
                return 0;
            Str_Cat(text, g_textSpace);
        } else {
            text = (char *)Heap_Malloc(len + 1);
            if (text == 0)
                return 0;
            *text = 0;
        }
        Str_Cat(text, line);
    }
    return text;
}
