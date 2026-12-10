/*
 * The network screens' items (the chat line, the session list) and shared actions (HGSHELL 1.2, analysis "common
 * actions"; the session is shellnet.h) and, in screens_net.cpp, the builders of the network screens ported so far:
 * 0x15 (the transport), 0x3a (the LAN connect), 0x24 (the LAN lobby), 0x3c (the channels), 0x3d (a new channel),
 * 0x31 (a new game), 0x2e (the host's room), 0x2f (a guest's room), 0x45 (a game's password), 0x46 ("you are now
 * the host"), 0x4a (a message, then the screen in value 2), 0x4b (killed in battle) and 0x27 (after a network
 * mission). The screens of the transports the port
 * does not offer are converted in `#if 0` blocks at the end (batch 5): Internet 0x32, 0x3b, 0x2d; modem / serial
 * 0x17, 0x1c, 0x18, 0x19.
 */
#ifndef HG_SHELL_SCREENS_NET_H
#define HG_SHELL_SCREENS_NET_H

#include "editor_items.h"
#include "framework.h"
#include "lists.h"

class HGApp;
class ShellBoundItem;
class ShellEditText;
class ShellGearList;
class ShellGearView;
class ShellListBox;
class ShellNumberSpin;
class ShellPairList;
class ShellProxyItem;
class ShellSpin;
class ShellTextItem;

/*
 * The chat line (0x1000ddea, method table 0x101a6a80, 0x10d bytes): a scrolling list of the session's lines (texts,
 * HgString *) with the line being typed drawn in its own window. Characters go in at the cursor while the line has
 * fewer than maxBytes bytes; Backspace / Delete / Left / Right edit and move the cursor; Up / Down scroll the lines;
 * Return sends the line ("S0") to everyone, or, while value teamValue is set, to the group named by the string whose
 * number value groupValue holds. While shown it is the session's chat line (0x1002dd2b).
 */
class ShellChatLine : public ShellListBox {
public:
    /* 0x1000ddea */
    ShellChatLine(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
                  int thumb, int thumbHover, int thumbPressed, int down, int downHover, int downPressed,
                  const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect, const ShellRect *barRect,
                  const ShellRect *downRect, int hasBar, const ShellRect *window, int font, uint8_t color,
                  int fieldD9, ShellApp *app, ShellNet *net, int teamValue, int groupValue, int reliable,
                  int maxBytes, int showsServer);
    ~ShellChatLine() override;                               // slot 0x00 (0x1000ec00 / 0x1000df78)
    void Enter() override;                                   // slot 0x04, 0x1000e03c
    void Leave() override;                                   // slot 0x08, 0x1000e061
    int CanFocus() override { return 1; }                    // slot 0x18, 0x1000e084
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x1000e094
    void Draw() override;                                    // slot 0x20, 0x1000e8eb
    void Append(void *entry) override;                       // slot 0x44, 0x1000ea9e: the new line selected
    void Clear() override;                                   // slot 0x50, 0x1000dfcf: the typed line too
    int EntryHeight(void *entry, int selected) override;     // slot 0x64, 0x1000ea1e
    void DrawEntry(void *entry, const ShellRect *rect, int selected) override; // slot 0x68, 0x1000ea54

    int ShowsServer() const { return m_showsServer; }        // 0x1000eaef

private:
    void FreeLines();            // the lines' texts freed (see screens_net.cpp)

    ShellRect m_window;          // +0xc0 where the typed line is drawn
    int m_font;                  // +0xd0
    int m_fontHeight;            // +0xd4
    uint8_t m_color;             // +0xd8
    int m_fieldD9;               // +0xd9 (1 in the lobby; nothing reads it)
    ShellNet *m_net;             // +0xdd
    HgString m_text;             // +0xe1 the line being typed
    ShellApp *m_app;             // +0xf1
    int m_teamValue;             // +0xf5
    int m_groupValue;            // +0xf9
    int m_reliable;              // +0xfd
    int m_showsServer;           // +0x101
    int m_maxBytes;              // +0x105
    int m_cursor;                // +0x109
};

/*
 * The session list (0x10005e6f, method table 0x101a6828, 0xe0 bytes): a list of wrapped texts (the sessions' names,
 * their karmas as the numbers) that shows the selected session's players in another list: selecting a session asks
 * for its players (0x1002d5eb), drawing lists them by name, level and (format 1) squad. Where the item over it hits,
 * it does not.
 */
class ShellSessionList : public ShellLineList {
public:
    /* 0x10005e6f */
    ShellSessionList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
                     int thumb, int thumbHover, int thumbPressed, int down, int downHover, int downPressed,
                     const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect,
                     const ShellRect *barRect, const ShellRect *downRect, int hasBar, int font, uint8_t color,
                     uint8_t selectedColor, int fieldD6, ShellNet *net, ShellLineList *players, ShellItem *over,
                     int format);
    ~ShellSessionList() override;                            // slot 0x00 (0x1000c350 / 0x10005f6d)
    void Draw() override;                                    // slot 0x20, 0x1000605b
    int HitTest(int x, int y) override;                      // slot 0x38, 0x10005f89
    void Select(int index) override;                         // slot 0x60, 0x10006adb

private:
    ShellLineList *m_players;    // +0xca
    ShellNet *m_net;             // +0xce
    ShellItem *m_over;           // +0xd2
    int m_fieldD6;               // +0xd6 (1 in the lobby; nothing reads it)
    int m_format;                // +0xda 0: "name [level]"; else that, a new line, a tab and the squad
    int16_t m_karma = 0;         // +0xde the session whose players were asked for (1.2 leaves it unset)
};

/* A player-list entry's number (0x12 bytes): the player's id, level, squad and rank (from its pilot record) and
 * whether it is a player (0) or a computer player, off (1) or on (2). */
#pragma pack(push, 1)
struct ShellPlayerEntry {
    uint16_t id;         // +0x00
    int32_t level;       // +0x02
    int32_t squad;       // +0x06
    int32_t rank;        // +0x0a
    int32_t state;       // +0x0e
};
#pragma pack(pop)

/*
 * A room's side list (0x100837ac, method table 0x101a9f50, 0x124 bytes): the side's players ("rank name (READY)",
 * the level and the squad in their own columns where asked), then computer players up to a number of entries
 * ("AI Player (disabled)" / "(enabled)"; a click turns one over where the list allows it). With no player listed
 * (and not an Internet game of more than 4) it shows "Computer Opponent" instead.
 */
