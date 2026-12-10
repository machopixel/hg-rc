/*
 * The tour and multiplayer pilot screens and the training screen (HGSHELL 1.2): the pilot choice of tour and
 * multiplayer (screen 1, B01), the new pilot popup with side and unit (screen 8, B08), the tour's two squad screens
 * (screen 2, B02, faction 1; screen 9, B09, faction 0), the training missions (screen 0x10, B16), and the actions
 * and items they use.
 */
#ifndef HG_SHELL_SCREENS_TOUR_H
#define HG_SHELL_SCREENS_TOUR_H

#include <cstdint>

#include "framework.h"

class HGApp;
class ShellButton;
class ShellDisplay;
class ShellPairList;
class ShellPicSpin;
class ShellPilot;
class ShellSpin;
class ShellTextItem;

/* ---- items ---- */

/*
 * A PCX picture held as pixels (0x1002384b, method table 0x101a7cd0, 0x39d bytes; the territory map's own kind
 * 0x100af621, method table 0x101aa6c0, adds its resource name at +0x391): the file's 0x80-byte head, its pixels
 * (bytes per line x height) and its palette part (0x301 bytes: the marker and 0x300 bytes). 1.2 also wrote pixels
 * back into PCX bytes (slots 0x0c and 0x10, 0x10024224 / 0x10023f9d) for the territory map's composed picture; the
 * port composes that picture in 32 bits and draws it as it is, so those two
 * are not ported.
 */
class ShellPcxImage {
public:
    explicit ShellPcxImage(const char *name);                // 0x100af621 (0x1002384b, 0x10023642)
    virtual ~ShellPcxImage();                                // slot 0x00 (0x100b2d50 / 0x100af658)
    virtual int Read(const uint8_t *data, uint32_t size);    // slot 0x04, 0x10023b1e: 1 when the sizes agree
    void Load();                                             // 0x100af674: the resource name.PCX read
    int Width() const { return m_width; }
    int Height() const { return m_height; }
    const uint8_t *Pixels() const { return m_pixels; }
    uint32_t PixelBytes() const { return m_pixelBytes; }

private:
    int m_width;                 // +0x004: the bytes per line (head +0x42)
    int m_height;                // +0x008
    uint8_t m_head[0x80];        // +0x00c
    uint8_t m_palette[0x301];    // +0x08c
    uint8_t *m_pixels;           // +0x38d
    char m_name[0xc];            // +0x391
    uint32_t m_pixelBytes;       // the port's: the pixels' size
};

/*
 * The territory map (0x1008994f, method table 0x101aa030, 0x110 bytes; its base 0x100aeef0, method table
 * 0x101aa678): a map picture (name +0xe4) on which each of 19 regions is shown from the north picture or the south
 * one, by the border between them (+0x24, 0x101a9fd8, and +0x70, random), with a gear marker; then the overlay
 * picture. Entered, it loads the three pictures and composes the map (0x100af954; 1.2 into PCX bytes, the port into
 * a 32-bit picture in the screen palette's colours), drawn over its rectangle with the gear marker B05SGEAR.SHP at the
 * marker's region.
 */
class ShellTerritoryMap : public ShellItem {
public:
    /* 0x1008994f */
    ShellTerritoryMap(ShellDisplay *display, const ShellRect *rect, const char *base, const char *north,
                      const char *south, int overlay);
    /* 0x100aef0f: the base class alone (method table 0x101aa678, 0x10c bytes: no overlay; screen 0x3e) */
    ShellTerritoryMap(ShellDisplay *display, const ShellRect *rect, const char *base, const char *north,
                      const char *south);
    ~ShellTerritoryMap() override;                           // slot 0x00: the pictures still held freed
    void Enter() override;                                   // slot 0x04, 0x100af0cc
    void Leave() override;                                   // slot 0x08, 0x100af2da
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x100af397: none taken
    void Draw() override;                                    // slot 0x20, 0x10089b18 (the base's 0x100af3a6)
    void SetControl(const float *control);                   // 0x100af4c3: the 19 fractions (each 0 .. 1)
    void SetMarker(int region) { m_marker = region; }        // 0x100afba4: the gear marker's region, -1 none

private:
    ShellDisplay *m_display;     // +0x1c
    float m_borders[0x13];       // +0x24: 0x101a9fd8
    float m_random[0x13];        // +0x70: each region's north share (0x10089aaf at start, SetControl)
    char m_north[0x14];          // +0xbc
    char m_south[0x14];          // +0xd0
    char m_base[0x14];           // +0xe4
    void Compose();                                          // 0x100af954 (on the base picture)
    void DrawMap();                                          // 0x100af3a6: the composed map and the marker

