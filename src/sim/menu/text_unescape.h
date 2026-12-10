#ifndef HG_SIM_MENU_TEXT_UNESCAPE_H
#define HG_SIM_MENU_TEXT_UNESCAPE_H
#include <stdint.h>
#include "../files/lang_decorate.h"

/* ---- menu/text_unescape.c ---- */
/*
 * Resolves the C escape sequences of `text` in place and returns it (NULL stays NULL): \a \b \f \n \r \t \v \' \" \\ \?
 * give their character, \0..\7 take up to three octal digits (read with "%o"), \x up to three hex digits ("%x"; a bare
 * \x stays), any other \c stays as the two characters; the characters 10..13 are dropped; a backslash at the end
 * ends the text. Digit classes come from the C runtime's table [0x10159450], or Crt_IsCType when [0x1015965c] > 1.
 */
char *__cdecl Text_Unescape(char *text);

#endif
