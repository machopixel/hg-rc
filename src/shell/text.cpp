/*
 * The shell's text table (text.h). Ported from 1.2 as it is; the C runtime calls are the same ones.
 */
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "text.h"
#include "texts.h"

#ifdef _WIN32
#define strnicmp _strnicmp
#else
#include <strings.h>
#define strnicmp strncasecmp
#endif

TextTable *g_shellText;
int g_shellLanguage;
int g_shellMbcs;

/* 0x102443e0 / 0x102443f0: the names LANG.INI may change (16 and 12 bytes in 1.2) */
static char g_keyboardDll[16] = "keyboard.dll";
static char g_shellFile[12] = "shell.txt";

/* --- the coded text file (0x1018ae00 .. 0x1018b1c0): a file whose bytes are scrambled by their position --- */

/* 0x1018ae00 .. 0x1018b1c0's handle (12 bytes in 1.2) */
struct CodedFile {
    FILE *file;
    unsigned position;
    int unused;
};

/* 0x1018a890: unscrambles count bytes that start at position in the file */
static void Uncode(unsigned char *data, unsigned count, unsigned position)
{
    unsigned char key = (unsigned char)(position * 0x29);
    unsigned char high = (unsigned char)(position / 0x46 + 0x35);
    unsigned char low = (unsigned char)(position % 0x46);

    while (count-- != 0) {
        *data = (unsigned char)(*data - high);
        *data ^= key;
        if (*data & 1)
            *data = (unsigned char)(*data - 0x6c);
        data++;
        key = (unsigned char)(key + 0x29);
        low++;
        if (low == 0x46) {
            low = 0;
            high++;
        }
    }
}

/* 0x1018ae00 */
static CodedFile *CodedOpen(const char *name)
{
    CodedFile *coded = (CodedFile *)malloc(sizeof(CodedFile));

    if (coded == nullptr)
        return nullptr;
    coded->file = fopen(name, "rb");
    if (coded->file == nullptr) {
        free(coded);
        return nullptr;
    }
    coded->position = 0;
    coded->unused = 0;
    return coded;
}

/* 0x1018af9c */
static size_t CodedRead(CodedFile *coded, void *data, size_t size)
{
    size_t done = fread(data, 1, size, coded->file);

    Uncode((unsigned char *)data, (unsigned)done, coded->position);
    coded->position += (unsigned)done;
    return done;
}

/* 0x1018b1c0 */
static int CodedClose(CodedFile *coded)
{
    int result = fclose(coded->file);

    if (result != 0)
        return result;
    free(coded);
    return 0;
}

/* 0x1018a9f6: writes the plain text of the coded file in to the file out; 0 on success */
static int Uncode(const char *out, const char *in)
{
    CodedFile *coded = CodedOpen(in);
    FILE *file;
    unsigned char byte;

    if (coded == nullptr)
        return 1;
    file = fopen(out, "wb");
    if (file == nullptr)
        return 2;
    while (CodedRead(coded, &byte, 1) == 1) {
        if (fwrite(&byte, 1, 1, file) != 1)
            return 3;
    }
    if (fclose(file) != 0)
        return 4;
    if (CodedClose(coded) != 0)
        return 5;
    return 0;
}

/* --- LANG.INI --- */

/* The text after the '=' of a LANG.INI line, from its first letter (1.2's _isctype(c, 0x103)). */
static char *IniValue(char *line)
{
    char *p = strtok(line, "\t\r\n");

    p = strchr(p, '=');
    while (!isalpha((unsigned char)*p))
        p++;
    return p;
}

/* 0x1018aab0 */
void Text_ReadLangIni(char *dll, char *shellFile)
{
    char line[256];
    FILE *file = fopen("lang.ini", "r");

    if (file == nullptr)
        return;
    memset(line, 0, sizeof(line));
    while (fgets(line, sizeof(line), file) != nullptr) {
        if (strstr(line, "dll =") != nullptr) {
            char *p = IniValue(line);

            /* bug fix: 1.2 strcpy'd into its 16-byte buffer whatever the line held */
            if (p != nullptr)
                snprintf(dll, sizeof(g_keyboardDll), "%s", p);
        } else if (strstr(line, "shell file =") != nullptr) {
            char *p = IniValue(line);

            /* bug fix: 1.2 strcpy'd into its 12-byte buffer */
            if (p != nullptr)
                snprintf(shellFile, sizeof(g_shellFile), "%s", p);
        }
    }
    fclose(file);
}

/* --- shell.txt: blocks ":ENGLISH:", ":TRANSLATED:" and ":OPTIONS:", each ended by an empty line --- */