    ShellPcxImage *m_pictures[3]; // +0xf8: base, north, south
    uint32_t *m_composed;        // +0x104: the composed map (1.2: as a PCX file; here 32-bit colours)
    int m_marker;                // +0x108: the region of the gear marker, -1 none
    int m_overlay;               // +0x10c: -1 for the base class (it has none)
    int m_composedWidth;         // the port's: +0x104's row length (1.2's PCX bytes per line)
    int m_composedHeight;        // the port's: +0x104's rows
};

/* A briefing step's scene (1.2: the view's +0x2769, read from the step's BRF resource by 0x10110644): the camera's
 * place and angles (x, y, z, then the words the camera keeps at +0x10, +0xc, +0x14), the figure count and up to 200
 * figures of 0x31 bytes: +0 the WTB resource's name (8 characters, +8 cleared when it is loaded), +0xd x, +0x11 y,
 * +0x15 z (floats), +0x19 .. +0x21 the three angles (Node_SetRotation's words), +0x25 .. +0x2d a scale (floats). */
enum { BRIEFING_MAX_FIGURES = 200 };
struct ShellBriefingScene {
    float camera[6];                                 // +0x00
    int32_t count;                                   // +0x18
    uint8_t figures[BRIEFING_MAX_FIGURES][0x31];     // +0x1c
};

/*
 * The briefing view (0x10072e2f, method table 0x101a9bb8, 0x4dfd bytes; its base 0x10071bb0): a briefing record
 * (+0x379, as the application's), its text drawn in the text rectangle, and when started its steps one after the
 * other, each for its seconds (a scene of 3D figures over the map background, its WAV played), then the map item
 * drawn. A step's scene (0x100725fb: the step's BRF file, the camera, the figures' WTB models under a root node at
 * their middle) is drawn through the 3D engine (0x10072251: the camera at the scene's place, the polygons put into
 * the view's rectangle of the menu picture, as the gear views do, view3d.h) between the map background and the
 * overlay, and turned by 5 degrees at each drawing of the same step; a step whose scene file is missing draws nothing
 * the first time. The camera keys move the camera.
 */
class ShellBriefingView : public ShellItem {
public:
    /* 0x10072e2f: camera, screenRect, options and sizes the 3D library's (engine.h) */
    ShellBriefingView(const ShellRect *rect, ShellDisplay *display, const ShellRect *textRect, int background,
                      int overlay, int resource38, int font, uint8_t color, void *camera, void *screenRect,
                      void *options, void *sizes, ShellItem *map);
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x10071ce2: the camera keys
    void Draw() override;                                    // slot 0x20, 0x10072f4e
    virtual void Load(const char *briefing);                 // slot 0x44, 0x10072b04
    virtual void SetRecord(const uint8_t *record);           // slot 0x48, 0x10072ad3
    virtual void Toggle();                                   // slot 0x4c, 0x10072b30: start, or stop
    virtual void Stop();                                     // slot 0x50, 0x10073213
    void DrawText();                                         // 0x10072c27: the briefing's text

private:
    void DrawScene();                                        // 0x10072251
    int LoadStep(int step);                                  // 0x100725fb: 0 when the step's scene is missing

    ShellDisplay *m_display;     // +0x1c
    ShellRect m_textRect;        // +0x20
    int m_background;            // +0x30
    int m_overlay;               // +0x34
    int m_resource38;            // +0x38
    int m_running;               // +0x3c
    int m_done;                  // +0x40
    int m_font;                  // +0x44
    uint8_t m_color;             // +0x48
    int m_start;                 // +0x49: seconds
    int m_figureCount;           // +0x51
    struct HgNode *m_root;       // +0x55: the scene's root node, null without a scene
    struct HgNode *m_figures[BRIEFING_MAX_FIGURES]; // +0x59: the figures' nodes (null: no model)
    uint8_t m_record[0x23f0];    // +0x379
    ShellBriefingScene m_scene;  // +0x2769
    int m_step;                  // +0x4dcd: -1 before the first
    float m_camera[6];           // +0x4dd1 .. +0x4de5
    void *m_cameraRecord;        // +0x4de9: the library's camera
    void *m_screenRect;          // +0x4ded: its drawing surface record
    void *m_options;             // +0x4df1: its render options
    void *m_screenSizes;         // +0x4df5: its screen sizes
    ShellItem *m_map;            // +0x4df9
};

/* ---- actions ---- */