class ShellPlayerList : public ShellPairList {
public:
    /* 0x100837ac */
    ShellPlayerList(ShellDisplay *display, ShellNet *net, int background, int backgroundHover, int up, int upHover,
                    int upPressed, int thumb, int thumbHover, int thumbPressed, int down, int downHover,
                    int downPressed, const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect,
                    const ShellRect *barRect, const ShellRect *downRect, int hasBar, int font, uint8_t aiOffColor,
                    uint8_t aiOnColor, uint8_t color, uint8_t selectedColor, int aiToggles, int showRank,
                    int showLevel, int showSquad, const ShellRect *levelRect, const ShellRect *squadRect);
    ~ShellPlayerList() override;                             // slot 0x00 (0x10089900 / 0x10083981)
    int Event(ShellEvent *event) override;                   // slot 0x1c, 0x100846e5
    void Draw() override;                                    // slot 0x20, 0x10084810
    void Move(int dx, int dy) override;                      // slot 0x3c, 0x1008442a
    void Clear() override;                                   // slot 0x50, 0x1008451c: computer players refilled
    int EntryHeight(void *entry, int selected) override;     // slot 0x64, 0x10083a9f
    void DrawEntry(void *entry, const ShellRect *rect, int selected) override; // slot 0x68, 0x10083ab5
    /* slot 0x80, 0x1008407d: a player before the first computer player (which goes) or at the end */
    virtual void AddPlayer(HgString name, uint16_t id, int rank, int level, int squad);
    virtual void AddPlayerCopy(HgString name, uint16_t id, int rank, int level, int squad); // slot 0x84, 0x1008437a

    void SetSize(int size) { m_size = size; }                // 0x100839ea
    void SetAiOffText(const HgString &text) { m_aiOffText = text; } // 0x10083a03
    void SetAiOnText(const HgString &text) { m_aiOnText = text; }   // 0x10083a22
    int PlayerCount();                                       // 0x10083a41
    void SetAi(int count);                                   // 0x10084576: the first count computer players on
    int AiCount();                                           // 0x10084608: the computer players on

private:
    void RemoveAt(int index);                                // 0x1008447b
    void FreeEntries();                                      // the entries' numbers (see screens_net.cpp)
    ShellPlayerEntry *EntryData(int index) { return reinterpret_cast<ShellPlayerEntry *>(DataAt(index)); }

    int m_font;                  // +0xc0
    int m_fontHeight;            // +0xc4
    uint8_t m_aiOffColor;        // +0xc8
    uint8_t m_aiOnColor;         // +0xc9
    uint8_t m_color;             // +0xca
    uint8_t m_selectedColor;     // +0xcb
    int m_showRank;              // +0xcc
    int m_showLevel;             // +0xd0
    int m_showSquad;             // +0xd4
    int m_size = 0;              // +0xd8 the entries the computer players fill up to
    HgString m_aiOffText;        // +0xdc
    HgString m_aiOnText;         // +0xec
    int m_aiToggles;             // +0xfc
    ShellNet *m_net;             // +0x100
    ShellRect m_levelRect;       // +0x104
    ShellRect m_squadRect;       // +0x114
};

/* The guest's ready toggle (0x100106c3, method table 0x101a6c90): turning it sends this machine's status word
 * ("S1": 1 when the toggle is off, ready); shown, it is on (not ready) again. */
class ShellReadyToggle : public ShellToggle {
public:
    /* 0x100106c3 */
    ShellReadyToggle(ShellDisplay *display, int onPicture, int onHoverPicture, int offPicture, int offHoverPicture,
                     const ShellRect *rect, ShellNet *net);
    ~ShellReadyToggle() override;                            // slot 0x00 (0x10010980 / 0x1001074d)
    void Enter() override;                                   // slot 0x04, 0x10010769
    void SetState(int on) override;                          // slot 0x48, 0x10010781

private:
    ShellNet *m_net;             // +0x38
};

/* Makes the session on a transport (0x1001884e, method table 0x101a7830): its slot 0x00 with 0 (IPX). */
class CreateSessionAction : public ShellAction {
public:
    explicit CreateSessionAction(ShellNet *net);                 // 0x1001884e
    void Run() override;                                         // 0x10018894

private:
    ShellNet *m_net;     // +0x0c
};

/*
 * Joins the listed session whose karma a value holds (0x100da0fa, method table 0x101aae40): one with a password
 * goes to the password screen; else the current session is left, the session joined (the lobby joined again when
 * that fails), this machine's player made and added to its side's group (waited for without a limit, as 1.2), and
 * the room screen shown.
 */
class JoinSessionAction : public ShellAction {
public:
    JoinSessionAction(HGApp *app, ShellNet *net, int index, int passwordScreen, int roomScreen); // 0x100da0fa
    void Run() override;                                         // 0x100da21b

private:
    HGApp *m_app;            // +0x0c
    ShellNet *m_net;         // +0x10
    int m_passwordScreen;    // +0x14
    int m_roomScreen;        // +0x18
    int m_index;             // +0x1c
};

/* Joins the session (a channel or the lobby) whose karma a value holds, else the lobby, and makes this machine's
 * player (0x100d3d29, method table 0x101aad00). */
class JoinChannelAction : public ShellAction {
public:
    JoinChannelAction(HGApp *app, int index);                    // 0x100d3d29
    void Run() override;                                         // 0x100d3d78

private:
    HGApp *m_app;        // +0x0c
    int m_index;         // +0x10
};

/* Makes a channel (the session type and the most players from values, the name from a string) with this machine's
 * player as its room host (0x100d3976, method table 0x101aacd0). */
class NewChannelAction : public ShellAction {
public:
    NewChannelAction(ShellNet *net, HGApp *app, int typeValue, int maxValue, int nameString); // 0x100d3976
    void Run() override;                                         // 0x100d39e0

private:
    ShellNet *m_net;     // +0x0c
    HGApp *m_app;        // +0x10
    int m_typeValue;     // +0x14
    int m_nameString;    // +0x18
    int m_maxValue;      // +0x1c
};

/* Leaves the session (0x10019d76, method table 0x101a7940): its slot 0x0c. */
class LeaveSessionAction : public ShellAction {
public:
    explicit LeaveSessionAction(ShellNet *net);                  // 0x10019d76
    void Run() override;                                         // 0x10019dbc

private:
    ShellNet *m_net;     // +0x0c
};

/* Lists the sessions of the type held in a value (0x100198f9, method table 0x101a7910). */
class EnumSessionsAction : public ShellAction {
public:
    EnumSessionsAction(ShellNet *net, ShellApp *app, int index); // 0x100198f9
    void Run() override;                                         // 0x10019951

private:
    ShellNet *m_net;     // +0x0c
    ShellApp *m_app;     // +0x10
    int m_index;         // +0x14
};

/* Fills a session list with the listed sessions whose kind has a bit of the mask: the name, the karma as the
 * number; the session selected before is selected again (0x100199a2, method table 0x101a7920). */
