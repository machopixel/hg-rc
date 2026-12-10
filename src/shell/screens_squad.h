/*
 * The squad briefing (HGSHELL 1.2, screen 5, B05: the player's gear and two squadmates with theirs, the mission's
 * briefing and territory, Launch) and the territory screen it opens (screen 0x3e, B62), with the items and actions
 * they use: the gear lists (0x1009a07f), the squadmate spinners (0x10076b6f), the gear view's 2D part (0x1008f28f)
 * and the Launch button (0x10094b70).
 */
#ifndef HG_SHELL_SCREENS_SQUAD_H
#define HG_SHELL_SCREENS_SQUAD_H

#include <cstdint>

#include "framework.h"
#include "items.h"
#include "lists.h"
#include "view3d.h"

class HGApp;
class HgString;
class ShellBriefingView;
class ShellTerritoryMap;
struct ShellGdf;

/* ---- items ---- */

/* A gear of a gear list (0x10 bytes): the file (a stock gear's 8-character name, or a *.GDF file's name with its
 * extension), the gear's name, the combat priority it needs and whether it is a stock gear. */
struct ShellGearEntry {
    HgString *file;      // +0x00
    HgString *name;      // +0x04
    int priority;        // +0x08
    int stock;           // +0x0c
};

/*
 * A gear list (0x1009a07f, method table 0x101aa380, 0xc2 bytes): a spinner whose ring holds the gears of the chosen
 * pilot's side whose combat priority the pilot has (all of them with `all`): the 25 stock gears, then the *.GDF files
 * of the game's folder (not USERGEAR.GDF); each shown by its gear's name.
 */
class ShellGearList : public ShellSpin {
public:
    /* 0x1009a07f */
    ShellGearList(const ShellRect *rect, HGApp *app, int background, int backgroundHover, int left, int leftHover,
                  int leftPressed, int right, int rightHover, int rightPressed, const ShellRect *textRect,
                  const ShellRect *leftRect, const ShellRect *rightRect, int font, uint8_t color, int all);
    ~ShellGearList() override;                               // slot 0x00 (0x100a0380 / 0x1009a28c)
    void Draw() override;                                    // slot 0x20, 0x1009b0ca
    virtual HgString File();                                 // slot 0x58, 0x1009ab04: the current gear's file
    virtual HgString Name();                                 // slot 0x5c, 0x1009ab6c: the current gear's name
    virtual void Fill();                                     // slot 0x60, 0x1009a38b

    int Priority();                                          // 0x1009abd5: the current gear's, -1 without one
    int IsStock();                                           // 0x1009ac58: 0 without one
    int AboveLimit();                                        // 0x1009ac10: the current gear's above the pilot's
    void SelectFile(const HgString &file);                   // 0x1009b039
    void RemoveFile(const HgString &file);                   // 0x1009af12
    void AddFile(const HgString &file);                      // 0x1009ac92: before the current one

private:
    void FreeEntries();                                      // the loop of 0x1009a28c / 0x1009a38b

    HGApp *m_app;                // +0xb6
    int m_all;                   // +0xba
    int m_limit;                 // +0xbe: the chosen pilot's combat priority, -1 before the first fill
};

/*
 * A squadmate spinner (0x10076b6f, method table 0x101a9ce8): a picture spinner whose entries are squadmates (their
 * number the entry's number, their portrait the picture); spinners made together form a ring (+0xce) and never show
 * the same squadmate. The text's colour follows the chosen pilot's side when the entry has a portrait.
 */
class ShellMateSpin : public ShellPicSpin {
public:
    /* 0x10076b6f: link, the spinner made before (null for the first) */
    ShellMateSpin(const ShellRect *rect, HGApp *app, ShellDisplay *display, int background, int backgroundHover,
                  int picture5, int left, int leftHover, int leftPressed, int picture9, int right, int rightHover,
                  int rightPressed, const ShellRect *textRect, const ShellRect *leftRect, const ShellRect *rightRect,
                  const HgString &prefix, const HgString &suffix, int font, uint8_t color, uint8_t northColor,
                  uint8_t southColor, int pictureLeft, int pictureTop, int pictureRight, int pictureBottom,
                  ShellMateSpin *link);
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x10077156
    void Draw() override;                                    // slot 0x20, 0x10077393
    void SelectData(int data) override;                      // slot 0x4c, 0x10076e2e
    void DrawArrows() override;                              // slot 0x54, 0x1007741d

