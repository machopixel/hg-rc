/*
 * The screens between the story's pilot screen and the sim (HGSHELL 1.2): the mission start (screen 0xe, actions
 * only: the mission's movie, then the briefing screen the briefing asks for), the field briefing (screen 0xc, B12:
 * the briefing's picture and text, Abort / Briefing / Launch), the base (screen 0xf, B15: Briefing, Barracks, Exit),
 * the actions they bind, and the writer of the player's units file USERSTAR.BWD (0x1005c4c0 .. 0x1005ce68).
 */
#ifndef HG_SHELL_SCREENS_BRIEFING_H
#define HG_SHELL_SCREENS_BRIEFING_H

#include <cstdint>

#include "framework.h"

class HGApp;
class ShellGearList;
class ShellItem;

/* ---- the units file (BWD) ---- */

/*
 * The units file being made (0x1005c4c0, 0x1a bytes): one shared 0x800-byte buffer (0x1025ca00) owned by one
 * writer at a time (0x10248dc0 / 0x10248dc4). Begin starts it with the "BWD" chunk (+4 the bytes used, +8 the
 * largest chunk, both set when written), "REV" ("1.22") and the "DTBL" chunk whose words +8 / +0xa count the units;
 * AddUnit adds a "GPS" chunk of a 0x5a-byte unit record; Write writes the bytes used to a file.
 */
class ShellUnitFile {
public:
    ShellUnitFile();                                         // 0x1005ca12 (0x1005c4c0)
    ~ShellUnitFile();                                        // 0x1005ca28 (0x1005c52b)
    int Begin();                                             // 0x1005ca85 (0x1005c936): 1 when it was free
    int AddUnit(const uint8_t *unit);                        // 0x1005caa7: 1 when the chunk went in
    int Write(const HgString &name);                         // 0x1005cb68 (0x1005c9bc, 0x1005ce68): 1 when written

private:
    int AddChunk(const void *chunk, int size);               // 0x1005c96a: 1 when the buffer grew

    uint8_t *m_table;        // +0x00: the DTBL chunk in the buffer (0x1025ca18)
    int32_t m_field04;       // +0x04
    uint8_t m_field0a[0x10]; // +0x0a
};

/* ---- actions ---- */

/* The movie before the mission held in a value (0x100ffcfe, method table 0x101ae958, 0x18 bytes): mission 0x20
 * gives 0x21's (the end) when the pilot's field 11 is 0x20, the second value is 6 and hgmsn.cfg's word +0x10 is 2. */
class MissionMovieAction : public ShellAction {
public:
    MissionMovieAction(HGApp *app, int missionValue, int screenValue); // 0x100ffcfe
    void Run() override;                                     // 0x100ffd56

private:
    HGApp *m_app;                // +0x0c
    int m_missionValue;          // +0x10
    int m_screenValue;           // +0x14
};

/* The briefing screen of the mission held in a value (0x100e8355, method table 0x101ae2d8, 0x20 bytes): the end
 * (as MissionMovieAction's: value 3 = 0, the credits 0x43), else the mission's briefing read into the application's
 * record and the screen in a value when it names no picture (+0xd), or the picture screen. */
class MissionRouteAction : public ShellAction {
public:
    MissionRouteAction(HGApp *app, int plainValue, int pictureScreen, int missionValue, int screenValue); // 0x100e8355
    void Run() override;                                     // 0x100e844b

private:
    HGApp *m_app;                // +0x0c
    int m_plainValue;            // +0x10
    int m_pictureScreen;         // +0x14
    int m_missionValue;          // +0x18
    int m_screenValue;           // +0x1c
};

/* The briefing record's picture (+0xd, a PCX) drawn at the picture's corner (0x100e873b, method table 0x101ae2e8). */
class BriefingPictureAction : public ShellAction {
public:
    explicit BriefingPictureAction(HGApp *app);              // 0x100e873b
    void Run() override;                                     // 0x100e87f2

private:
    HGApp *m_app;                // +0x0c
};

/* The briefing record's text (+0x1a) drawn in the record's rectangle (+0x1f06 .. +0x1f12, fractions of the
 * picture) on Reset (0x100e9d7d, method table 0x101ae358, 0x15 bytes). */
class BriefingAreaTextAction : public ShellAction {
public:
    BriefingAreaTextAction(HGApp *app, int font, uint8_t color); // 0x100e9d7d
    void Run() override;                                     // 0x100e9e8c: Reset
    void Reset() override;                                   // 0x100e9eab

private:
    HGApp *m_app;                // +0x0c
    int m_font;                  // +0x10
    uint8_t m_color;             // +0x14
};

/* The display's picture shown (0x10016345, method table 0x101a70c0): ShellDisplay::Present. */
class PresentAction : public ShellAction {
public:
    explicit PresentAction(ShellDisplay *display);           // 0x10016345
    void Run() override;                                     // 0x1001638b

private:
    ShellDisplay *m_display;     // +0x0c
};

/* The briefing record's first step's WAV played (+0x2326) (0x100ffe5c, method table 0x101ae968). */
class BriefingVoiceAction : public ShellAction {
public:
    explicit BriefingVoiceAction(HGApp *app);                // 0x100ffe5c
    void Run() override;                                     // 0x100ffea2

private:
    HGApp *m_app;                // +0x0c
};

/* USERSTAR.BWD written: the player's unit, then the squadmates chosen in two values (with their gear lists; -2 and
 * -1 for none), their sides into hgprm.cfg's +0x33e / +0x33f (0x100ff17c, method table 0x101ae8e8, 0x20 bytes). */
class WriteUnitsAction : public ShellAction {
public:
    WriteUnitsAction(HGApp *app, int mateValue1, int mateValue2, ShellGearList *gears1,
                     ShellGearList *gears2);               // 0x100ff17c
    void Run() override;                                     // 0x100ff1e6

private:
    HGApp *m_app;                // +0x0c
    int m_mateValue1;            // +0x10
    int m_mateValue2;            // +0x14
    ShellGearList *m_gears1;     // +0x18: the squadmates' gear lists (screen 5's; null from screen 0xc)
    ShellGearList *m_gears2;     // +0x1c
};

/* The chosen pilot's mission (field 12) set to the mission held in a value; for the random mission 0x22, to the
 * one in another value (0x100e2421, method table 0x101ae238, 0x18 bytes). */
class PilotMissionAction : public ShellAction {
public:
    PilotMissionAction(HGApp *app, int missionValue, int randomValue); // 0x100e2421
    void Run() override;                                     // 0x100e2479

private:
    HGApp *m_app;                // +0x0c
    int m_missionValue;          // +0x10
    int m_randomValue;           // +0x14
};

#endif
