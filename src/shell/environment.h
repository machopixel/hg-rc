/*
 * The combat variables screen (0x40, B64, HGSHELL 1.2) and the credits screen (0x43, B67): their actions and the
 * credits' text. The screens themselves are built in screens_environment.cpp; their items (the spinners, the
 * switch, the scrolling text) are in lists.h.
 *
 * The screen's eleven spinners, by their resource names (B64..SPN) and what they hold:
 *   0 DY  the graphics type: one entry per renderer plugin (none in this port); hgsnd.cfg +0x48 / +0x58
 *   1 DI  Low 0 / Normal 1 / High 2: hgdif.cfg byte 5
 *   2 IN  Off 3 / On 4: hgdif.cfg byte 1
 *   3 UA  Off 5 / On 6: hgdif.cfg byte 0
 *   4 PA  Off 7 / On 8: hgsnd.cfg +0x28          5 SH  Off 9 / On 10: hgsnd.cfg +0x30
 *   6 ML  Off 11 / On 12: hgsnd.cfg +0x2c        7 OT  Off 13 / On 14: hgsnd.cfg +0x14, +0x18 and +0x34
 *   8 ST  Off 19 / On 20: hgsnd.cfg +0x38        9 TF  Off 21 / On 22: hgsnd.cfg +0x3c
 *   10 DS the speakers, 23 .. 28 (Off, Headphones, Mono, Quad, Stereo, Surround): hgsnd.cfg +0x40 = 0 .. 5
 * Spinners 4 .. 10 are the detail settings the Default button (B64DFLT) sets by the processor's speed and the
 * switch (B64OVER) lets the player change.
 */
#ifndef HG_SHELL_ENVIRONMENT_H
#define HG_SHELL_ENVIRONMENT_H

#include "framework.h"
#include "lists.h"

class HGApp;

/* 0x101c7b60: the credits, one line per 0x78 bytes, ended by a line starting "|" (credits_text.cpp) */
extern const char g_shellCredits[748][0x78];

/* A value set to 1 when a switch is off, 0 when it is on (0x10016506, method table 0x101a70f0, 0x18 bytes). */
class ValueFromToggleAction : public ShellAction {
public:
    ValueFromToggleAction(ShellApp *app, int index, ShellToggle *toggle); // 0x10016506
    void Run() override;                                     // 0x1001655e

private:
    ShellApp *m_app;             // +0x0c
    int m_index;                 // +0x10
    ShellToggle *m_toggle;       // +0x14
};

/* Sets a switch (0x100165ba, method table 0x101a7100, 0x14 bytes). */
class SetToggleAction : public ShellAction {
public:
    SetToggleAction(ShellToggle *toggle, int state);         // 0x100165ba
    void Run() override;                                     // 0x10016609

private:
    ShellToggle *m_toggle;       // +0x0c
    int m_state;                 // +0x10
};

/* A spinner's arrows shown when a value is nonzero, hidden when it is 0, then the spinner drawn (0x1001c2ba, method
 * table 0x101a7b88, 0x18 bytes). */
class SpinArrowsAction : public ShellAction {
public:
    SpinArrowsAction(ShellSpin *spin, ShellApp *app, int index); // 0x1001c2ba
    void Run() override;                                     // 0x1001c312

private:
    ShellSpin *m_spin;           // +0x0c
    ShellApp *m_app;             // +0x10
    int m_index;                 // +0x14
};

/* Runs an action when a value is nonzero (0x100169a9, method table 0x101a7150, 0x18 bytes); the action is its own. */
class IfNonzeroAction : public ShellAction {
public:
    IfNonzeroAction(ShellApp *app, int index, ShellAction *action); // 0x100169a9
    ~IfNonzeroAction() override;                             // 0x100169e5
    void Run() override;                                     // 0x10016a5d

private:
    ShellApp *m_app;             // +0x0c
    int m_index;                 // +0x10
    ShellAction *m_action;       // +0x14
};

/* A value set to 1 when the graphics type spinner holds another renderer than hgsnd.cfg's +0x58 (both real ones,
 * not -1 / -2), else 0 (0x100e752e, method table 0x101ae2a8, 0x18 bytes). */
class GraphicsChangedAction : public ShellAction {
public:
    GraphicsChangedAction(HGApp *app, int index, ShellSpin *spin); // 0x100e752e
    void Run() override;                                     // 0x100e761a

private:
    HGApp *m_app;                // +0x0c
    ShellSpin *m_spin;           // +0x10
    int m_index;                 // +0x14
};

/* The detail spinners (4 .. 10) set to the defaults for the processor's speed (0x100e76b6, method table 0x101ae2b8,
 * 0x28 bytes); the table is cfgfiles.cpp's (0x101c5888), read as Cfg_ReadDisplay reads it. */
class DetailDefaultsAction : public ShellAction {
public:
    DetailDefaultsAction(ShellSpin *particles, ShellSpin *shadows, ShellSpin *lights, ShellSpin *textures,
                         ShellSpin *sky, ShellSpin *filter, ShellSpin *speakers); // 0x100e76b6
    void Run() override;                                     // 0x100e7962

private:
    ShellSpin *m_particles;      // +0x0c spinner 4 (PA)
    ShellSpin *m_shadows;        // +0x10 spinner 5 (SH)
    ShellSpin *m_lights;         // +0x14 spinner 6 (ML)
    ShellSpin *m_textures;       // +0x18 spinner 7 (OT)
    ShellSpin *m_sky;            // +0x1c spinner 8 (ST)
    ShellSpin *m_filter;         // +0x20 spinner 9 (TF)
    ShellSpin *m_speakers;       // +0x24 spinner 10 (DS)
};

/* The eleven spinners of the screen, in the order above (the two actions below hold them so). */
struct CombatSpins {
    ShellSpin *spin[11];
};

/* hgdif.cfg and hgsnd.cfg from the eleven spinners (0x100e3bae, method table 0x101ae288, 0x3c bytes). */
class StoreCombatAction : public ShellAction {
public:
    StoreCombatAction(HGApp *app, const CombatSpins &spins); // 0x100e3bae
    void Run() override;                                     // 0x100e3c57

private:
    HGApp *m_app;                // +0x0c
    CombatSpins m_spins;         // +0x10 .. +0x38
};

/* The eleven spinners from hgdif.cfg and hgsnd.cfg, then drawn (0x100e3ed0, method table 0x101ae298, 0x3c bytes). */
class LoadCombatAction : public ShellAction {
public:
    LoadCombatAction(HGApp *app, const CombatSpins &spins);  // 0x100e3ed0
    void Run() override;                                     // 0x100e3f79

private:
    HGApp *m_app;                // +0x0c
    CombatSpins m_spins;         // +0x10 .. +0x38
};

#endif