/* An application value set to rand() (0x10016026, method table 0x101a7080; 1.2 asked the display, 0x10034fab). */
class RandomValueAction : public ShellAction {
public:
    RandomValueAction(ShellApp *app, int index);             // 0x10016026
    void Run() override;                                     // 0x10016075

private:
    ShellApp *m_app;             // +0x0c
    int m_index;                 // +0x10
};

/* The side names of the chosen pilot (0x100d8d4e, method table 0x101aae00): strings 0xb (its side) and 0xc (the
 * other), value 0x27 (10 for faction 1, else 9). */
class SideNamesAction : public ShellAction {
public:
    explicit SideNamesAction(HGApp *app);                    // 0x100d8d4e
    void Run() override;                                     // 0x100d8d94

private:
    HGApp *m_app;                // +0x0c
};

/* Goes to a screen chosen by the chosen pilot's game mode and faction (0x100e8f73, method table 0x101ae318). */
class GotoByPilotAction : public ShellAction {
public:
    GotoByPilotAction(HGApp *app, int tour1, int tour0, int story, int multi1, int multi0); // 0x100e8f73
    void Run() override;                                     // 0x100e9072

private:
    HGApp *m_app;                // +0x0c
    int m_tour1;                 // +0x10
    int m_tour0;                 // +0x14
    int m_story;                 // +0x18
    int m_multi1;                // +0x1c
    int m_multi0;                // +0x20
};

/*
 * The panel of the pilot selected in a list (0x100ebab2, method table 0x101ae3f8, 0x55 bytes): on a change of
 * selection four text items get its missions, kills, rank and side, and the panel is drawn (Reset): the panel
 * picture, the unit's insignia, the unit's name with its requirements and perks.
 */
class PilotPanelAction : public ShellAction {
public:
    PilotPanelAction(ShellDisplay *display, ShellPairList *list, ShellTextItem *missions, ShellTextItem *kills,
                     ShellTextItem *rank, ShellTextItem *side, const ShellRect *rect, int picture,
                     const ShellRect *insigniaRect, int font, uint8_t color); // 0x100ebab2
    void Run() override;                                     // 0x100ebbde
    void Reset() override;                                   // 0x100ebf4b

private:
    ShellDisplay *m_display;     // +0x0c
    ShellPilot *m_pilot;         // +0x10 the pilot shown
    ShellPairList *m_list;       // +0x14
    ShellTextItem *m_missions;   // +0x18
    ShellTextItem *m_kills;      // +0x1c
    ShellTextItem *m_rank;       // +0x20
    ShellTextItem *m_side;       // +0x28
    ShellRect m_rect;            // +0x2c
    ShellRect m_insigniaRect;    // +0x3c (from m_rect's corner)
    int m_picture;               // +0x4c
    int m_font;                  // +0x50
    uint8_t m_color;             // +0x54
};

/* The side spinner filled for the game mode in a value (0x100edc85, method table 0x101ae438): North (1), and South
 * (0) outside the story. */
class FillSidesAction : public ShellAction {
public:
    FillSidesAction(HGApp *app, ShellSpin *sides, int value); // 0x100edc85
    void Run() override;                                     // 0x100edcdd

private:
    HGApp *m_app;                // +0x0c
    ShellSpin *m_sides;          // +0x10
    int m_value;                 // +0x14
};

/* The unit spinner filled for the side spinner's side and the game mode in a value, when either changed since the
 * last fill (0x100edd82, method table 0x101ae448; the last ones kept in 0x1022d618 / 0x1022d61c). */
class FillUnitsAction : public ShellAction {
public:
    FillUnitsAction(HGApp *app, ShellSpin *sides, ShellPicSpin *units, int value); // 0x100edd82
    void Run() override;                                     // 0x100edde3

private:
    HGApp *m_app;                // +0x0c
    ShellSpin *m_sides;          // +0x10
    ShellPicSpin *m_units;       // +0x14
    int m_value;                 // +0x18
};

/* A display animation's mode (0x10015965, method table 0x101a7010): ShellDisplay::SetAnimationMode. */
class AnimationModeAction : public ShellAction {
public:
    AnimationModeAction(ShellDisplay *display, int index, int mode); // 0x10015965
    void Run() override;                                     // 0x100159bd

private:
    ShellDisplay *m_display;     // +0x0c
    int m_index;                 // +0x10
    int m_mode;                  // +0x14
};

