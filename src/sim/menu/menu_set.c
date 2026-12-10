#include "menu_set.h"
#include "../data/scene.h"
#include "../data/texts.h"
#include "../data/menus9.h"
#include "../data/state9.h"

// FUNCTION: HGSIM 0x100b3547
void __cdecl Menu_SetAudioTexts(void)
{
    g_menuAudio.title = g_text.audioVolume;
    g_menuAudio.items[0].text = g_text.music;
    g_menuAudio.items[1].text = g_text.soundEffects;
    g_menuAudio.items[2].text = g_text.voice;
    g_menuAudio.items[3].text = g_text.text3dsound;
    g_menuAudio.items[4].text = g_text.accept;
}
