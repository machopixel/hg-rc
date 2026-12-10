/*
 * The settings read from hgrc.cfg / hgrc_extra.cfg (Hooks_ConfigWord, Hooks_ConfigBool, Hooks_ConfigString,
 * Hooks_SdlPlatform) and the sound's end after a mission.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <windows.h>

#include "../launcher/debug.h"
#include "../platform/audio.h"
#include "hook.h"

/* whether a word is in hgrc.cfg or hgrc_extra.cfg */
static int ConfigHasWord(const char *wanted)
{
    static const char *const kFiles[] = {"hgrc.cfg", "hgrc_extra.cfg"};
    char word[32];
    int found = 0;
    size_t f;

    for (f = 0; f < sizeof(kFiles) / sizeof(kFiles[0]) && !found; f++) {
        FILE *fp = fopen(kFiles[f], "r");

        while (fp != NULL && !found && fscanf(fp, "%31s", word) == 1)
            found = _stricmp(word, wanted) == 0;
        if (fp != NULL)
            fclose(fp);
    }
    return found;
}

int Hooks_ConfigWord(const char *word)
{
    return ConfigHasWord(word);
}

/* A text setting "key=value" (no spaces) in hgrc.cfg or hgrc_extra.cfg; the last one found wins. Returns NULL when the
   key is missing. The text stays valid until the next call for the same key or another key. */
const char *Hooks_ConfigString(const char *key)
{
    static const char *const kFiles[] = {"hgrc.cfg", "hgrc_extra.cfg"};
    static char value[260];
    char word[300];
    size_t f, n = strlen(key);
    int found = 0;

    for (f = 0; f < sizeof(kFiles) / sizeof(kFiles[0]); f++) {
        FILE *fp = fopen(kFiles[f], "r");

        while (fp != NULL && fscanf(fp, "%299s", word) == 1) {
            if (_strnicmp(word, key, n) != 0 || word[n] != '=' || word[n + 1] == 0)
                continue;
            snprintf(value, sizeof(value), "%s", word + n + 1);
            found = 1;
        }
        if (fp != NULL)
            fclose(fp);
    }
    return found ? value : NULL;
}

/* A true / false setting "key=value" (true, false, 1, 0, yes, no, on, off) in hgrc.cfg or hgrc_extra.cfg; the last one
   found wins (hgrc_extra.cfg is read after hgrc.cfg). Returns def when the key is missing or its value is not one of
   those. */
int Hooks_ConfigBool(const char *key, int def)
{
    static const char *const kFiles[] = {"hgrc.cfg", "hgrc_extra.cfg"};
    char word[64];
    size_t f, n = strlen(key);
    int value = def;

    for (f = 0; f < sizeof(kFiles) / sizeof(kFiles[0]); f++) {
        FILE *fp = fopen(kFiles[f], "r");

        while (fp != NULL && fscanf(fp, "%63s", word) == 1) {
            const char *v = word + n + 1;

            if (_strnicmp(word, key, n) != 0 || word[n] != '=')
                continue;
            if (_stricmp(v, "true") == 0 || _stricmp(v, "1") == 0 || _stricmp(v, "yes") == 0 || _stricmp(v, "on") == 0)
                value = 1;
            else if (_stricmp(v, "false") == 0 || _stricmp(v, "0") == 0 || _stricmp(v, "no") == 0 ||
                     _stricmp(v, "off") == 0)
                value = 0;
            else
                DebugPrintf("hgrc: %s: unknown value \"%s\" (true or false)\n", key, v);
        }
        if (fp != NULL)
            fclose(fp);
    }
    return value;
}

int Hooks_SdlPlatform(void)
{
    if (ConfigHasWord("sdlinput"))
        return 1;
    return !ConfigHasWord("winplat");
}

/* Called when the sim has returned. */
void HooksAudio_OnSimExit(void)
{
    Audio_Close(); /* does nothing when it is already closed */
}
