/* The key names and the language record. The original's language record inside
   g_langCharMaps held three pointers at 2-byte-aligned places: the key names,
   the key-name list (125 pointers to the texts of g_keyNameTexts) and a 0x200-byte table nothing reads. Here: named
   objects (starting values from the original's data) and a packed struct (g_langCharMaps, LangCharMaps). */
#ifndef HG_SIM_DATA_KEYNAMES_H
#define HG_SIM_DATA_KEYNAMES_H


#include <stdint.h>

extern char g_keyNameTexts[0x680];  /* the key names' texts (was 0x101428e8) */
extern const char * g_keyNameList[125];  /* per key: its name (Input_SetKeyNames's second table) (was 0x10142f68) */
extern char g_keyNameNone[4];  /* an empty name (was 0x10166860) */
extern uint8_t g_langRecordTable3[0x200];  /* the language record's third table; nothing reads it (was 0x10165ce0) */

typedef struct LangCharMaps {
    uint8_t at_14[2];
    void *p_16;
    void *p_1a;
    void *p_1e;
    uint8_t at_22[34];
} LangCharMaps;

extern LangCharMaps g_langCharMaps;  /* the character map (+0x0) and the language record (+0x14) (was 0x101441dc) */

#endif
