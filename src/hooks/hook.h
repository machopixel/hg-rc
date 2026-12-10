/*
 * The set-up the launcher does around a run of the sim, and the settings reader (hgrc.cfg, hgrc_extra.cfg).
 */
#ifndef HG_HOOK_H
#define HG_HOOK_H

#include <windows.h>

/* The sim's set-up around SimMain (launcher/simrun.c calls these). */
/* The HUD at the window's resolution (hooks_hud.c), with the Vulkan renderer. */
void HooksHud_OnSimLoaded(void);
/* SDL3 input (hooks_input.c): the sim's platform. */
void HooksInput_OnSimLoaded(void);
void HooksInput_OnSimExit(void);
/* Damage log (hooks_damagelog.c): the game's own per-hit message to debug.log. */
void HooksDamageLog_OnSimLoaded(void);
void HooksDamageLog_OnSimExit(void);
/* The sound's end after a mission (hooks_audio.c). */
void HooksAudio_OnSimExit(void);

/* The settings (hooks_audio.c), from hgrc.cfg and hgrc_extra.cfg. */
/* The SDL3 platform for the menus' screen: on unless "winplat"; "sdlinput" forces it on. */
int Hooks_SdlPlatform(void);
/* Whether a word is in hgrc.cfg or hgrc_extra.cfg. */
int Hooks_ConfigWord(const char *word);
/* A true / false setting "key=value" (true / false, 1 / 0, yes / no, on / off) in hgrc.cfg or hgrc_extra.cfg; def when missing. */
int Hooks_ConfigBool(const char *key, int def);
/* A text setting "key=value" (no spaces) in hgrc.cfg or hgrc_extra.cfg, the last one found; NULL when missing. */
const char *Hooks_ConfigString(const char *key);


#endif