    void StepNext();                                         // 0x10076f1a: to the next one no other spinner shows
    void StepPrev();                                         // 0x10076ff7: to the one before, likewise

private:
    int OthersShow(int data);                                // the ring walk of 0x10076e2e / 0x10076f1a

    ShellMateSpin *m_next;       // +0xce
    uint8_t m_northColor;        // +0xd2
    uint8_t m_southColor;        // +0xd3
    HGApp *m_app;                // +0xd4
};

/*
 * The gear view (0x1008f28f, method table 0x101aa1c8, 0xc4 bytes; on the shell's 3D view 0x100be960, view3d.h): the
 * gear's 3D model in its background picture (darker while the pilot lacks the combat priority) with, under it, its
 * weapons' names, or "Your combat priority is too low to use this gear." (blinking while the pointer is on the
 * disabled Launch button). It is never hit by the pointer, so nothing is picked on it.
 */
class ShellGearView : public ShellView3D {
public:
    /* 0x1008f28f: camera, screenRect, options and sizes the 3D library's (engine.h), x, y, z the camera words
       (float; 1.2 passed 0, 50, 500, replaced by the chassis' place when a gear is built) */
    ShellGearView(HGApp *app, const ShellRect *rect, int background, void *camera, void *screenRect, void *options,
                  void *sizes, float x, float y, float z, int font, uint8_t color, uint8_t blinkColor);
    ~ShellGearView() override;
    void Enter() override;                                   // slot 0x04, 0x1008f4c3
    void Draw() override;                                    // slot 0x20, 0x1008f502
    int HitTest(int x, int y) override;                      // slot 0x38, 0x1008f4f3: never hit
    void Load(const HgString *file) override;                // slot 0x4c, 0x1008f81d
    void Unload() override;                                  // slot 0x50, 0x1008f8a9

    void ToggleBlink() { m_blink = m_blink == 0; }           // 0x1008f487
    void SetBlink(int blink) { m_blink = blink; }            // 0x1008f4aa

private:
    ShellGdf *m_gdf;             // +0xae
    int m_font;                  // +0xb2
    uint8_t m_color;             // +0xb6
    uint8_t m_blinkColor;        // +0xb7
    int m_priority;              // +0xb8: the gear's combat priority
    int m_pilotPriority;         // +0xbc: the chosen pilot's
    int m_blink;                 // +0xc0
};

/*
 * The Launch button (0x10094b70, method table 0x101aa2a8, 0xa0 bytes): a button that, while disabled, makes the
 * gear view's priority warning blink (its own timer) while the pointer is on it.
 */
class ShellLaunchButton : public ShellButton {
public:
    /* 0x10094b70 */
    ShellLaunchButton(int bindings, const ShellRect *rect, ShellDisplay *display, int disabledPicture,
                      int normalPicture, int hoverPicture, int pressedPicture, ShellGearView *view, int timer,
                      int period);
    void Leave() override;                                   // slot 0x08, 0x10094ce6
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x10094d2e

private:
    ShellGearView *m_view;       // +0x90
    int m_timer;                 // +0x94: the timer's number (its events' type)
    int m_period;                // +0x98: ms
    int m_timerOn;               // +0x9c
};

/* the squadmates' names of each side (0x10255290 North, 0x10254fa0 South; made at start with language 0) */
extern const HgString g_shellMatesNorth[10];
extern const HgString g_shellMatesSouth[10];

/* ---- actions ---- */

/* Goes to a screen chosen by the chosen pilot's game mode (0x100e8d0a, method table 0x101ae308). */
class GotoByModeAction : public ShellAction {
public:
    GotoByModeAction(HGApp *app, int tour, int story, int multi); // 0x100e8d0a
    void Run() override;                                     // 0x100e8df7

private:
    HGApp *m_app;                // +0x0c
    int m_tour;                  // +0x10
    int m_story;                 // +0x14
    int m_multi;                 // +0x18
};

/* The waiting left clicks dropped (0x10016e4a, method table 0x101a7190): Shell_FlushClicks. */
class FlushClicksAction : public ShellAction {
public:
    explicit FlushClicksAction(ShellDisplay *display);       // 0x10016e4a
    void Run() override;                                     // 0x10016e90

private:
    ShellDisplay *m_display;     // +0x0c
};