class FillSessionsAction : public ShellAction {
public:
    FillSessionsAction(ShellNet *net, ShellPairList *list, uint32_t mask); // 0x100199a2
    void Run() override;                                         // 0x100199fa

private:
    ShellNet *m_net;         // +0x0c
    ShellPairList *m_list;   // +0x10
    uint32_t m_mask;         // +0x14
};

/* A value set to the number of a list's selected entry, 0 with none (0x1001a413, method table 0x101a79a0). */
class SelectedKarmaAction : public ShellAction {
public:
    SelectedKarmaAction(ShellApp *app, ShellPairList *list, int index); // 0x1001a413
    void Run() override;                                         // 0x1001a46b

private:
    ShellApp *m_app;         // +0x0c
    ShellPairList *m_list;   // +0x10
    int m_index;             // +0x14
};

/* A value set to the current session's karma (0x1001a4f4, method table 0x101a79b0). */
class CurrentKarmaAction : public ShellAction {
public:
    CurrentKarmaAction(ShellNet *net, ShellApp *app, int index); // 0x1001a4f4
    void Run() override;                                         // 0x1001a54c

private:
    ShellApp *m_app;     // +0x0c
    ShellNet *m_net;     // +0x10
    int m_index;         // +0x14
};

/* A value set to the session's last result, the session taken from the application (0x1001a5a0, method table
 * 0x101a79c0). */
class AppResultAction : public ShellAction {
public:
    AppResultAction(ShellApp *app, int index);                   // 0x1001a5a0
    void Run() override;                                         // 0x1001a5ef

private:
    ShellApp *m_app;     // +0x0c
    int m_index;         // +0x10
};

/* A value set to the session's last result (0x100191b0, method table 0x101a78a0). */
class ResultAction : public ShellAction {
public:
    ResultAction(ShellApp *app, ShellNet *net, int index);       // 0x100191b0
    void Run() override;                                         // 0x10019208

private:
    ShellApp *m_app;     // +0x0c
    ShellNet *m_net;     // +0x10
    int m_index;         // +0x14
};

/* Runs an action when a value is set (flag 1) or clear (flag 0) (0x1001a657, method table 0x101a79d0). */
class IfFlagAction : public ShellAction {
public:
    IfFlagAction(ShellApp *app, int index, int flag, ShellAction *action); // 0x1001a657
    void Run() override;                                         // 0x1001a714

private:
    ShellApp *m_app;         // +0x0c
    int m_index;             // +0x10
    int m_flag;              // +0x14
    ShellAction *m_action;   // +0x18
};

/* Runs an action when a value is 0 (0x1001a782, method table 0x101a79e0). */
class IfZeroAction : public ShellAction {
public:
    IfZeroAction(ShellApp *app, int index, ShellAction *action); // 0x1001a782
    void Run() override;                                         // 0x1001a836

private:
    ShellApp *m_app;         // +0x0c
    int m_index;             // +0x10
    ShellAction *m_action;   // +0x14
};

/* Runs an action when the session's "server lost" flag has a value (0x1001a89a, method table 0x101a79f0). */
class IfLostAction : public ShellAction {
public:
    IfLostAction(ShellNet *net, int value, ShellAction *action); // 0x1001a89a
    void Run() override;                                         // 0x1001a94e

private:
    ShellNet *m_net;         // +0x0c
    ShellAction *m_action;   // +0x10
    int m_value;             // +0x14
};

/* Joins (or creates) the lobby and makes this machine's player from the chosen pilot (0x100d3e35, method table
 * 0x101aad10). */
class RejoinLobbyAction : public ShellAction {
public:
    RejoinLobbyAction(ShellNet *net, HGApp *app);                // 0x100d3e35
    void Run() override;                                         // 0x100d3e84

private:
    ShellNet *m_net;     // +0x0c
    HGApp *m_app;        // +0x10
};

/* Goes to the screen of the current transport (IPX, Internet, modem, null modem), the session destroyed first
 * where asked (0x1001b142 / 0x1001b1c1, method table 0x101a7a80). */
class GotoByTransportAction : public ShellAction {
public:
    GotoByTransportAction(ShellNet *net, ShellApp *app, int ipx, int internet, int modem, int serial); // 0x1001b142
    GotoByTransportAction(ShellNet *net, ShellApp *app, int ipx, int ipxDestroy, int internet, int internetDestroy,
                          int modem, int modemDestroy, int serial, int serialDestroy); // 0x1001b1c1
    void Run() override;                                         // 0x1001b258

private:
    ShellApp *m_app;         // +0x0c
    ShellNet *m_net;         // +0x10
    int m_screens[4];        // +0x14 by transport slot
    int m_destroy[4];        // +0x24
};

/* The players of the group named by a string listed again (0x10019fe9, method table 0x101a7970). */
class GroupPlayersAction : public ShellAction {
public:
    GroupPlayersAction(ShellNet *net, ShellApp *app, int index); // 0x10019fe9
    void Run() override;                                         // 0x1001a041

private:
    ShellNet *m_net;     // +0x0c
    ShellApp *m_app;     // +0x10
    int m_index;         // +0x14
};

/* The session's players listed again (index -1), or those of the listed session whose karma a value holds
 * (0x10019f00, method table 0x101a7960). */
class SessionPlayersAction : public ShellAction {
public:
    SessionPlayersAction(ShellNet *net, ShellApp *app, int index); // 0x10019f00
    void Run() override;                                         // 0x10019f58

private:
    ShellNet *m_net;     // +0x0c
    ShellApp *m_app;     // +0x10
    int m_index;         // +0x14
};

/* The groups listed until one is known, at most 5 times (0x1001930c, method table 0x101a78c0). */
class EnumGroupsAction : public ShellAction {
public:
    explicit EnumGroupsAction(ShellNet *net);                    // 0x1001930c
    void Run() override;                                         // 0x10019352

private:
    ShellNet *m_net;     // +0x0c
};

/* One of the application's strings set to an edit item's text (0x100225df, method table 0x101a7c68). */
class StringFromEditAction : public ShellAction {
public:
    StringFromEditAction(ShellApp *app, ShellEditText *edit, int index); // 0x100225df
    void Run() override;                                         // 0x10022637

private:
    ShellEditText *m_edit;   // +0x0c
    int m_index;             // +0x10
    ShellApp *m_app;         // +0x14
};

/* An item enabled while a list has a selected entry with a number, else disabled (0x10017a42, method table
 * 0x101a71e0). */
class EnableIfDataAction : public ShellAction {
public:
    EnableIfDataAction(ShellPairList *list, ShellBoundItem *item); // 0x10017a42
    void Run() override;                                         // 0x10017b13

private:
    ShellPairList *m_list;   // +0x0c
    ShellBoundItem *m_item;  // +0x10
};

