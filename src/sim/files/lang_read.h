/*
 * The function of HGSIM.DLL at 0x1005f4e0 (reads lang.ini).
 */
#ifndef HG_SIM_UNSORTED_1005_W9G_H
#define HG_SIM_UNSORTED_1005_W9G_H
#include "../crt/crt_c.h"
#include "../crt/crt_f.h"
#include "../hud/cache_load.h"

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Reads "lang.ini" (0x10144238, mode "r") line by line (0x100 bytes, cleared once before the loop): a line
 * containing "dll =" (0x10144244) or "sim file =" (0x10144250) is cut at "\t\r\n" (Str_NextToken), the text
 * after its '=' is skipped up to the first letter (class 0x103, the CRT's alpha class: Crt_IsCType when
 * [0x1015965c] > 1, else the table [0x10159450]) and copied to `dll` or `simFile`. Nothing without the file.
 * The original keeps skipping past the end of the line (into the stack) when no letter follows the '='.
 */
void __cdecl Lang_ReadIni(char *dll, char *simFile);

/*
 * Reads the language file: name (default "lang.txt"); a name without ".txt" is first made into "temp.txt"
 * (0x10048613, removed again at the end when it was made). The blocks of the file (Lang_ReadBlock) go into a new
 * table { int count; pairs *items } (Heap_Calloc(8, 1); items of 8 bytes: english, translated text; the room
 * grows from 100 by doubling, Heap_Realloc; when that fails both texts are freed and reading stops); the pairs are
 * sorted (Crt_QSort with the compare function 0x100b6b87) and the file is closed. Returns the table, 0 when the
 * file does not open or the table cannot be allocated.
 * The original leaves the two text pointers unset before the first block; they are only read when a
 * :TRANSLATED: line comes before any :ENGLISH: line. Here they start as 0.
 */
void *__cdecl Lang_ReadFile(const char *name);

/*
 * Reads lines (Stream_ReadLine, 0x100 bytes; each counts in *lines) up to a complete block: ":ENGLISH:" (9 bytes,
 * Crt_StrNICmp) reads the english text into *eng (Lang_ReadJoined); ":TRANSLATED:" (12) the translated one into *tr,
 * and when *eng is set: a missing translation becomes a copy of the english text (0 when that allocation fails),
 * 0x100b7430(eng, tr, *opt, *lines) when *opt is set, and 1 is returned; ":OPTIONS:" (9) reads a text, lowers its
 * capitals (Crt_IsCType(c, 1) when [0x1015965c] > 1, else the ctype table 0x10159450) and sets bits 1, 2, 4, 8 of
 * *opt for "elbonian", "stars", "linenum", "xtdelbon", then frees it. Returns 0 at the end of the file.
 */
int __cdecl Lang_ReadBlock(void *stream, char **eng, char **tr, uint32_t *opt, int *lines);

/*
 * Reads lines (0x100 bytes; each counts in *lines) and joins them with " " into a new text (Heap_Malloc, then
 * Heap_Realloc for each further line; 0 when an allocation fails) up to a line of only " \n\r\t\v\f" characters,
 * where 0x100b6f6a(text) is returned; at the end of the file the text is returned.
 */
char *__cdecl Lang_ReadJoined(void *stream, int *lines);

#endif