/* A briefing view stopped (0x100ffbc3, method table 0x101ae938). */
class BriefingStopAction : public ShellAction {
public:
    explicit BriefingStopAction(ShellBriefingView *view);    // 0x100ffbc3
    void Run() override;                                     // 0x100ffc09

private:
    ShellBriefingView *m_view;   // +0x0c
};

/* The chosen pilot's territory at the mission in a value shown on a map (0x100e9290, method table 0x101ae328). */
class TerritoryAction : public ShellAction {
public:
    TerritoryAction(HGApp *app, ShellTerritoryMap *map, int value); // 0x100e9290
    void Run() override;                                     // 0x100e939f

private:
    HGApp *m_app;                // +0x0c
    ShellTerritoryMap *m_map;    // +0x10
    int m_value;                 // +0x14
};

/* A map's gear marker set to the region in a value (0x10106ac0, method table 0x101aeaa8). */
class MarkerAction : public ShellAction {
public:
    MarkerAction(HGApp *app, int value, ShellTerritoryMap *map); // 0x10106ac0
    void Run() override;                                     // 0x10106b18

private:
    HGApp *m_app;                // +0x0c
    int m_value;                 // +0x10
    ShellTerritoryMap *m_map;    // +0x14
};

/* Runs an action when the chosen pilot's game mode is (want 1) or is not (want 0) a mode (0x10106b69, method table
 * 0x101aeab8); it owns the action. */
class ModeGateAction : public ShellAction {
public:
    ModeGateAction(HGApp *app, int mode, int want, ShellAction *action); // 0x10106b69
    ~ModeGateAction() override;                              // 0x101086e0 / 0x10106bae
    void Run() override;                                     // 0x10106c26

private:
    HGApp *m_app;                // +0x0c
    int m_mode;                  // +0x10
    ShellAction *m_action;       // +0x14
    int m_want;                  // +0x18
};

/* An action run at most once per period (ms) while started (pairNode 0x1010eaef, method table 0x101aec30, 0x20
 * bytes; its base 0x1010e420); it owns the action. The clock is ftime's, in ms. */
class PeriodicAction : public ShellAction {
public:
    PeriodicAction(int period, ShellAction *action);         // 0x1010eaef
    ~PeriodicAction() override;                              // 0x1010f5a0 / 0x1010eb2c
    void Run() override;                                     // 0x1010eba4
    virtual void Start();                                    // slot 0x0c, 0x1010e48f
    virtual void Stop();                                     // slot 0x10, 0x1010e4cb

protected:
    int m_period;                // +0x0c
    int32_t m_seconds;           // +0x10: the last run's ftime
    int32_t m_ms;                // +0x14
    int m_running;               // +0x18
    ShellAction *m_action;       // +0x1c
};

/* Two (0x1010e547 / 0x1010e7d2) or three (0x1010e58e / 0x1010e819, the gear editor's) periodic actions started
 * (method table 0x101aebf8) or stopped (0x101aec08). */
class StartPeriodicAction : public ShellAction {
public:
    StartPeriodicAction(PeriodicAction *first, PeriodicAction *second); // 0x1010e547
    StartPeriodicAction(PeriodicAction *first, PeriodicAction *second, PeriodicAction *third); // 0x1010e58e
    void Run() override;                                     // 0x1010e635

private:
    PeriodicAction *m_actions[4]; // +0x0c .. +0x18 (the last two null)
};

class StopPeriodicAction : public ShellAction {
public:
    StopPeriodicAction(PeriodicAction *first, PeriodicAction *second); // 0x1010e7d2
    StopPeriodicAction(PeriodicAction *first, PeriodicAction *second, PeriodicAction *third); // 0x1010e819
    void Run() override;                                     // 0x1010e8c0

private:
    PeriodicAction *m_actions[4]; // +0x0c .. +0x18 (the last two null)
};

/* A gear list filled (0x100f095e, method table 0x101ae4f8). */
class FillGearsAction : public ShellAction {
public:
    explicit FillGearsAction(ShellGearList *list);           // 0x100f095e
    void Run() override;                                     // 0x100f09a4

private:
    ShellGearList *m_list;       // +0x0c
};