/* A list's entry selected (-1: none) (0x10017c88, method table 0x101a7200). */
class SelectListAction : public ShellAction {
public:
    SelectListAction(ShellListBox *list, int index);             // 0x10017c88
    void Run() override;                                         // 0x10017cd7

private:
    ShellListBox *m_list;    // +0x0c
    int m_index;             // +0x10
};

/* The chosen pilot's 8 results back to a new pilot's (0x100e948a, method table 0x101ae338). */
class ResetResultsAction : public ShellAction {
public:
    explicit ResetResultsAction(HGApp *app);                     // 0x100e948a
    void Run() override;                                         // 0x100e955c

private:
    HGApp *m_app;        // +0x0c
};

/* Nothing (0x100163d3, method table 0x101a70d0). */
class NothingAction : public ShellAction {
public:
    explicit NothingAction(void *object);                        // 0x100163d3: the object kept, never used
    void Run() override;                                         // 0x10016419

private:
    void *m_object;      // +0x0c
};

/* Runs an action when a value is not the one given (0x10016c95, method table 0x101a7170). */
class IfNotValueAction : public ShellAction {
public:
    IfNotValueAction(ShellApp *app, int index, int value, ShellAction *action); // 0x10016c95
    void Run() override;                                         // 0x10016d52

private:
    ShellApp *m_app;         // +0x0c
    int m_index;             // +0x10
    int m_value;             // +0x14
    ShellAction *m_action;   // +0x18
};

/* An item over another passes events on, or not (0x10016db0, method table 0x101a7180): its slot 0x50. */
class SetForwardAction : public ShellAction {
public:
    SetForwardAction(ShellProxyItem *item, int forward);         // 0x10016db0
    void Run() override;                                         // 0x10016dff

private:
    ShellProxyItem *m_item;  // +0x0c
    int m_forward;           // +0x10
};

/* A value set to the C library's clock() (0x100160cd, method table 0x101a7090). */
class ClockValueAction : public ShellAction {
public:
    ClockValueAction(ShellApp *app, int index);                  // 0x100160cd
    void Run() override;                                         // 0x1001611c

private:
    ShellApp *m_app;         // +0x0c
    int m_index;             // +0x10
};

/* A value set to a number spinner's number (0x1001bf4f, method table 0x101a7b48). */
class ValueFromNumberAction : public ShellAction {
public:
    ValueFromNumberAction(ShellApp *app, int index, ShellNumberSpin *spin); // 0x1001bf4f
    void Run() override;                                         // 0x1001bfa7

private:
    ShellApp *m_app;         // +0x0c
    int m_index;             // +0x10
    ShellNumberSpin *m_spin; // +0x14
};

/* The session's game password set from a string (0x100d2c22, method table 0x101aac30). */
class SetPasswordAction : public ShellAction {
public:
    SetPasswordAction(ShellApp *app, int index);                 // 0x100d2c22
    void Run() override;                                         // 0x100d2c71

private:
    ShellApp *m_app;         // +0x0c
    int m_index;             // +0x10
};

/* The session's missions left set from a value (0x100d2b6f, method table 0x101aac20). */
class SetMissionsLeftAction : public ShellAction {
public:
    SetMissionsLeftAction(ShellApp *app, int index);             // 0x100d2b6f
    void Run() override;                                         // 0x100d2bbe

private:
    ShellApp *m_app;         // +0x0c
    int m_index;             // +0x10
};

/* Makes a game (the type and the most players from values, the name from a string, with a password when that
 * string is set), this machine's player as the room's host, the two sides' groups (strings 0xa then 9) and joins
 * its side's (0x100d37b7, method table 0x101aacc0). */
class CreateGameAction : public ShellAction {
public:
    CreateGameAction(ShellNet *net, HGApp *app, int typeValue, int maxValue, int nameString, int passwordString); // 0x100d37b7
    void Run() override;                                         // 0x100d382a

private:
    ShellNet *m_net;         // +0x0c
    HGApp *m_app;            // +0x10
    int m_typeValue;         // +0x14
    int m_nameString;        // +0x18
    int m_maxValue;          // +0x1c
    int m_passwordString;    // +0x24
};

/* Joins the listed game whose karma a value holds, makes this machine's player and joins its side's group (waited
 * for without a limit, as 1.2) (0x100d3a70, method table 0x101aace0). */
class JoinGameAction : public ShellAction {
public:
    JoinGameAction(HGApp *app, int index);                       // 0x100d3a70
    void Run() override;                                         // 0x100d3abf

private:
    HGApp *m_app;            // +0x0c
    int m_index;             // +0x10
};

/* The game's password sent to the room's host ("H6") (0x100d2dd2, method table 0x101aac40). */
class SendPasswordAction : public ShellAction {
public:
    explicit SendPasswordAction(ShellNet *net);                  // 0x100d2dd2
    void Run() override;                                         // 0x100d2e18

private:
    ShellNet *m_net;         // +0x0c
};

/* Rejected ("H4"): the game left, the sessions listed, the lobby joined again with this machine's player and the
 * screen of the transport shown (0x100da65f, method table 0x101aae50). */
class RejectedBackAction : public ShellAction {
public:
    RejectedBackAction(ShellNet *net, HGApp *app, int ipx, int internet, int modem, int serial); // 0x100da65f
    void Run() override;                                         // 0x100da718

private:
    HGApp *m_app;            // +0x0c
    ShellNet *m_net;         // +0x10
    int m_screens[4];        // +0x14 by transport slot
};

/* Accepted ("H5"): a screen shown (0x100daa23, method table 0x101aae60). */
class AcceptedGotoAction : public ShellAction {
public:
    AcceptedGotoAction(ShellNet *net, HGApp *app, int screen);   // 0x100daa23
    void Run() override;                                         // 0x100dab21

private:
    HGApp *m_app;            // +0x0c
    ShellNet *m_net;         // +0x10
    int m_screen;            // +0x14
};

/* The AI of the two side lists, when it changed, to the session and sent ("H3"), the lists drawn (0x100d844c,
 * method table 0x101aadb0). */
class AiChangedAction : public ShellAction {
public:
    AiChangedAction(ShellNet *net, ShellPlayerList *friends, ShellPlayerList *enemies); // 0x100d844c
    void Run() override;                                         // 0x100d86e8

private:
    ShellNet *m_net;             // +0x0c
    ShellPlayerList *m_friends;  // +0x10
    ShellPlayerList *m_enemies;  // +0x14
    int m_friendAi;              // +0x18
    int m_enemyAi;               // +0x1c
};

/* The session's AI of the two sides to the side lists where they differ (0x100d8910, method table 0x101aadc0). */
class AiFromNetAction : public ShellAction {
public:
    AiFromNetAction(ShellNet *net, ShellPlayerList *friends, ShellPlayerList *enemies); // 0x100d8910
    void Run() override;                                         // 0x100d8968

private:
    ShellNet *m_net;             // +0x0c
    ShellPlayerList *m_friends;  // +0x10
    ShellPlayerList *m_enemies;  // +0x14
};