/* 0x1018b7b9: turns the C escapes of the text (\n, \x41, \101...) into their characters and drops line ends */
static char *Unescape(char *text)
{
    int from = 0;
    int to = 0;
    int count;
    char digits[4];
    int value;

    if (text == nullptr)
        return nullptr;
    while (text[from] != '\0') {
        signed char c = (signed char)text[from];

        if (c >= 0xa && c <= 0xd) {
            from++;
        } else if (c == '\\') {
            from++;
            switch (text[from]) {
            case '\0':
                break;
            case 'a': text[to++] = 7; from++; break;
            case 'b': text[to++] = 8; from++; break;
            case 'f': text[to++] = 0xc; from++; break;
            case 'n': text[to++] = 0xa; from++; break;
            case 'r': text[to++] = 0xd; from++; break;
            case 't': text[to++] = 9; from++; break;
            case 'v': text[to++] = 0xb; from++; break;
            case '\'': text[to++] = '\''; from++; break;
            case '"': text[to++] = '"'; from++; break;
            case '\\': text[to++] = '\\'; from++; break;
            case '?': text[to++] = '?'; from++; break;
            case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7':
                count = 0;
                while (isdigit((unsigned char)text[from]) && text[from] != '8' && text[from] != '9' && count < 3)
                    digits[count++] = text[from++];
                digits[count] = '\0';
                sscanf(digits, "%o", &value);
                text[to++] = (char)value;
                break;
            case 'x':
                count = 0;
                from++;
                while (isxdigit((unsigned char)text[from]) && count < 3)
                    digits[count++] = text[from++];
                digits[count] = '\0';
                if (count != 0) {
                    sscanf(digits, "%x", &value);
                    text[to++] = (char)value;
                } else {
                    text[to++] = '\\';
                    text[to++] = 'x';
                }
                break;
            default:
                text[to++] = '\\';
                text[to++] = text[from++];
                break;
            }
        } else {
            text[to++] = text[from++];
        }
    }
    text[to] = '\0';
    return text;
}

/* 0x1018b6a9: the lines up to the next empty one, joined by spaces and unescaped (malloc'ed) */
static char *ReadBlock(FILE *file, int *lineNumber)
{
    char line[256];
    char *text = nullptr;

    while (fgets(line, sizeof(line), file) != nullptr) {
        size_t length = strlen(line);

        (*lineNumber)++;
        if (strspn(line, " \n\r\t\v\f") == length)
            return Unescape(text);
        if (text != nullptr) {
            text = (char *)realloc(text, strlen(text) + length + 2);
            if (text == nullptr)
                return nullptr;
            strcat(text, " ");
        } else {
            text = (char *)malloc(length + 1);
            if (text == nullptr)
                return nullptr;
            *text = '\0';
        }
        strcat(text, line);
    }
    return text;
}

enum {
    OPTION_ELBONIAN = 1,   /* accented copies of the vowels (test text) */
    OPTION_STARS = 2,      /* every visible character a star, $ at both ends */
    OPTION_LINENUM = 4,    /* the line number in front */
    OPTION_XTDELBON = 8
};

/* 0x1018bc8b: the test transformations ":OPTIONS:" asks for */
static void ApplyOptions(char **english, char **translated, int options, int lineNumber)
{
    (void)english;
    if ((options & OPTION_ELBONIAN) || (options & OPTION_XTDELBON)) {
        int length = (int)strlen(*translated);
        int from = 0;
        int to = 0;
        char *text = (char *)malloc((size_t)length * 2 + 1);

        if (text == nullptr)
            return;
        while ((*translated)[from] != '\0') {
            text[to++] = (*translated)[from];
            switch ((*translated)[from]) {
            case '!': text[to++] = '\xa1'; break;
            case '?': text[to++] = '\xbf'; break;
            case 'A': text[to++] = '\xc4'; break;
            case 'E': text[to++] = '\xcb'; break;
            case 'I': text[to++] = '\xcf'; break;
            case 'O': text[to++] = '\xd6'; break;
            case 'U': text[to++] = '\xdc'; break;
            case 'a': text[to++] = '\xe4'; break;
            case 'e': text[to++] = '\xeb'; break;
            case 'i': text[to++] = '\xef'; break;
            case 'o': text[to++] = '\xf6'; break;
            case 'u': text[to++] = '\xfc'; break;
            case 'y': text[to++] = '\xff'; break;
            }
            from++;
        }
        text[to++] = '&';
        text[to] = '\0';
        free(*translated);
        *translated = text;
    }
    if (options & OPTION_STARS) {
        int length = (int)strlen(*translated);
        int i;

        for (i = 0; i < length; i++) {
            if (strchr(" \n\r\t\v\f", (*translated)[i]) == nullptr)
                (*translated)[i] = '*';
        }
        (*translated)[0] = '$';
        (*translated)[length - 1] = '$';
    }
    if (options & OPTION_LINENUM) {
        char *text = (char *)malloc(strlen(*translated) + 10);

        if (text == nullptr)
            return;
        sprintf(text, "%d: %s", lineNumber, *translated);
        free(*translated);
        *translated = text;
    }
}