/* A string set to the chosen pilot's gear file (0x100f0d6a, method table 0x101ae548). */
class PilotGearStringAction : public ShellAction {
public:
    PilotGearStringAction(HGApp *app, int string);           // 0x100f0d6a
    void Run() override;                                     // 0x100f0db9

private:
    HGApp *m_app;                // +0x0c
    int m_string;                // +0x10
};

/* The gear whose file a string holds made a gear list's current one (0x100fbfaf, method table 0x101ae848). */
class SelectGearAction : public ShellAction {
public:
    SelectGearAction(HGApp *app, int string, ShellGearList *list); // 0x100fbfaf
    void Run() override;                                     // 0x100fc007

private:
    HGApp *m_app;                // +0x0c
    int m_string;                // +0x10
    ShellGearList *m_list;       // +0x14
};

/* The gear view turned (0x100f13e5, method table 0x101ae5a8): its model by the three words (ShellView3D::Turn). */
class TurnGearAction : public ShellAction {
public:
    TurnGearAction(ShellGearView *view, int a, float b, int c); // 0x100f13e5
    void Run() override;                                     // 0x100f1446

private:
    ShellGearView *m_view;       // +0x0c
    int m_a;                     // +0x10
    float m_b;                   // +0x14
    int m_c;                     // +0x18
};

/* A squadmate's gear list follows the spinner's squadmate: disabled for none, else showing the squadmate's gear
 * (the list's current one becomes it when the squadmate has none yet) (0x100efa17, method table 0x101ae488). */
class MateGearAction : public ShellAction {
public:
    MateGearAction(HGApp *app, ShellMateSpin *spin, ShellGearList *list); // 0x100efa17
    void Run() override;                                     // 0x100efa6f

private:
    HGApp *m_app;                // +0x0c
    ShellMateSpin *m_spin;       // +0x10
    ShellGearList *m_list;       // +0x14
};

/* The spinner's squadmate gets the list's current gear (0x100efbb3, method table 0x101ae498). */
class StoreMateGearAction : public ShellAction {
public:
    StoreMateGearAction(HGApp *app, ShellMateSpin *spin, ShellGearList *list); // 0x100efbb3
    void Run() override;                                     // 0x100efc0b

private:
    HGApp *m_app;                // +0x0c
    ShellMateSpin *m_spin;       // +0x10
    ShellGearList *m_list;       // +0x14
};

/* The two squadmate spinners filled with the squadmates the briefing allows (its word +0x2316, one bit per
 * squadmate from bit 1; bit 0: "none" can be chosen), when the pilot or that word changed since the last fill
 * (0x100ef4f6, method table 0x101ae478, 0x28 bytes). */
class FillMatesAction : public ShellAction {
public:
    FillMatesAction(HGApp *app, ShellMateSpin *spin1, ShellMateSpin *spin2, ShellGearList *list1,
                    ShellGearList *list2);                   // 0x100ef4f6
    void Run() override;                                     // 0x100ef574

private:
    HGApp *m_app;                // +0x0c
    ShellMateSpin *m_spin1;      // +0x10
    ShellMateSpin *m_spin2;      // +0x14
    ShellGearList *m_list1;      // +0x18
    ShellGearList *m_list2;      // +0x1c
    void *m_lastPilot;           // +0x20
    uint32_t m_lastMask;         // +0x24
};

/* Launch enabled while the list's gear needs no more combat priority than the chosen pilot has (0x100fcae1, method
 * table 0x101ae8b8). */
class LaunchCheckAction : public ShellAction {
public:
    LaunchCheckAction(HGApp *app, ShellGearList *list, ShellButton *launch); // 0x100fcae1
    void Run() override;                                     // 0x100fcb39

private:
    HGApp *m_app;                // +0x0c
    ShellGearList *m_list;       // +0x10
    ShellButton *m_launch;       // +0x14
};

/* A button enabled while the list's gear is not a stock gear (0x100fbe4d, method table 0x101ae828). */
class StockCheckAction : public ShellAction {
public:
    StockCheckAction(ShellGearList *list, ShellButton *button); // 0x100fbe4d
    void Run() override;                                     // 0x100fbe9c

private:
    ShellGearList *m_list;       // +0x0c
    ShellButton *m_button;       // +0x10
};