/* The chosen pilot's skills to the session (0x100d8b2f, method table 0x101aadd0). */
class SkillBitsAction : public ShellAction {
public:
    SkillBitsAction(HGApp *app, ShellNet *net);                  // 0x100d8b2f
    void Run() override;                                         // 0x100d8b7e

private:
    HGApp *m_app;            // +0x0c
    ShellNet *m_net;         // +0x10
};

/* The player selected in a side list rejected ("H4") (0x100d8bcf, method table 0x101aade0). */
class RejectPlayerAction : public ShellAction {
public:
    RejectPlayerAction(ShellNet *net, ShellPlayerList *list);    // 0x100d8bcf
    void Run() override;                                         // 0x100d8c1e

private:
    ShellNet *m_net;             // +0x0c
    ShellPlayerList *m_list;     // +0x10
};

/* The launch sent ("H0", the mission first) and NMSAVE.CFG written (0x100d24ff, method table 0x101aabf0). */
class LaunchGameAction : public ShellAction {
public:
    explicit LaunchGameAction(ShellNet *net);                    // 0x100d24ff
    void Run() override;                                         // 0x100d2545

private:
    ShellNet *m_net;         // +0x0c
};

/* A value set to the chosen pilot's combat priority (0x100f0690, method table 0x101ae4c8). */
class PriorityValueAction : public ShellAction {
public:
    PriorityValueAction(HGApp *app, int index);                  // 0x100f0690
    void Run() override;                                         // 0x100f06df

private:
    HGApp *m_app;            // +0x0c
    int m_index;             // +0x10
};

/* The room's Launch enabled when the pilot may take the gear, two or more are in the game, every other one is
 * ready and (an Internet game of more than 4 other than type 0xd) both sides have players (0x100d2856, method
 * table 0x101aac10). */
class LaunchEnableAction : public ShellAction {
public:
    LaunchEnableAction(HGApp *app, ShellBoundItem *launch, ShellGearList *gears); // 0x100d2856
    void Run() override;                                         // 0x100d28ec

private:
    HGApp *m_app;            // +0x0c
    ShellNet *m_net;         // +0x10 the application's, taken when made
    ShellBoundItem *m_launch; // +0x14
    ShellGearList *m_gears;  // +0x18
};

/* When a side list becomes empty or gets players, up to five actions run (0x100d258e, method table 0x101aac00). */
class SidesChangedAction : public ShellAction {
public:
    SidesChangedAction(ShellPlayerList *friends, ShellPlayerList *enemies, ShellAction *first, ShellAction *second,
                       ShellAction *third, ShellAction *fourth, ShellAction *fifth); // 0x100d258e
    void Run() override;                                         // 0x100d2752

private:
    ShellPlayerList *m_friends;  // +0x0c
    ShellPlayerList *m_enemies;  // +0x10
    ShellAction *m_actions[5];   // +0x14 (the first always set; the others may be null)
    int m_friendsEmpty;          // +0x28
    int m_enemiesEmpty;          // +0x2c
};

/* The room's gear list's current file to the session (0x100d31f7, method table 0x101aac80). */
class GearFileToNetAction : public ShellAction {
public:
    GearFileToNetAction(ShellNet *net, ShellGearList *gears);    // 0x100d31f7
    void Run() override;                                         // 0x100d3246

private:
    ShellNet *m_net;         // +0x0c
    ShellGearList *m_gears;  // +0x10
};

/* The application's briefing's title to a text item, drawn (0x100d9a2e, method table 0x101aae20). */
class BriefingTitleAction : public ShellAction {
public:
    BriefingTitleAction(HGApp *app, ShellTextItem *text);        // 0x100d9a2e
    void Run() override;                                         // 0x100d9b09

private:
    HGApp *m_app;            // +0x0c
    ShellTextItem *m_text;   // +0x10
};

/* The room's mission made (the type, seed and combat priority from values) with the random mission generator,
 * kept in the session and sent ("H2"); its region to a value (0x100d8ed7, method table 0x101aae10). */
class RoomMissionAction : public ShellAction {
public:
    RoomMissionAction(HGApp *app, int seedValue, int typeValue, int priorityValue, int regionValue); // 0x100d8ed7
    void Run() override;                                         // 0x100d90eb

private:
    HGApp *m_app;            // +0x0c
    HgString m_cncs;         // +0x10 "CNCS Forces"
    HgString m_ast;          // +0x20 "AST Forces"
    int m_seedValue;         // +0x30
    int m_typeValue;         // +0x34
    int m_priorityValue;     // +0x38
    int m_regionValue;       // +0x3c
};

/* The mission types the room may play, by the last mission's type and the sides' squads, into a spinner (the one
 * chosen kept when it still is there; else the new one sent) (0x100daf55, method table 0x101aae90). */
class MissionTypesAction : public ShellAction {
public:
    MissionTypesAction(HGApp *app, ShellSpin *spin);             // 0x100daf55
    void Run() override;                                         // 0x100db123

private:
    HGApp *m_app;            // +0x0c
    ShellSpin *m_spin;       // +0x10
    uint16_t m_ast;          // +0x14 the groups' ids, found once (0xfa01 before)
    uint16_t m_cncs;         // +0x16
};

/* The host's side list made again from the side's group (waited for at most 10 listings); a new player gets the
 * mission and the AI again ("H2", "H3") (0x100d498f, method table 0x101aad70). */
class HostSideAction : public ShellAction {
public:
    HostSideAction(HGApp *app, int stringIndex, ShellPlayerList *list); // 0x100d498f
    void Run() override;                                         // 0x100d49e7

private:
    HGApp *m_app;            // +0x0c
    ShellPlayerList *m_list; // +0x10
    int m_stringIndex;       // +0x14
};

/* A guest's side list made again from the side's group (0x100d46fb, method table 0x101aad60). */
class GuestSideAction : public ShellAction {
public:
    GuestSideAction(HGApp *app, int stringIndex, ShellPlayerList *list); // 0x100d46fb
    void Run() override;                                         // 0x100d4753

private:
    HGApp *m_app;            // +0x0c
    ShellPlayerList *m_list; // +0x10
    int m_stringIndex;       // +0x14
};

/* Rejected ("H4"): a value set and a click given to an item (the room's Abort) (0x100d8c79, method table
 * 0x101aadf0). */
class RejectedClickAction : public ShellAction {
public:
    RejectedClickAction(HGApp *app, ShellNet *net, ShellItem *item, int index); // 0x100d8c79
    void Run() override;                                         // 0x100d8cda

private:
    HGApp *m_app;            // +0x0c
    ShellNet *m_net;         // +0x10
    ShellItem *m_item;       // +0x14
    int m_index;             // +0x18
};

