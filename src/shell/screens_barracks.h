/*
 * The barracks (HGSHELL 1.2, screen 3, B03): the chosen pilot's rank insignia, medals, gear AI skills and record,
 * and the units that offered it a post in a picture spinner, the one chosen becoming the pilot's unit.
 */
#ifndef HG_SHELL_SCREENS_BARRACKS_H
#define HG_SHELL_SCREENS_BARRACKS_H

#include <cstdint>

#include "framework.h"

class HGApp;
class ShellPicSpin;

/* The chosen pilot's unit (field 7) set to the spinner's unit (0x100efccb, method table 0x101ae4a8, 0x14 bytes). */
class UnitFromSpinAction : public ShellAction {
public:
    UnitFromSpinAction(HGApp *app, ShellPicSpin *units);     // 0x100efccb
    void Run() override;                                     // 0x100efd1a

private:
    HGApp *m_app;                // +0x0c
    ShellPicSpin *m_units;       // +0x10
};

/* The rank insignia of the chosen pilot drawn in a rectangle (0x100eb6d3, method table 0x101ae3d8, 0x20 bytes). */
class RankInsigniaAction : public ShellAction {
public:
    RankInsigniaAction(HGApp *app, const ShellRect *rect);   // 0x100eb6d3
    void Run() override;                                     // 0x100eb738

private:
    HGApp *m_app;                // +0x0c
    ShellRect m_rect;            // +0x10
};

/* The chosen pilot's medals: a background, then each medal it has with its count (0x100eadd4, method table
 * 0x101ae3c8, 0x39 bytes). */
class MedalsAction : public ShellAction {
public:
    MedalsAction(HGApp *app, const ShellRect *rect, const ShellRect *rect2, int picture, int font,
                 uint8_t color);                             // 0x100eadd4
    void Run() override;                                     // 0x100eaebd

private:
    HGApp *m_app;                // +0x0c
    ShellRect m_rect;            // +0x10
    ShellRect m_rect2;           // +0x20 (not read)
    int m_picture;               // +0x30
    int m_font;                  // +0x34
    uint8_t m_color;             // +0x38
};

/* The chosen pilot's gear AI skills listed over a picture (0x100ecc65, method table 0x101ae418, 0x39 bytes). */
class SkillsAction : public ShellAction {
public:
    SkillsAction(HGApp *app, int picture, const ShellRect *pictureRect, const ShellRect *textRect, int font,
                 uint8_t color);                             // 0x100ecc65
    void Run() override;                                     // 0x100ecd04

private:
    HGApp *m_app;                // +0x0c
    int m_picture;               // +0x10
    ShellRect m_pictureRect;     // +0x14
    ShellRect m_textRect;        // +0x24
    int m_font;                  // +0x34
    uint8_t m_color;             // +0x38
};

/* The chosen pilot's record (name, score, missions won and lost, kills, rank, combat priority) drawn (0x100efd6d,
 * method table 0x101ae4b8, 0x25 bytes). */
class PilotRecordAction : public ShellAction {
public:
    PilotRecordAction(HGApp *app, const ShellRect *rect, int font, uint8_t color); // 0x100efd6d
    void Run() override;                                     // 0x100efde4

private:
    HGApp *m_app;                // +0x0c
    ShellRect m_rect;            // +0x10
    int m_font;                  // +0x20
    uint8_t m_color;             // +0x24
};

/* The units that offered the chosen pilot a post (field 8's bits) put in the spinner, its own unit selected
 * (0x100edfa4, method table 0x101ae458, 0x14 bytes). */
class FillOffersAction : public ShellAction {
public:
    FillOffersAction(HGApp *app, ShellPicSpin *units);       // 0x100edfa4
    void Run() override;                                     // 0x100edff3

private:
    HGApp *m_app;                // +0x0c
    ShellPicSpin *m_units;       // +0x10
};

#endif