/* The chosen pilot's gear file set to the list's current gear (0x100f0871, method table 0x101ae4e8). */
class PilotGearAction : public ShellAction {
public:
    PilotGearAction(HGApp *app, ShellGearList *list);        // 0x100f0871
    void Run() override;                                     // 0x100f08c0

private:
    HGApp *m_app;                // +0x0c
    ShellGearList *m_list;       // +0x10
};

/* A string set to the list's current gear's name (0x100fbbb8, method table 0x101ae7f8) or file (0x100fbcae, method
 * table 0x101ae808). */
class GearNameStringAction : public ShellAction {
public:
    GearNameStringAction(HGApp *app, int string, ShellGearList *list); // 0x100fbbb8
    void Run() override;                                     // 0x100fbc10

private:
    HGApp *m_app;                // +0x0c
    int m_string;                // +0x10
    ShellGearList *m_list;       // +0x14
};

class GearFileStringAction : public ShellAction {
public:
    GearFileStringAction(HGApp *app, int string, ShellGearList *list); // 0x100fbcae
    void Run() override;                                     // 0x100fbd06

private:
    HGApp *m_app;                // +0x0c
    int m_string;                // +0x10
    ShellGearList *m_list;       // +0x14
};

/* The gear whose file a string holds taken out of a gear list (0x100fbda4, method table 0x101ae818). */
class RemoveGearAction : public ShellAction {
public:
    RemoveGearAction(HGApp *app, int string, ShellGearList *list); // 0x100fbda4
    void Run() override;                                     // 0x100fbdfc

private:
    HGApp *m_app;                // +0x0c
    int m_string;                // +0x10
    ShellGearList *m_list;       // +0x14
};

/* The file a string names deleted (0x100fbf06, method table 0x101ae838). */
class DeleteGearFileAction : public ShellAction {
public:
    DeleteGearFileAction(HGApp *app, int string);            // 0x100fbf06
    void Run() override;                                     // 0x100fbf55

private:
    HGApp *m_app;                // +0x0c
    int m_string;                // +0x10
};

/* The gear whose file a string holds loaded into the gear view (0x100f16ae, method table 0x101ae5d8). */
class LoadGearAction : public ShellAction {
public:
    LoadGearAction(HGApp *app, ShellView3D *view, int string); // 0x100f16ae
    void Run() override;                                     // 0x100f1706

private:
    HGApp *m_app;                // +0x0c
    ShellView3D *m_view;         // +0x10
    int m_string;                // +0x14
};

/* The gear view loads the gear a string holds when it changed since the last run, or empties when the string
 * is gone (0x100f17ab, method table 0x101ae5e8, 0x28 bytes). */
class ReloadGearAction : public ShellAction {
public:
    ReloadGearAction(HGApp *app, ShellView3D *view, int string); // 0x100f17ab
    void Run() override;                                     // 0x100f1873

private:
    HGApp *m_app;                // +0x0c
    ShellView3D *m_view;         // +0x10
    int m_string;                // +0x14
    HgString m_last;             // +0x18
};

/* A value set to a spinner's current number (0x1001c505, method table 0x101a7ba8). */
class SpinValueAction : public ShellAction {
public:
    SpinValueAction(ShellApp *app, ShellSpin *spin, int value); // 0x1001c505
    void Run() override;                                     // 0x1001c55d

private:
    ShellApp *m_app;             // +0x0c
    ShellSpin *m_spin;           // +0x10
    int m_value;                 // +0x14
};

/* The briefing of the mission in a value read into the application's record, then its title in its rectangle and
 * its map labels (a picture and a text each) drawn over an area (0x100e962d, method table 0x101ae348, 0x2d bytes). */
class BriefingLabelsAction : public ShellAction {
public:
    BriefingLabelsAction(HGApp *app, int value, int font, uint8_t color, int left, int top, int width, int height,
                         int draw);                          // 0x100e962d
    void Run() override;                                     // 0x100e9747
    void Reset() override;                                   // 0x100e97ee

private:
    HGApp *m_app;                // +0x0c
    int m_font;                  // +0x10
    int m_value;                 // +0x14
    uint8_t m_color;             // +0x18
    int m_left;                  // +0x19
    int m_top;                   // +0x1d
    int m_height;                // +0x21
    int m_width;                 // +0x25
    int m_draw;                  // +0x29
};

#endif