/* This machine became the room's host: the flag cleared, a screen shown (0x100d32e9, method table 0x101aac90). */
class BecameHostAction : public ShellAction {
public:
    BecameHostAction(HGApp *app, ShellNet *net, int screen);     // 0x100d32e9
    void Run() override;                                         // 0x100d3341

private:
    HGApp *m_app;            // +0x0c
    ShellNet *m_net;         // +0x10
    int m_screen;            // +0x14
};

/* Runs an action once the session's sim messages came (players already in the mission) (0x100dea5a, method table
 * 0x101aaf30). */
class IfSimSeenAction : public ShellAction {
public:
    IfSimSeenAction(ShellNet *net, ShellAction *action);         // 0x100dea5a
    void Run() override;                                         // 0x100deb05

private:
    ShellNet *m_net;         // +0x0c
    ShellAction *m_action;   // +0x10
};

/* Back to the lobby of the transport (IPX, else Internet), through the message popup when a value is set
 * (0x100d3682, method table 0x101aacb0). */
class RoomBackAction : public ShellAction {
public:
    RoomBackAction(ShellNet *net, HGApp *app, int index, int popup, int internet, int ipx); // 0x100d3682
    void Run() override;                                         // 0x100d36f5

private:
    HGApp *m_app;            // +0x0c
    ShellNet *m_net;         // +0x10
    int m_index;             // +0x14
    int m_popup;             // +0x18
    int m_internet;          // +0x1c
    int m_ipx;               // +0x20
};

/* The room's briefing title and mission type, when they changed, to two text items (0x100d9c4c, method table
 * 0x101aae30). */
class RoomBriefingAction : public ShellAction {
public:
    RoomBriefingAction(HGApp *app, ShellTextItem *type, ShellTextItem *title); // 0x100d9c4c
    void Run() override;                                         // 0x100d9d30

private:
    HGApp *m_app;            // +0x0c
    ShellTextItem *m_type;   // +0x10
    ShellTextItem *m_title;  // +0x14
};

/* Runs an action when whether the gear list's current gear is above the pilot's limit is the one given
 * (0x10108f04, method table 0x101aebc0). */
class IfGearAboveAction : public ShellAction {
public:
    IfGearAboveAction(ShellGearList *gears, ShellAction *action, int above); // 0x10108f04
    void Run() override;                                         // 0x10108fb8

private:
    ShellGearList *m_gears;  // +0x0c
    ShellAction *m_action;   // +0x10
    int m_above;             // +0x14
};

/* The gear view's blink turned over (0x100f2458, method table 0x101ae698). */
class BlinkGearAction : public ShellAction {
public:
    explicit BlinkGearAction(ShellGearView *view);               // 0x100f2458
    void Run() override;                                         // 0x100f249e

private:
    ShellGearView *m_view;   // +0x0c
};

/* The death movie of the faction a value holds: NDEATH for 1, else SDEATH (0x10106950, method table 0x101aea88). */
class DeathMovieAction : public ShellAction {
public:
    DeathMovieAction(ShellApp *app, int index);                  // 0x10106950
    void Run() override;                                         // 0x1010699f

private:
    ShellApp *m_app;     // +0x0c
    int m_index;         // +0x10
};

/* ---- the after-action screen 0x27 ---- */

class ShellButton;
class ShellObjectiveList;

/*
 * The after-action screen's report list (0x1000c7bf, method table 0x101a6928, 0xce bytes): a scrolling list of texts
 * (HgString *: the sim's messages the session's pump puts in, ShellNet::SetReport) each drawn wrapped in the
 * entries' width, in its colour (the selected one in its own, the same here); drawn only while its draw flag (+0xc0)
 * is set. The texts are freed with the list and when it is emptied (1.2 freed the list's nodes only).
 */
class ShellReportList : public ShellListBox {
public:
    /* 0x1000c7bf */
    ShellReportList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover, int upPressed,
                    int thumb, int thumbHover, int thumbPressed, int down, int downHover, int downPressed,
                    const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect, const ShellRect *barRect,
                    const ShellRect *downRect, int hasBar, int font, uint8_t color);
    ~ShellReportList() override;                             // slot 0x00 (0x1000cb60 / 0x1000c98c)
    void Draw() override;                                    // slot 0x20, 0x1000ca72
    void Clear() override;                                   // slot 0x50 (the base's 0x100022d9, the texts freed)
    int EntryHeight(void *entry, int selected) override;     // slot 0x64, 0x1000c9d5
    void DrawEntry(void *entry, const ShellRect *rect, int selected) override; // slot 0x68, 0x1000ca0b
    void SetDrawn(int drawn) { m_drawn = drawn; }            // 0x1000c9a8

private:
    void FreeTexts();

    int m_drawn;                 // +0xc0
    int m_font;                  // +0xc4
    uint8_t m_color;             // +0xc8
    uint8_t m_selectedColor;     // +0xc9
    int m_fontHeight;            // +0xca
};

/* A value set to 1 when the chosen pilot was killed: its field 0xb is not 0xd and the objectives list's mission
 * total is under -199, else 0 (0x101067e0, method table 0x101aea68, 0x18 bytes). */
class KilledValueAction : public ShellAction {
public:
    KilledValueAction(HGApp *app, int index, ShellObjectiveList *list); // 0x101067e0
    void Run() override;                                         // 0x10106838

private:
    HGApp *m_app;                // +0x0c
    int m_index;                 // +0x10
    ShellObjectiveList *m_list;  // +0x14
};

/* The chosen pilot deleted (0x101068c0, method table 0x101aea78, 0x10 bytes). */
class DeleteChosenPilotAction : public ShellAction {
public:
    explicit DeleteChosenPilotAction(HGApp *app);                // 0x101068c0
    void Run() override;                                         // 0x10106906

private:
    HGApp *m_app;        // +0x0c
};

/* A value set to the chosen pilot's faction (0x10106a19, method table 0x101aea98, 0x14 bytes). */
class FactionValueAction : public ShellAction {
public:
    FactionValueAction(HGApp *app, int index);                   // 0x10106a19
    void Run() override;                                         // 0x10106a68

private:
    HGApp *m_app;        // +0x0c
    int m_index;         // +0x10
};

/* This machine's player renamed with the chosen pilot's record (0x100de915, method table 0x101aaf10). */
class RenamePilotAction : public ShellAction {
public:
    RenamePilotAction(HGApp *app, ShellNet *net);                // 0x100de915
    void Run() override;                                         // 0x100de964

private:
    HGApp *m_app;        // +0x0c
    ShellNet *m_net;     // +0x10
};

