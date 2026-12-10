/*
 * The shell's text table (HGSHELL 1.2, 0x1018a7e0 .. 0x1018c099): the translations of the English words the menus
 * show, read at start-up from the "shell file" LANG.INI names (shell.txt). The English game ships no shell.txt, so
 * the table stays empty and every lookup gives the English words back, as in 1.2.
 */
#ifndef HG_SHELL_TEXT_H
#define HG_SHELL_TEXT_H

/* One translation (8 bytes in 1.2). */
struct TextPair {
    char *english;
    char *translated;
};

/* calloc'ed by Text_Load (8 bytes in 1.2) */
struct TextTable {
    int count;
    TextPair *pairs;   /* sorted by the English words */
};

extern TextTable *g_shellText;   // 0x1025a004
extern int g_shellLanguage;      // 0x10247438: 0 (single-byte) unless KEYBOARD.DLL sets it; KEYBOARD.DLL is not loaded
extern int g_shellMbcs;          // 0x10259ffc: the project file holds double-byte text (KEYBOARD.DLL's answer)

void Text_ReadLangIni(char *dll, char *shellFile);          // 0x1018aab0
TextTable *Text_Load(const char *name);                     // 0x1018b200
const char *Text_Lookup(TextTable *table, const char *english); // 0x1018c099
void Text_Free(TextTable *table);                           // 0x1018c014
void Shell_StartLanguage();                                 // 0x1018aca7

#endif