/* 0x1018b3d9: the next English words and their translation; 0 at the end of the file */
static int ReadPair(FILE *file, char **english, char **translated, int *options, int *lineNumber)
{
    char line[256];

    while (fgets(line, sizeof(line), file) != nullptr) {
        (*lineNumber)++;
        if (strnicmp(line, ":ENGLISH:", 9) == 0) {
            *english = ReadBlock(file, lineNumber);
        } else if (strnicmp(line, ":TRANSLATED:", 12) == 0) {
            *translated = ReadBlock(file, lineNumber);
            if (*english != nullptr) {
                if (*translated == nullptr) {
                    *translated = (char *)malloc(strlen(*english) + 1);
                    if (*translated == nullptr)
                        return 0;
                    strcpy(*translated, *english);
                }
                if (*options != 0)
                    ApplyOptions(english, translated, *options, *lineNumber);
                return 1;
            }
        } else if (strnicmp(line, ":OPTIONS:", 9) == 0) {
            char *words = ReadBlock(file, lineNumber);
            int i;

            if (words != nullptr) {
                for (i = 0; i < (int)strlen(words); i++) {
                    if (isupper((unsigned char)words[i]))
                        words[i] = (char)(words[i] + 0x20);
                }
                if (strstr(words, "elbonian") != nullptr)
                    *options |= OPTION_ELBONIAN;
                if (strstr(words, "stars") != nullptr)
                    *options |= OPTION_STARS;
                if (strstr(words, "linenum") != nullptr)
                    *options |= OPTION_LINENUM;
                if (strstr(words, "xtdelbon") != nullptr)
                    *options |= OPTION_XTDELBON;
                free(words);
            }
        }
    }
    return 0;
}

/* 0x1018b3c0 */
static int ComparePairs(const void *a, const void *b)
{
    return strcmp(((const TextPair *)a)->english, ((const TextPair *)b)->english);
}

/* 0x1018b200 */
TextTable *Text_Load(const char *name)
{
    int capacity = 0;
    char *english = nullptr;
    char *translated = nullptr;
    int options = 0;
    int lineNumber = 0;
    int uncoded = 0;
    TextTable *table;
    FILE *file;

    if (name == nullptr)
        name = "lang.txt";
    if (strstr(name, ".txt") == nullptr && Uncode("temp.txt", name) == 0) {
        name = "temp.txt";
        uncoded = 1;
    }
    file = fopen(name, "r");
    if (file == nullptr) {
        table = nullptr;
    } else {
        table = (TextTable *)calloc(sizeof(TextTable), 1);
        if (table != nullptr) {
            while (ReadPair(file, &english, &translated, &options, &lineNumber)) {
                if (table->count >= capacity) {
                    TextPair *pairs;

                    capacity = capacity != 0 ? capacity * 2 : 100;
                    pairs = (TextPair *)realloc(table->pairs, (size_t)capacity * sizeof(TextPair));
                    if (pairs == nullptr) {
                        free(english);
                        free(translated);
                        break;
                    }
                    table->pairs = pairs;
                }
                table->pairs[table->count].english = english;
                table->pairs[table->count].translated = translated;
                table->count++;
                translated = nullptr;
                english = nullptr;
            }
            qsort(table->pairs, (size_t)table->count, sizeof(TextPair), ComparePairs);
        }
        fclose(file);
    }
    if (uncoded)
        remove(name);
    return table;
}

/* 0x1018c099 */
const char *Text_Lookup(TextTable *table, const char *english)
{
    if (table != nullptr) {
        TextPair key;
        TextPair *found;

        key.english = (char *)english;
        found = (TextPair *)bsearch(&key, table->pairs, (size_t)table->count, sizeof(TextPair), ComparePairs);
        if (found != nullptr)
            english = found->translated;
    }
    return english;
}

/* 0x1018c014 */
void Text_Free(TextTable *table)
{
    int i;

    if (table != nullptr && table->pairs != nullptr) {
        for (i = 0; i < table->count; i++) {
            free(table->pairs[i].english);
            free(table->pairs[i].translated);
        }
        free(table->pairs);
    }
    if (table != nullptr)
        free(table);
}

/*
 * 0x1018aca7: the language. 1.2 then loaded KEYBOARD.DLL (the name LANG.INI gives) for its language number, its
 * keyboard remap and whether the project file holds double-byte text; it is not loaded (as the sim's
 * KEYBOARD.DLL): the shell takes 1.2's own path for a DLL that does not load (its message went to a debug print that
 * prints nothing), so the language stays 0 and the keys stay plain.
 */
void Shell_StartLanguage()
{
    Text_ReadLangIni(g_keyboardDll, g_shellFile);
    g_shellText = Text_Load(g_shellFile);
    ShellText_InitGearStats();
    ShellText_InitMedals();
    ShellText_InitMessages();
    ShellText_InitSquads();
}