/*
 * The after-action screen's Continue (0x100d33a6, method table 0x101aaca0, 0x44 bytes): with no mission left, the
 * game left, the sessions listed (type 0x44e), the lobby joined with this machine's player and the lobby screen of
 * the transport (modem / serial: the session destroyed first); else back to the room: the host's or a guest's
 * screen of the transport. Screens by transport slot (IPX, Internet, modem, serial).
 */
class ContinueAction : public ShellAction {
public:
    ContinueAction(HGApp *app, ShellNet *net, int lobbyIpx, int lobbyInternet, int lobbyModem, int lobbySerial,
                   int hostIpx, int hostInternet, int hostModem, int hostSerial, int guestIpx, int guestInternet,
                   int guestModem, int guestSerial);              // 0x100d33a6
    void Run() override;                                         // 0x100d3461

private:
    HGApp *m_app;            // +0x0c
    ShellNet *m_net;         // +0x10
    int m_lobby[4];          // +0x14
    int m_host[4];           // +0x24
    int m_guest[4];          // +0x34
};

/* The mission's statistics and objectives kept by the session (0x101230b1) for the chosen pilot's side
 * (0x100d2e56, method table 0x101aac50). */
class NetStatsAction : public ShellAction {
public:
    NetStatsAction(HGApp *app, ShellNet *net);                   // 0x100d2e56
    void Run() override;                                         // 0x100d2ea5

private:
    ShellNet *m_net;     // +0x0c
    HGApp *m_app;        // +0x10
};

/* The session's after-action list set (0x100de6e2, method table 0x101aaee0). */
class SetReportListAction : public ShellAction {
public:
    SetReportListAction(ShellNet *net, ShellListBox *list);      // 0x100de6e2
    void Run() override;                                         // 0x100de731

private:
    ShellNet *m_net;         // +0x0c
    ShellListBox *m_list;    // +0x10
};

/* Runs an action when "every report is in" (0x1012936c) has a value (0x100de80a, method table 0x101aaf00). */
class IfAllReportedAction : public ShellAction {
public:
    IfAllReportedAction(ShellNet *net, int value, ShellAction *action); // 0x100de80a
    void Run() override;                                         // 0x100de8be

private:
    ShellNet *m_net;         // +0x0c
    ShellAction *m_action;   // +0x10
    int m_value;             // +0x14
};

/*
 * Once every report is in (0x100d3051, method table 0x101aac70): the session's results put into hgmsn.cfg's record
 * (0x101231f8) and into the application's, "HA" sent, the after-action list no longer the session's, Continue
 * enabled and drawn, the report list emptied, drawn and no longer drawn.
 */
class NetResultsAction : public ShellAction {
public:
    NetResultsAction(HGApp *app, ShellNet *net, ShellButton *next, ShellReportList *list); // 0x100d3051
    void Run() override;                                         // 0x100d30b2

private:
    ShellNet *m_net;             // +0x0c
    HGApp *m_app;                // +0x10
    ShellButton *m_next;         // +0x14
    ShellReportList *m_list;     // +0x18
};

/* This machine's report ("H8": whether its side won, as CNCS's then AST's word) (0x100d2f4b, method table
 * 0x101aac60). */
class SendReportAction : public ShellAction {
public:
    SendReportAction(HGApp *app, ShellNet *net);                 // 0x100d2f4b
    void Run() override;                                         // 0x100d2f9a

private:
    ShellNet *m_net;     // +0x0c
    HGApp *m_app;        // +0x10
};

/* ---- the screens 1.2 had for transports the port does not offer ---- */

#if 0 /* INTERNET (later): screens 0x32, 0x3b, 0x2d and their actions. To enable: HgNet must report an "Internet"
         transport and give HgNet_EnumServers / HgNet_SetGameServer / HgNet_GetAppVersion (hgnet.h's own #if 0
         block) and a dpDownloadUpdate; the COOKIE.INI stats service (shellnet.cpp's Cookie_* declarations) must
         exist; ShellDisplay needs 0x10030661 (the window hidden) for the update; ShellNet's INTERNET blocks are
         compiled with them. */

/* The session made on the Internet (0x100187b9, method table 0x101a7820): its slot 0x00 with 1. */
class CreateInternetAction : public ShellAction {
public:
    explicit CreateInternetAction(ShellNet *net);                // 0x100187b9
    void Run() override;                                         // 0x100187ff

private:
    ShellNet *m_net;     // +0x0c
};

/* A value set to 1 when dpGetAppVersion succeeds (0x1002bf05; the Internet lobby then asks the patch question), else
 * 0 (0x10019259, method table 0x101a78b0). */
class AppVersionAction : public ShellAction {
public:
    AppVersionAction(ShellApp *app, ShellNet *net, int index);   // 0x10019259
    void Run() override;                                         // 0x100192b1

private:
    ShellApp *m_app;     // +0x0c
    ShellNet *m_net;     // +0x10
    int m_index;         // +0x14
};

/* The update downloaded (dpDownloadUpdate, 0x1002bf4c) with the shell's window hidden first, then the shell asked to
 * quit (0x100de9ae, method table 0x101aaf20). */
class DownloadUpdateAction : public ShellAction {
public:
    DownloadUpdateAction(HGApp *app, ShellDisplay *display, ShellNet *net); // 0x100de9ae
    void Run() override;                                         // 0x100dea06

private:
    ShellNet *m_net;             // +0x0c
    ShellDisplay *m_display;     // +0x10
    HGApp *m_app;                // +0x14
};

/* The chosen pilot's results and territory from the COOKIE.INI stats server ('Q', HGApp::CookieStats 0x1012e6ca)
 * (0x100d45ee, method table 0x101aad40). */
class CookieStatsAction : public ShellAction {
public:
    explicit CookieStatsAction(HGApp *app);                      // 0x100d45ee
    void Run() override;                                         // 0x100d4634

private:
    HGApp *m_app;        // +0x0c
};

/* A chat line made the session's (0x1002dd2b) (0x1001b634, method table 0x101a7aa0). */
class AttachChatAction : public ShellAction {
public:
    AttachChatAction(ShellNet *net, ShellChatLine *line);        // 0x1001b634
    void Run() override;                                         // 0x1001b683

private:
    ShellNet *m_net;         // +0x0c
    ShellChatLine *m_line;   // +0x10
};

/* The game servers listed again into a list (0x1002b786) (0x1001a9a5, method table 0x101a7a00). */
class ListServersAction : public ShellAction {
public:
    ListServersAction(ShellNet *net, ShellPairList *list);       // 0x1001a9a5
    void Run() override;                                         // 0x1001a9f4

private:
    ShellNet *m_net;         // +0x0c
    ShellPairList *m_list;   // +0x10
};

/* The server list no longer the session's (0x1002b9ee) (0x1001aabd, method table 0x101a7a20). */
class DetachServersAction : public ShellAction {
public:
    explicit DetachServersAction(ShellNet *net);                 // 0x1001aabd
    void Run() override;                                         // 0x1001ab03

private:
    ShellNet *m_net;     // +0x0c
};

/* The server selected in a list made the game server (0x1002b943), then the sessions of the type a value holds
 * listed (0x1001af08, method table 0x101a7a50). */
class ServerChosenAction : public ShellAction {
public:
    ServerChosenAction(ShellNet *net, ShellPairList *list, ShellApp *app, int index); // 0x1001af08
    void Run() override;                                         // 0x1001af69

private:
    ShellNet *m_net;         // +0x0c
    ShellPairList *m_list;   // +0x10
    ShellApp *m_app;         // +0x14
    int m_index;             // +0x18
};
#endif

#if 0 /* MODEM/SERIAL: screens 0x17, 0x1c, 0x18, 0x19 and their actions. To enable: HgNet must report "Modem" and
         "Null Modem" transports and take ANET's commInitReq_t (phone number, init string, port, baud, dialing
         method) in HgNet_Create; ShellNet's MODEM/SERIAL blocks are compiled with them; HGApp::Goto must take the
         -1 of 0x1001b142's modem / serial screens (Q14, as 1.2). */