/* The display's animations played to their end, then another screen (0x10015a09, method table 0x101a7020). */
class FinishAnimationsGotoAction : public ShellAction {
public:
    FinishAnimationsGotoAction(ShellApp *app, int screen);   // 0x10015a09
    void Run() override;                                     // 0x10015a58

private:
    ShellApp *m_app;             // +0x0c
    int m_screen;                // +0x10
};

/* The screen's animations opened (0x100158a0, method table 0x101a7000, 0x8c bytes): up to 10 records of resource,
 * mode and a word. */
class StartAnimationsAction : public ShellAction {
public:
    StartAnimationsAction(ShellDisplay *display, const int32_t *specs, int count); // 0x100158a0
    void Run() override;                                     // 0x1001590c

private:
    ShellDisplay *m_display;     // +0x0c
    int32_t m_specs[30];         // +0x10
    int m_count;                 // +0x88
};

/* A resource drawn in a rectangle (0x10015051, method table 0x101a6f90). */
class DrawResourceAction : public ShellAction {
public:
    DrawResourceAction(ShellDisplay *display, int resource, const ShellRect *rect); // 0x10015051
    void Run() override;                                     // 0x10015100

private:
    ShellDisplay *m_display;     // +0x0c
    int m_resource;              // +0x10
    ShellRect m_rect;            // +0x14
};

/* Starts a timer of the shell's window (0x10016668, method table 0x101a7110): events of type id every ms. */
class SetTimerAction : public ShellAction {
public:
    SetTimerAction(ShellDisplay *display, int id, int ms);   // 0x10016668
    void Run() override;                                     // 0x100166c0

private:
    ShellDisplay *m_display;     // +0x0c
    int m_id;                    // +0x10
    int m_ms;                    // +0x14
};

/* Stops a timer of the shell's window (0x1001671f, method table 0x101a7120). */
class KillTimerAction : public ShellAction {
public:
    KillTimerAction(ShellDisplay *display, int id);          // 0x1001671f
    void Run() override;                                     // 0x1001676e

private:
    ShellDisplay *m_display;     // +0x0c
    int m_id;                    // +0x10
};

/* An item drawn (0x10016472, method table 0x101a70e0). */
class DrawItemAction : public ShellAction {
public:
    explicit DrawItemAction(ShellItem *item);                // 0x10016472
    void Run() override;                                     // 0x100164b8

private:
    ShellItem *m_item;           // +0x0c
};

/* The briefing of the mission in a value into a briefing view (0x100ff9d0, method table 0x101ae908): mission 0x22
 * takes the application's briefing record, the others their briefing resource. */
class LoadBriefingAction : public ShellAction {
public:
    LoadBriefingAction(HGApp *app, ShellBriefingView *view, int value); // 0x100ff9d0
    void Run() override;                                     // 0x100ffa28

private:
    HGApp *m_app;                // +0x0c
    ShellBriefingView *m_view;   // +0x10
    int m_value;                 // +0x14
};

/* A briefing view's text drawn (0x100ffab5, method table 0x101ae918). */
class BriefingTextAction : public ShellAction {
public:
    explicit BriefingTextAction(ShellBriefingView *view);    // 0x100ffab5
    void Run() override;                                     // 0x100ffafb

private:
    ShellBriefingView *m_view;   // +0x0c
};

/* A briefing view started or stopped (0x100ffb39, method table 0x101ae928). */
class BriefingToggleAction : public ShellAction {
public:
    explicit BriefingToggleAction(ShellBriefingView *view);  // 0x100ffb39
    void Run() override;                                     // 0x100ffb7f

private:
    ShellBriefingView *m_view;   // +0x0c
};

/* The application's Launch (slot 0x0c) (0x100df6b3, method table 0x101ae1f8). */
class LaunchAction : public ShellAction {
public:
    explicit LaunchAction(ShellApp *app);                    // 0x100df6b3
    void Run() override;                                     // 0x100df6f9

private:
    ShellApp *m_app;             // +0x0c
};

/* a button whose four pictures are drawn each in its own rectangle (0x1000f7ce), the rectangles those of pictures
 * disabled .. disabled + 3, the item's rectangle the one under the pointer (disabled + 2): squad and base screens */
ShellButton *NewSquadButton(ShellDisplay *display, int bindings, int disabled);

/* 0x10254808: the 23 ranks, by a pilot's field 2 (made at start with language 0) */
extern const HgString g_shellRankNames[23];
/* 0x102569f8: the 19 units' names (texts.h), by a pilot's field 7; 0x101ab9a0: their perks (English) */
extern HgString *const g_shellUnitNames[19];
extern const char *const g_shellUnitPerks[19];

#endif