/* A text item's text emptied (0x100143b2) (0x10022988, method table 0x101a7ca8). */
class ClearTextAction : public ShellAction {
public:
    explicit ClearTextAction(ShellTextItem *item);               // 0x10022988
    void Run() override;                                         // 0x100229ce

private:
    ShellTextItem *m_item;   // +0x0c
};

/* The modem answers: the port from a value, the init string "ATZA", no phone number, the session made on the modem
 * (slot 0x00 with 2), its result to a value (0x10018b3d, method table 0x101a7850). */
class ModemAnswerAction : public ShellAction {
public:
    ModemAnswerAction(ShellNet *net, ShellApp *app, int portValue, int resultValue); // 0x10018b3d
    void Run() override;                                         // 0x10018b9e

private:
    ShellNet *m_net;         // +0x0c
    ShellApp *m_app;         // +0x10
    int m_portValue;         // +0x14
    int m_resultValue;       // +0x18
};

/* The modem dials: the port and the dialing method (tone / pulse) from values, the phone number from a string, the
 * init string "ATZ", the session made on the modem (slot 0x00 with 2), its result to a value (0x100188e3, method
 * table 0x101a7840). */
class ModemDialAction : public ShellAction {
public:
    ModemDialAction(ShellNet *net, ShellApp *app, int phoneString, int portValue, int dialingValue,
                    int resultValue);                            // 0x100188e3
    void Run() override;                                         // 0x10018956

private:
    ShellNet *m_net;         // +0x0c
    ShellApp *m_app;         // +0x10
    int m_phoneString;       // +0x14
    int m_portValue;         // +0x18
    int m_dialingValue;      // +0x1c
    int m_resultValue;       // +0x20
};

/* A string set to the text of the network result a value holds ("CONNECTED", ..., "HOST NOT RESPONDING")
 * (0x10018cb2, method table 0x101a7860; its table 0x101a7280). */
class ModemResultTextAction : public ShellAction {
public:
    ModemResultTextAction(ShellApp *app, int resultValue, int string); // 0x10018cb2
    void Run() override;                                         // 0x10018d9e

private:
    ShellApp *m_app;         // +0x0c
    int m_resultValue;       // +0x10
    int m_string;            // +0x14
};

/* The answering machine joins the session named by a string, the sessions of the type a value holds listed again
 * for up to 5 s; then this machine's player and its side's group (waited for without a limit, as 1.2) (0x100d3b9d,
 * method table 0x101aacf0). */
class ModemJoinAction : public ShellAction {
public:
    ModemJoinAction(HGApp *app, int nameString, int typeValue, int resultValue); // 0x100d3b9d
    void Run() override;                                         // 0x100d3bfe

private:
    HGApp *m_app;            // +0x0c
    int m_nameString;        // +0x10
    int m_resultValue;       // +0x14 (stored; Run does not read it)
    int m_typeValue;         // +0x18
};

/* The null modem connects: the port from a value, the init string "ATZ", the session made on the null modem (slot
 * 0x00 with 3), its result to a value (0x10018ecb, method table 0x101a7870). */
class SerialConnectAction : public ShellAction {
public:
    SerialConnectAction(ShellNet *net, ShellApp *app, int portValue, int resultValue); // 0x10018ecb
    void Run() override;                                         // 0x10018f2c

private:
    ShellNet *m_net;         // +0x0c
    ShellApp *m_app;         // +0x10
    int m_portValue;         // +0x14
    int m_resultValue;       // +0x18
};

/* As ModemResultTextAction, 1.2's own copy of the class and of the table (0x1001900a, method table 0x101a7880; its
 * table 0x101a7550). */
class SerialResultTextAction : public ShellAction {
public:
    SerialResultTextAction(ShellApp *app, int resultValue, int string); // 0x1001900a
    void Run() override;                                         // 0x10019062

private:
    ShellApp *m_app;         // +0x0c
    int m_resultValue;       // +0x10
    int m_string;            // +0x14
};

/*
 * The null modem's negotiation (0x100d3edb, method table 0x101aad20): for 3 s any listed session joined; else a game
 * made (the type and the most players from values, the name from a string, no password) with this machine's player
 * as the room's host and the sides' groups, and the other machine waited for up to 20 s; when both machines made a
 * session, the one whose karma is lower leaves and joins the other's (up to 10 tries); when nobody came, the session
 * left and destroyed and the result value set to 0x10 ("HOST NOT RESPONDING").
 */
class SerialNegotiateAction : public ShellAction {
public:
    SerialNegotiateAction(ShellNet *net, HGApp *app, int typeValue, int maxValue, int nameString,
                          int resultValue);                      // 0x100d3edb
    void Run() override;                                         // 0x100d3f4e

private:
    ShellNet *m_net;         // +0x0c
    HGApp *m_app;            // +0x10
    int m_typeValue;         // +0x14
    int m_maxValue;          // +0x18
    int m_nameString;        // +0x1c
    int m_resultValue;       // +0x20
};

/* The host's or a guest's room, by whether this machine is the room's host (0x100de60d, method table 0x101aaed0). */
class RoomByHostAction : public ShellAction {
public:
    RoomByHostAction(ShellNet *net, HGApp *app, int hostScreen, int guestScreen); // 0x100de60d
    void Run() override;                                         // 0x100de66e

private:
    HGApp *m_app;            // +0x0c
    ShellNet *m_net;         // +0x10
    int m_hostScreen;        // +0x14
    int m_guestScreen;       // +0x18
};
#endif

#endif
