/*
 * The network screens' items, shared actions and the builders of the network screens ported so far
 * (screens_net.h). Fixes of 1.2 bugs:
 *   - FillSessionsAction's "selected before" karma is 0 when nothing was selected (1.2 compared an unset local;
 *     karmas are never 0, so nothing matches, as 1.2 in practice);
 *   - the chat line frees its lines' texts when it is emptied or destroyed (1.2 freed the list's nodes only, as the
 *     other lists of "Shell items"); its team line goes to group 0 when no group has the name (1.2: an unset id);
 *   - the session list decodes a player's record in 0x102 bytes, as the session does (1.2: 0x18 bytes on the stack,
 *     which a 16-byte name's NUL passed by one), and a level or squad number past its table (the record comes from
 *     another machine) shows nothing (1.2 read past the tables); its karma starts at 0 (1.2: unset);
 *   - JoinSessionAction's group id starts at 0 (1.2: unset; never read, the side is 0 or 1).
 * Batch 3 ("(batch 3)"):
 *   - Reject sends "H4" only for a player entry (1.2 sent it for a selected computer player too, whose id 0 sends to
 *     everyone, so every guest was rejected);
 *   - the side lists' and the mission-type list's records are decoded into 0x102 bytes (1.2: 0x18, which a 16-byte
 *     name's NUL passed by one; after a 0x18-byte copy the name had no end), and a rank, level or squad number past
 *     its table shows nothing (1.2 read past the tables);
 *   - the side list's computer-player entries start with their unused fields 0, JoinGameAction's group id at 0
 *     (1.2: unset); the side list's slot 0x84 and the mission-type list do not leak a heap copy of each name.
 * Batch 4 ("(batch 4)"):
 *   - the after-action screen's report list frees its texts when it is emptied or destroyed (1.2 freed the nodes
 *     only), as the chat line;
 *   - Continue goes nowhere for a transport slot outside 0 .. 3 (1.2 went to an unset screen number); the pilot
 *     actions do nothing without a chosen pilot (1.2 read through null).
 * Batch 5 ("(batch 5)"), the Internet and modem / serial screens, at the end in `#if 0` blocks (not compiled):
 *   - a network result past the results' table shows an empty text (1.2 read past the 18 entries);
 *   - the modem / null-modem joins' group id starts at 0 (1.2: unset), as JoinGameAction.
 */
#include <cstring>
#include <ctime>

#include "controls.h"
#include "display.h"
#include "engine.h"
#include "environment.h"
#include "hgapp.h"
#include "items.h"
#include "lists.h"
#include "pilot.h"
#include "res_tables.h"
#include "rmg.h"
#include "screens_debrief.h"
#include "screens_net.h"
#include "screens_squad.h"
#include "screens_start.h"
#include "screens_story.h"
#include "screens_title.h"
#include "screens_tour.h"
#include "shellnet.h"
#include "text.h"
#include "texts.h"
#if 0 /* INTERNET (later): IfValuesAction, WarFiguresAction (at the end) */
#include "screens_editor.h"
#include "screens_tourmission.h"
#endif
#if 0 /* MODEM/SERIAL: PresentAction (at the end) */
#include "screens_briefing.h"
#endif

/* static strings of 1.2, made with the language as it was at start (0) */
static HgString g_joinCncsForces("CNCS Forces", 0);   // 0x10253f28
static HgString g_joinAstForces("AST Forces", 0);     // 0x10253fc8
static const HgString g_netNewLine('\n');             // 0x102454d0 (made at start)

/* 0x101a6768: the combat priority levels' names (5 bytes each) */
static const char g_netLevelNames[0x1b][5] = {
    "C9", "C8", "C7", "C6", "C5", "C4", "C3", "C2", "C1", "B9", "B8", "B7", "B6", "B5",
    "B4", "B3", "B2", "B1", "A9", "A8", "A7", "A6", "A5", "A4", "A3", "A2", "A1",
};

/* 0x102455d0: the squads' names (texts.h, 0x10 bytes each in 1.2) */
static const HgString *const g_netSquadNames[19] = {
    &g_textBlackJackals, &g_textHarvestWind, &g_textProphetSWish, &g_textNorthernStar_2, &g_textTemplars,
    &g_textGrassrunners, &g_textStormRiders, &g_textNovaRedriders, &g_textRovingGuns, &g_textCatSPaws,
    &g_textSandDemons, &g_textGreenHell, &g_textTinMen, &g_textIgnusLegionaires, &g_textSilverVipers,
    &g_textAzureDevils, &g_textSkyhawks, &g_textRepublicSPride, &g_textLegionNoire,
};

/* 0x1024d0f0: the ranks' names (0x10087d73, made at start) */
static const HgString g_netRanks[23] = {
    HgString("Corporal", 0),   HgString("Sr Corporal", 0), HgString("Ranger", 0),     HgString("Sr Ranger", 0),
    HgString("Sergeant", 0),   HgString("Sr Sergeant", 0), HgString("Sgt Major", 0),  HgString("Lt", 0),
    HgString("Captain", 0),    HgString("Major", 0),       HgString("Colonel", 0),    HgString("S-Caporal", 0),
    HgString("Caporal", 0),    HgString("S-Sergent", 0),   HgString("Sergent", 0),    HgString("S-Adjudant", 0),
    HgString("Adjudant", 0),   HgString("Adj-Chef", 0),    HgString("Sgt-Major", 0),  HgString("Sous-Lt", 0),
    HgString("Lt", 0),         HgString("S-Cmndt", 0),     HgString("Commandant", 0),
};

/* 0x10256348: the squads' numbers (0x10110c6f, made at start) */
static const HgString g_netSquadNumbers[19] = {
    HgString("21st", 0), HgString("67th", 0), HgString("11th", 0),  HgString("29th", 0),  HgString("81st", 0),
    HgString("31st", 0), HgString("55th", 0), HgString("74th", 0),  HgString("33rd", 0),  HgString("7th", 0),
    HgString("17th", 0), HgString("21st", 0), HgString("5th", 0),   HgString("12th", 0),  HgString("M49th", 0),
    HgString("M12th", 0), HgString("99th", 0), HgString("1st", 0),  HgString("2nd", 0),
};

/* 0x10254128: the mission types' names (0x100dafc5, made at start) */
static const HgString g_netMissionTypes[14] = {
    HgString("Strike", 0),           HgString("Battle", 0),         HgString("Search and Destroy", 0),
    HgString("Pursue", 0),           HgString("Capture", 0),        HgString("Supply Raid", 0),
    HgString("Rear Area Raid", 0),   HgString("Reconnaissance", 0), HgString("Rear Area Strike", 0),
    HgString("Duel", 0),             HgString("Ambush", 0),         HgString("Garrison", 0),
    HgString("Hold the Line", 0),    HgString("Free for All", 0),
};

/* 0x10002f40 */
static void Offset(ShellRect *rect, int dx, int dy)
{
    rect->left += dx;
    rect->right += dx;
    rect->top += dy;
    rect->bottom += dy;
}

/* ---------------------------------------------------------------- the chat line */

/* FUNCTION: HGSHELL 0x1000ddea: the scrolling list's fields (0x10001970), the typed line's window (from the line's
 * corner), its font and height, the colour, the session and the values that choose the line's group */
ShellChatLine::ShellChatLine(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                             int upPressed, int thumb, int thumbHover, int thumbPressed, int down, int downHover,
                             int downPressed, const ShellRect *rect, const ShellRect *inner, const ShellRect *upRect,
                             const ShellRect *barRect, const ShellRect *downRect, int hasBar,
                             const ShellRect *window, int font, uint8_t color, int fieldD9, ShellApp *app,
                             ShellNet *net, int teamValue, int groupValue, int reliable, int maxBytes,
                             int showsServer)
{
    Setup(display, background, backgroundHover, up, upHover, upPressed, thumb, thumbHover, thumbPressed, down,
          downHover, downPressed, rect, inner, upRect, barRect, downRect, hasBar);
    m_window = *window;
    Offset(&m_window, m_rect.left, m_rect.top);
    m_font = font;
    m_color = color;
    m_fieldD9 = fieldD9;
    m_net = net;
    m_fontHeight = m_display->FontHeight(font);
    m_cursor = 0;
    m_app = app;
    m_teamValue = teamValue;
    m_groupValue = groupValue;
    m_reliable = reliable;
    m_maxBytes = maxBytes;
    m_showsServer = showsServer;
}

/* FUNCTION: HGSHELL 0x1000ec00 / 0x1000df78 (the lines' texts freed: see the top) */
ShellChatLine::~ShellChatLine()
{
    FreeLines();
}

/* the lines' texts (1.2 kept them: see the top) */
void ShellChatLine::FreeLines()
{
    if (m_list.First() != 0) {
        do {
            delete static_cast<HgString *>(m_list.Get());
        } while (m_list.Next() != 0);
    }
}

/* FUNCTION: HGSHELL 0x1000e03c: shown, the session's lines come here */
void ShellChatLine::Enter()
{
    ShellItem::Enter();
    m_net->AttachChat(this);
}

/* FUNCTION: HGSHELL 0x1000e061 */
void ShellChatLine::Leave()
{
    m_net->AttachChat(nullptr);
    ShellItem::Leave();
}

/*
 * FUNCTION: HGSHELL 0x1000e094: key down (0x13): Backspace (8) takes the character before the cursor, Delete (0x2e)
 * the one at it, Left / Right (0x25 / 0x27) move the cursor, Up / Down (0x26 / 0x28) scroll the lines (1 for these
 * two only), Return (0xd) sends the line (to the group named by string value(m_groupValue) while value(m_teamValue)
 * is set, else to everyone), empties it and shows the last line; a character (0x14, always 1) other than Backspace,
 * Tab, line feed and Return goes in at the cursor while the line has fewer than m_maxBytes bytes. Other events as a
 * scrolling list.
 */
int ShellChatLine::Event(ShellEvent *event)
{
    int handled = 0;

    switch (event->type) {
    case 0x13:
        switch (event->data) {
        case 0x26:
            handled = 1;
            Scroll(1);
            Draw();
            break;
        case 0x28:
            handled = 1;
            Scroll(0);
            Draw();
            break;
        case 0x25:
            if (m_cursor > 0)
                m_cursor--;
            Draw();
            break;
        case 0x27:
            if (m_cursor < m_text.Length())
                m_cursor++;
            Draw();
            break;
        case 0x2e:
            if (m_cursor < m_text.Length()) {
                HgString right = m_text.Right(m_text.Length() - m_cursor - 1);
                HgString left = m_text.Left(m_cursor);

                m_text = left + right;
            }
            Draw();
            break;
        case 8:
            if (m_cursor > 0) {
                HgString right = m_text.Right(m_text.Length() - m_cursor);
                HgString left = m_text.Left(m_cursor - 1);

                m_text = left + right;
                m_cursor--;
                Draw();
            }
            break;
        case 0xd: {
            uint16_t group = 0;     /* 1.2: unset when no group has the name (see the top) */

            if (m_app->Value(m_teamValue) != 0)
                m_net->GroupByName(m_app->String(m_app->Value(m_groupValue)), &group);
            m_net->SendChat(group, &m_text, m_reliable);
            m_text = HgString();
            m_cursor = 0;
            Select(Count() - 1);
            Draw();
            break;
        }
        default:
            break;
        }
        break;
    case 0x14: {
        char key = (char)event->data;

        handled = 1;
        if (key != 8 && key != 10 && key != 9 && key != 13 && m_text.Bytes() < m_maxBytes) {
            HgString right = m_text.Right(m_text.Length() - m_cursor);
            HgString c = HgString::Byte((uint8_t)key);
            HgString left = m_text.Left(m_cursor);

            m_text = (left + c) + right;
            m_cursor++;
            Draw();
        }
        break;
    }
    default:
        handled = ShellListBox::Event(event);
        break;
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x1000e8eb: the lines as a scrolling list, then the typed line in its window ("|" at the cursor
 * while it has the keyboard focus) */
void ShellChatLine::Draw()
{
    HgString shown = m_text.Left(m_cursor);

    if (m_focused != 0)
        shown += HgString('|');
    shown += m_text.Right(m_text.Length() - m_cursor);
    ShellListBox::Draw();
    m_display->SetTextColor(m_color);
    m_display->DrawTextInRect(&shown, &m_window, m_font);
    m_display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x1000ea9e: at the end, then selected (1.2 also noted whether the last line was selected
 * before, and never used it) */
void ShellChatLine::Append(void *entry)
{
    ShellListBox::Append(entry);
    Select(Count() - 1);
}

/* FUNCTION: HGSHELL 0x1000dfcf: the lines (their texts freed: see the top) and the typed line emptied */
void ShellChatLine::Clear()
{
    FreeLines();
    ShellListBox::Clear();
    m_text = HgString();
}

/* FUNCTION: HGSHELL 0x1000ea1e: the line's height wrapped in the entries' width */
int ShellChatLine::EntryHeight(void *entry, int selected)
{
    (void)selected;
    return m_display->TextHeight(m_font, static_cast<HgString *>(entry), m_inner.right - m_inner.left + 1);
}

/* FUNCTION: HGSHELL 0x1000ea54: the line wrapped in the rectangle, selected or not */
void ShellChatLine::DrawEntry(void *entry, const ShellRect *rect, int selected)
{
    (void)selected;
    m_display->SetTextColor(m_color);
    m_display->DrawTextInRect(static_cast<HgString *>(entry), rect, m_font);
    m_display->ResetTextColor();
}

/* ---------------------------------------------------------------- the session list */

/* FUNCTION: HGSHELL 0x10005e6f: the scrolling list's fields (0x10001970), the font and colours (the font's height
 * is not taken, as 1.2), the session, the players' list, the item over it and the players' format */
ShellSessionList::ShellSessionList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                                   int upPressed, int thumb, int thumbHover, int thumbPressed, int down,
                                   int downHover, int downPressed, const ShellRect *rect, const ShellRect *inner,
                                   const ShellRect *upRect, const ShellRect *barRect, const ShellRect *downRect,
                                   int hasBar, int font, uint8_t color, uint8_t selectedColor, int fieldD6,
                                   ShellNet *net, ShellLineList *players, ShellItem *over, int format)
{
    Setup(display, background, backgroundHover, up, upHover, upPressed, thumb, thumbHover, thumbPressed, down,
          downHover, downPressed, rect, inner, upRect, barRect, downRect, hasBar);
    m_font = font;
    m_color = color;
    m_selectedColor = selectedColor;
    m_net = net;
    m_players = players;
    m_over = over;
    m_fieldD6 = fieldD6;
    m_format = format;
}

/* FUNCTION: HGSHELL 0x1000c350 / 0x10005f6d */
ShellSessionList::~ShellSessionList() {}

/*
 * FUNCTION: HGSHELL 0x1000605b: the list, then the players' list emptied and, while the selected session is the
 * one whose players were asked for, filled with them (the decoded name, " [", the level, "]"; format 1 adds a new
 * line, a tab and the squad; the player's id as the number) and drawn
 */
void ShellSessionList::Draw()
{
    ShellListBox::Draw();
    if (m_players == nullptr)
        return;
    m_players->Clear();
    if (m_selected != -1) {
        int *data = DataAt(m_selected);

        if (data != nullptr && (int16_t)*data == m_karma) {
            int count = m_net->ListedCount();

            for (int i = 0; i < count; i++) {
                ShellNetPlayer player;
                uint8_t record[0x102];      /* see the top */
                HgString *line;
                const char *level;
                HgString squad;

                m_net->ListedPlayer(i, &player);
                ShellNet::Decode(&player.name, record);
                ShellNet::Unencode(record);
                level = record[6] < 0x1b ? g_netLevelNames[record[6]] : "";     /* see the top */
                if (m_format == 0) {
                    line = new HgString(HgString(reinterpret_cast<const char *>(record + 8), g_shellLanguage) +
                                        HgString(" [", g_shellLanguage) + HgString(level, g_shellLanguage) +
                                        HgString("]", g_shellLanguage));
                } else {
                    if (record[4] < 19)
                        squad = *g_netSquadNames[record[4]];
                    line = new HgString(HgString(reinterpret_cast<const char *>(record + 8), g_shellLanguage) +
                                        HgString(" [", g_shellLanguage) + HgString(level, g_shellLanguage) +
                                        HgString("]", g_shellLanguage) + g_netNewLine + HgString('\t') + squad);
                }
                m_players->AddItem(line, new int(player.id));
            }
        }
    }
    m_players->Draw();
}

/* FUNCTION: HGSHELL 0x10005f89: nothing where the item over the list hits */
int ShellSessionList::HitTest(int x, int y)
{
    if (m_over->HitTest(x, y) != 0)
        return 0;
    return ShellItem::HitTest(x, y);
}

/*
 * FUNCTION: HGSHELL 0x10006adb: selected; with an entry selected the players' list is emptied and the session's
 * players asked for (with no number, the current session's). 1.2 also passed "sessionlist::select(%d)" with the
 * index to an empty logger (0x1002bcef).
 */
void ShellSessionList::Select(int index)
{
    int *data;

    ShellListBox::Select(index);
    if (m_selected == -1)
        return;
    data = DataAt(m_selected);
    if (m_players != nullptr)
        m_players->Clear();
    if (data != nullptr) {
        m_karma = (int16_t)*data;
        m_net->ListedPlayers(m_karma);
    } else {
        m_karma = 0;
        m_net->EnumPlayers();
    }
}

/* ---------------------------------------------------------------- the side list */

/* FUNCTION: HGSHELL 0x100837ac: the scrolling list's fields (0x10001970), the font and its height, the colours (AI
 * off, AI on, a player, a player selected), the columns asked for and their rectangles (from the list's corner),
 * whether its computer players turn over, the session */
ShellPlayerList::ShellPlayerList(ShellDisplay *display, ShellNet *net, int background, int backgroundHover, int up,
                                 int upHover, int upPressed, int thumb, int thumbHover, int thumbPressed, int down,
                                 int downHover, int downPressed, const ShellRect *rect, const ShellRect *inner,
                                 const ShellRect *upRect, const ShellRect *barRect, const ShellRect *downRect,
                                 int hasBar, int font, uint8_t aiOffColor, uint8_t aiOnColor, uint8_t color,
                                 uint8_t selectedColor, int aiToggles, int showRank, int showLevel, int showSquad,
                                 const ShellRect *levelRect, const ShellRect *squadRect)
{
    Setup(display, background, backgroundHover, up, upHover, upPressed, thumb, thumbHover, thumbPressed, down,
          downHover, downPressed, rect, inner, upRect, barRect, downRect, hasBar);
    m_font = font;
    m_fontHeight = m_display->FontHeight(font);
    m_aiOffColor = aiOffColor;
    m_aiOnColor = aiOnColor;
    m_color = color;
    m_selectedColor = selectedColor;
    m_aiToggles = aiToggles;
    m_net = net;
    m_showRank = showRank;
    m_showLevel = showLevel;
    m_showSquad = showSquad;
    m_levelRect = *levelRect;
    m_squadRect = *squadRect;
    Offset(&m_levelRect, m_rect.left, m_rect.top);
    Offset(&m_squadRect, m_rect.left, m_rect.top);
}

/* FUNCTION: HGSHELL 0x10089900 / 0x10083981 (the entries kept, as 1.2's lists) */
ShellPlayerList::~ShellPlayerList() {}

/* the entries' numbers freed and taken off the pairs, so that emptying the list frees only the names (1.2 freed the
 * numbers with the names; here they are not ints) */
void ShellPlayerList::FreeEntries()
{
    int more = m_list.First();

    while (more != 0) {
        ShellListPair *pair = static_cast<ShellListPair *>(m_list.Get());

        delete reinterpret_cast<ShellPlayerEntry *>(pair->data);
        pair->data = nullptr;
        more = m_list.Next();
    }
}

/*
 * FUNCTION: HGSHELL 0x100846e5: a click, where the computer players turn over (the list's flag, and its first entry
 * a player or an Internet game of more than 4), selects as a list and turns the computer player clicked on over
 * (nothing selected after, drawn); everything else as a list
 */
int ShellPlayerList::Event(ShellEvent *event)
{
    ShellPlayerEntry *first = EntryData(0);
    int firstIsPlayer = first != nullptr && first->state == 0;
    int handled;

    if (event->type == 8 && (firstIsPlayer != 0 || (m_net->PlayerCount() > 4 && m_net->Slot() == 1)) &&
        m_aiToggles != 0) {
        ShellPlayerEntry *entry;

        handled = ShellListBox::Event(event);
        entry = EntryData(m_selected);
        if (entry != nullptr && entry->state != 0) {
            if (entry->state == 1) {
                entry->state = 2;
                m_selected = -1;
                Draw();
            } else if (entry->state == 2) {
                entry->state = 1;
                m_selected = -1;
                Draw();
            }
        }
    } else {
        handled = ShellListBox::Event(event);
    }
    return handled;
}

/* FUNCTION: HGSHELL 0x10084810: as a list while its first entry is a player (or in an Internet game of more than
 * 4); else the background with "Computer Opponent" in the entries' rectangle (not for the mission types 0xd and 9) */
void ShellPlayerList::Draw()
{
    ShellPlayerEntry *first = EntryData(0);
    int firstIsPlayer = first != nullptr ? first->state == 0 : 0;

    if (firstIsPlayer != 0 || (m_net->PlayerCount() > 4 && m_net->Slot() == 1)) {
        ShellListBox::Draw();
        return;
    }
    int type;

    m_display->DrawResource(m_background, &m_rect);
    type = m_net->Type();
    if (type != 0xd && type != 9) {
        HgString text("Computer Opponent", g_shellLanguage);

        m_display->SetTextColor(m_aiOffColor);
        m_display->DrawTextInRect(&text, &m_inner, m_font);
        m_display->ResetTextColor();
    }
}

/* FUNCTION: HGSHELL 0x1008442a */
void ShellPlayerList::Move(int dx, int dy)
{
    ShellListBox::Move(dx, dy);
    Offset(&m_levelRect, dx, dy);
    Offset(&m_squadRect, dx, dy);
}

/* FUNCTION: HGSHELL 0x1008451c: emptied (the numbers: see FreeEntries), then filled up with computer players (off) to
 * the list's size (their other fields 0; 1.2 left them unset, never read for a computer player) */
void ShellPlayerList::Clear()
{
    FreeEntries();
    ShellPairList::Clear();
    while (m_list.Count() < m_size) {
        ShellPlayerEntry *entry = new ShellPlayerEntry();

        entry->state = 1;
        entry->id = 0;
        AddItem(nullptr, reinterpret_cast<int *>(entry));
    }
}

/* FUNCTION: HGSHELL 0x10083a9f */
int ShellPlayerList::EntryHeight(void *entry, int selected)
{
    (void)entry;
    (void)selected;
    return m_fontHeight;
}

/*
 * FUNCTION: HGSHELL 0x10083ab5: a player: its rank (where asked), its name and " (READY)" while ready, in the
 * selected or the plain colour; its level and squad number in their columns (where asked). A computer player: its
 * "AI Player" text in the off / on colour, unless a modem game holds 2 players or the mission type is 0xd or 9. A
 * rank, level or squad number past its table (the record comes from another machine) shows nothing (1.2 read past
 * the tables).
 */
void ShellPlayerList::DrawEntry(void *entry, const ShellRect *rect, int selected)
{
    ShellListPair *pair = static_cast<ShellListPair *>(entry);
    ShellPlayerEntry *player = reinterpret_cast<ShellPlayerEntry *>(pair->data);
    HgString text;

    switch (player->state) {
    case 0: {
        ShellRect place;

        if (m_showRank != 0 && (uint32_t)player->rank < 23)     /* see the top */
            text = g_netRanks[player->rank] + HgString(' ');
        text += HgString(*static_cast<HgString *>(pair->item));
        if (m_net->ReadyOf(player->id) != 0)
            text += HgString(Text_Lookup(g_shellText, " (READY)"), g_shellLanguage);
        if (selected != 0)
            m_display->SetTextColor(m_selectedColor);
        else
            m_display->SetTextColor(m_color);
        m_display->DrawTextInRect(&text, rect, m_font);
        if (m_showLevel != 0) {
            text = HgString((uint32_t)player->level < 0x1b ? g_netLevelNames[player->level] : "", g_shellLanguage);
            place = ShellRect{m_levelRect.left, rect->top, m_levelRect.right, rect->bottom};
            m_display->DrawTextInRect(&text, &place, m_font);
        }
        if (m_showSquad != 0) {
            HgString none;

            place = ShellRect{m_squadRect.left, rect->top, m_squadRect.right, rect->bottom};
            m_display->DrawTextInRect((uint32_t)player->squad < 19 ? &g_netSquadNumbers[player->squad] : &none,
                                      &place, m_font);
        }
        break;
    }
    case 1:
    case 2: {
        ShellListNode *cursor = m_list.Cursor();
        int modemPair = PlayerCount() == 2 && m_net->Slot() == 2;
        int type;

        m_list.SetCursor(cursor);
        type = m_net->Type();
        if (modemPair == 0 && type != 0xd && type != 9) {
            if (player->state == 1) {
                m_display->SetTextColor(m_aiOffColor);
                m_display->DrawTextInRect(&m_aiOffText, rect, m_font);
            } else {
                m_display->SetTextColor(m_aiOnColor);
                m_display->DrawTextInRect(&m_aiOnText, rect, m_font);
            }
        }
        break;
    }
    default:
        break;
    }
    m_display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x1008407d: the player (its name a copy) before the first computer player, which is taken out
 * (and the list filled up again), or at the end when there is none */
void ShellPlayerList::AddPlayer(HgString name, uint16_t id, int rank, int level, int squad)
{
    ShellPlayerEntry *entry = new ShellPlayerEntry();

    entry->state = 0;
    entry->level = level;
    entry->rank = rank;
    entry->squad = squad;
    entry->id = id;
    if (m_list.First() == 0) {
        AddItem(new HgString(name), reinterpret_cast<int *>(entry));
    } else {
        int index = 0;
        int count = m_list.Count();
        ShellPlayerEntry *at = reinterpret_cast<ShellPlayerEntry *>(static_cast<ShellListPair *>(m_list.Get())->data);

        while (at->state == 0) {
            index++;
            if (index >= count)
                break;
            m_list.Next();
            at = reinterpret_cast<ShellPlayerEntry *>(static_cast<ShellListPair *>(m_list.Get())->data);
        }
        if (at->state == 0) {
            AddItem(new HgString(name), reinterpret_cast<int *>(entry));
        } else {
            InsertItem(new HgString(name), reinterpret_cast<int *>(entry), index);
            RemoveAt(m_list.Count() - 1);
        }
    }
}

/* FUNCTION: HGSHELL 0x1008437a: as slot 0x80 (1.2 made the copy on the heap and never freed it) */
void ShellPlayerList::AddPlayerCopy(HgString name, uint16_t id, int rank, int level, int squad)
{
    AddPlayer(name, id, rank, level, squad);
}

/* FUNCTION: HGSHELL 0x1008447b: an entry taken out and freed, the list filled up again with computer players */
void ShellPlayerList::RemoveAt(int index)
{
    int *data = nullptr;
    HgString *item = static_cast<HgString *>(RemoveItem(index, &data));

    delete item;
    delete reinterpret_cast<ShellPlayerEntry *>(data);
    while (m_list.Count() < m_size) {
        ShellPlayerEntry *entry = new ShellPlayerEntry();

        entry->state = 1;
        entry->id = 0;
        AddItem(nullptr, reinterpret_cast<int *>(entry));
    }
}

/* FUNCTION: HGSHELL 0x10083a41: the players listed (not the computer players) */
int ShellPlayerList::PlayerCount()
{
    int count = 0;
    int more = m_list.First();

    while (more != 0) {
        if (reinterpret_cast<ShellPlayerEntry *>(static_cast<ShellListPair *>(m_list.Get())->data)->state == 0)
            count++;
        more = m_list.Next();
    }
    return count;
}

/* FUNCTION: HGSHELL 0x10084576: the first count computer players on, the others off */
void ShellPlayerList::SetAi(int count)
{
    int more = m_list.First();

    while (more != 0) {
        ShellPlayerEntry *entry =
            reinterpret_cast<ShellPlayerEntry *>(static_cast<ShellListPair *>(m_list.Get())->data);

        if (entry->state == 1 && count > 0) {
            entry->state = 2;
            count--;
        } else if (entry->state == 2) {
            if (count < 1)
                entry->state = 1;
            else
                count--;
        }
        more = m_list.Next();
    }
}

/* FUNCTION: HGSHELL 0x10084608: the computer players on (0 in a modem game of 2 players and for the mission types
 * 0xd and 9) */
int ShellPlayerList::AiCount()
{
    ShellListNode *cursor = m_list.Cursor();
    int modemPair = PlayerCount() == 2 && m_net->Slot() == 2;
    int type;
    int count = 0;

    m_list.SetCursor(cursor);
    type = m_net->Type();
    if (modemPair != 0 || type == 0xd || type == 9)
        return 0;
    for (int more = m_list.First(); more != 0; more = m_list.Next()) {
        if (reinterpret_cast<ShellPlayerEntry *>(static_cast<ShellListPair *>(m_list.Get())->data)->state == 2)
            count++;
    }
    return count;
}

/* ---------------------------------------------------------------- the ready toggle */

/* FUNCTION: HGSHELL 0x100106c3 */
ShellReadyToggle::ShellReadyToggle(ShellDisplay *display, int onPicture, int onHoverPicture, int offPicture,
                                   int offHoverPicture, const ShellRect *rect, ShellNet *net)
    : ShellToggle(display, onPicture, onHoverPicture, offPicture, offHoverPicture, rect), m_net(net)
{
}

/* FUNCTION: HGSHELL 0x10010980 / 0x1001074d */
ShellReadyToggle::~ShellReadyToggle() {}

/* FUNCTION: HGSHELL 0x10010769: on (not ready) and sent (1.2 does not run the toggle's own Enter) */
void ShellReadyToggle::Enter()
{
    SetState(1);
}

/* FUNCTION: HGSHELL 0x10010781: set, this machine's status word sent ("S1": 1, ready, when off), drawn */
void ShellReadyToggle::SetState(int on)
{
    m_on = on;
    m_net->SendStatus(m_on == 0);
    Draw();
}

/* ---------------------------------------------------------------- actions */

/* FUNCTION: HGSHELL 0x1001884e */
CreateSessionAction::CreateSessionAction(ShellNet *net) : m_net(net) {}

/* FUNCTION: HGSHELL 0x10018894 */
void CreateSessionAction::Run()
{
    if (m_enabled != 0)
        m_net->Create(0);
}

/* FUNCTION: HGSHELL 0x100da0fa */
JoinSessionAction::JoinSessionAction(HGApp *app, ShellNet *net, int index, int passwordScreen, int roomScreen)
    : m_app(app), m_net(net), m_passwordScreen(passwordScreen), m_roomScreen(roomScreen), m_index(index)
{
}

/* FUNCTION: HGSHELL 0x100da21b (the group id: see the top) */
void JoinSessionAction::Run()
{
    HgNetSession session = {};     /* read only after a session was copied in (the compiler cannot tell) */
    int16_t karma;
    int count;
    int found;
    int joined = 0;
    int screen = 0;

    if (m_enabled == 0)
        return;
    karma = (int16_t)m_app->Value(m_index);
    count = m_net->SessionCount();
    found = 0;
    for (int i = 0; i < count && found == 0; i++) {
        m_net->Session(i, &session);
        found = session.karma == karma;
    }
    if (found == 0)
        return;
    if ((session.dwUser1 & 0x1000) != 0) {
        screen = m_passwordScreen;
        joined = 1;
    } else {
        ShellPilot *pilot;

        m_net->Close();
        pilot = m_app->Pilot();
        joined = m_net->JoinByKarma(karma);
        if (joined == 0) {
            m_net->JoinLobby();
        } else {
            uint16_t group = 0;
            int faction;

            m_net->CreatePilotPlayer(pilot, 0);
            faction = pilot->Faction();
            for (;;) {      /* until the side's group is known, without a limit (as 1.2) */
                m_net->EnumGroups();
                if (faction == 1 && m_net->GroupByName(&g_joinCncsForces, &group) == 0)
                    continue;
                if (faction != 0)
                    break;
                if (m_net->GroupByName(&g_joinAstForces, &group) != 0)
                    break;
            }
            m_net->JoinGroup(group);
            screen = m_roomScreen;
        }
    }
    m_app->Display()->Present();
    if (joined != 0)
        m_app->Goto(screen);
}

/* FUNCTION: HGSHELL 0x100d3d29 */
JoinChannelAction::JoinChannelAction(HGApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x100d3d78 */
void JoinChannelAction::Run()
{
    ShellNet *net;
    ShellPilot *pilot;
    int karma;

    if (m_enabled == 0)
        return;
    net = m_app->Net();
    pilot = m_app->Pilot();
    karma = m_app->Value(m_index);
    if (karma != 0 && net->JoinByKarma((int16_t)karma) != 0) {
        net->CreatePilotPlayer(pilot, 0);
        return;
    }
    net->JoinLobby();
    net->CreatePilotPlayer(pilot, 0);
}

/* FUNCTION: HGSHELL 0x100d3976 */
NewChannelAction::NewChannelAction(ShellNet *net, HGApp *app, int typeValue, int maxValue, int nameString)
    : m_net(net), m_app(app), m_typeValue(typeValue), m_nameString(nameString), m_maxValue(maxValue)
{
}

/* FUNCTION: HGSHELL 0x100d39e0 (1.2 ignored the create's result, as here) */
void NewChannelAction::Run()
{
    if (m_enabled == 0)
        return;
    m_net->CreateChannel((int16_t)m_app->Value(m_typeValue), (int16_t)m_app->Value(m_maxValue),
                         m_app->String(m_nameString));
    m_net->CreatePilotPlayer(m_app->Pilot(), 1);
}

/* FUNCTION: HGSHELL 0x10019d76 */
LeaveSessionAction::LeaveSessionAction(ShellNet *net) : m_net(net) {}

/* FUNCTION: HGSHELL 0x10019dbc */
void LeaveSessionAction::Run()
{
    if (m_enabled != 0)
        m_net->Close();
}

/* FUNCTION: HGSHELL 0x100198f9 */
EnumSessionsAction::EnumSessionsAction(ShellNet *net, ShellApp *app, int index)
    : m_net(net), m_app(app), m_index(index)
{
}

/* FUNCTION: HGSHELL 0x10019951 */
void EnumSessionsAction::Run()
{
    if (m_enabled != 0)
        m_net->EnumSessions((int16_t)m_app->Value(m_index));
}

/* FUNCTION: HGSHELL 0x100199a2 */
FillSessionsAction::FillSessionsAction(ShellNet *net, ShellPairList *list, uint32_t mask)
    : m_net(net), m_list(list), m_mask(mask)
{
}

/* FUNCTION: HGSHELL 0x100199fa (the karma before is 0 with no selection: see the top) */
void FillSessionsAction::Run()
{
    int16_t before = 0;
    int selected = 0;
    int added;
    int count;
    int index;

    if (m_enabled == 0)
        return;
    index = m_list->Selected();
    if (index != -1) {
        int *data = m_list->DataAt(index);

        if (data == nullptr)
            before = 0;
        else
            before = (int16_t)*data;
    }
    m_list->Clear();
    added = 0;
    count = m_net->SessionCount();
    for (int i = 0; i < count; i++) {
        HgNetSession session;

        m_net->Session(i, &session);
        if ((m_mask & (uint32_t)session.dwUser1) != 0) {
            if (session.karma == before)
                selected = added;
            m_list->AddItem(new HgString(session.sessionName, g_shellLanguage), new int(session.karma));
            added++;
        }
    }
    if (count != 0)
        m_list->Select(selected);
    m_list->Draw();
}

/* FUNCTION: HGSHELL 0x1001a413 */
SelectedKarmaAction::SelectedKarmaAction(ShellApp *app, ShellPairList *list, int index)
    : m_app(app), m_list(list), m_index(index)
{
}

/* FUNCTION: HGSHELL 0x1001a46b */
void SelectedKarmaAction::Run()
{
    int index;

    if (m_enabled == 0)
        return;
    index = m_list->Selected();
    if (index == -1)
        m_app->SetValue(m_index, 0);
    else
        m_app->SetValue(m_index, *m_list->DataAt(index));
}

/* FUNCTION: HGSHELL 0x1001a4f4 */
CurrentKarmaAction::CurrentKarmaAction(ShellNet *net, ShellApp *app, int index)
    : m_app(app), m_net(net), m_index(index)
{
}

/* FUNCTION: HGSHELL 0x1001a54c */
void CurrentKarmaAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_index, m_net->SessionKarma());
}

/* FUNCTION: HGSHELL 0x1001a5a0 */
AppResultAction::AppResultAction(ShellApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x1001a5ef */
void AppResultAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_index, m_app->Net()->Result());
}

/* FUNCTION: HGSHELL 0x100191b0 */
ResultAction::ResultAction(ShellApp *app, ShellNet *net, int index) : m_app(app), m_net(net), m_index(index) {}

/* FUNCTION: HGSHELL 0x10019208 */
void ResultAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_index, m_net->Result());
}

/* FUNCTION: HGSHELL 0x1001a657 */
IfFlagAction::IfFlagAction(ShellApp *app, int index, int flag, ShellAction *action)
    : m_app(app), m_index(index), m_flag(flag), m_action(action)
{
}

/* FUNCTION: HGSHELL 0x1001a714 */
void IfFlagAction::Run()
{
    if (m_enabled != 0 && (m_app->Value(m_index) != 0) == m_flag)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x1001a782 */
IfZeroAction::IfZeroAction(ShellApp *app, int index, ShellAction *action)
    : m_app(app), m_index(index), m_action(action)
{
}

/* FUNCTION: HGSHELL 0x1001a836 */
void IfZeroAction::Run()
{
    if (m_enabled != 0 && m_app->Value(m_index) == 0)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x1001a89a */
IfLostAction::IfLostAction(ShellNet *net, int value, ShellAction *action)
    : m_net(net), m_action(action), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x1001a94e */
void IfLostAction::Run()
{
    if (m_enabled != 0 && m_net->ServerLost() == m_value)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x100d3e35 */
RejoinLobbyAction::RejoinLobbyAction(ShellNet *net, HGApp *app) : m_net(net), m_app(app) {}

/* FUNCTION: HGSHELL 0x100d3e84 */
void RejoinLobbyAction::Run()
{
    if (m_enabled == 0)
        return;
    m_net->JoinLobby();
    m_net->CreatePilotPlayer(m_app->Pilot(), 0);
}

/* FUNCTION: HGSHELL 0x1001b142: nothing destroyed */
GotoByTransportAction::GotoByTransportAction(ShellNet *net, ShellApp *app, int ipx, int internet, int modem,
                                             int serial)
    : m_app(app), m_net(net)
{
    m_screens[0] = ipx;
    m_screens[1] = internet;
    m_screens[2] = modem;
    m_screens[3] = serial;
    for (int i = 0; i < 4; i++)
        m_destroy[i] = 0;
}

/* FUNCTION: HGSHELL 0x1001b1c1 */
GotoByTransportAction::GotoByTransportAction(ShellNet *net, ShellApp *app, int ipx, int ipxDestroy, int internet,
                                             int internetDestroy, int modem, int modemDestroy, int serial,
                                             int serialDestroy)
    : m_app(app), m_net(net)
{
    m_screens[0] = ipx;
    m_screens[1] = internet;
    m_screens[2] = modem;
    m_screens[3] = serial;
    m_destroy[0] = ipxDestroy;
    m_destroy[1] = internetDestroy;
    m_destroy[2] = modemDestroy;
    m_destroy[3] = serialDestroy;
}

/* FUNCTION: HGSHELL 0x1001b258 */
void GotoByTransportAction::Run()
{
    int slot;

    if (m_enabled == 0)
        return;
    slot = m_net->Slot();
    if (slot < 0 || slot > 3)
        return;
    if (m_destroy[slot] != 0)
        m_net->Destroy();
    m_app->Goto(m_screens[slot]);
}

/* FUNCTION: HGSHELL 0x10019fe9 */
GroupPlayersAction::GroupPlayersAction(ShellNet *net, ShellApp *app, int index)
    : m_net(net), m_app(app), m_index(index)
{
}

/* FUNCTION: HGSHELL 0x1001a041 (1.2 also passed "reactionGetGroupPlayers::react()" to an empty logger, 0x1002bcef) */
void GroupPlayersAction::Run()
{
    uint16_t group;

    if (m_enabled == 0)
        return;
    if (m_net->GroupByName(m_app->String(m_index), &group) != 0)
        m_net->EnumGroupPlayers(group);
}

/* FUNCTION: HGSHELL 0x10019f00 */
SessionPlayersAction::SessionPlayersAction(ShellNet *net, ShellApp *app, int index)
    : m_net(net), m_app(app), m_index(index)
{
}

/* FUNCTION: HGSHELL 0x10019f58 (1.2 also passed "reactionGetSessionPlayers::react()" to an empty logger) */
void SessionPlayersAction::Run()
{
    if (m_enabled == 0)
        return;
    if (m_index == -1)
        m_net->EnumPlayers();
    else
        m_net->ListedPlayers((int16_t)m_app->Value(m_index));
}

/* FUNCTION: HGSHELL 0x1001930c */
EnumGroupsAction::EnumGroupsAction(ShellNet *net) : m_net(net) {}

/* FUNCTION: HGSHELL 0x10019352 */
void EnumGroupsAction::Run()
{
    int tries;

    if (m_enabled == 0)
        return;
    tries = 0;
    while (m_net->GroupCount() <= 0 && tries <= 4) {
        m_net->EnumGroups();
        tries++;
    }
}

/* FUNCTION: HGSHELL 0x100225df */
StringFromEditAction::StringFromEditAction(ShellApp *app, ShellEditText *edit, int index)
    : m_edit(edit), m_index(index), m_app(app)
{
}

/* FUNCTION: HGSHELL 0x10022637 */
void StringFromEditAction::Run()
{
    if (m_enabled != 0)
        m_app->SetString(m_index, *m_edit->Text());
}

/* FUNCTION: HGSHELL 0x10017a42 */
EnableIfDataAction::EnableIfDataAction(ShellPairList *list, ShellBoundItem *item) : m_list(list), m_item(item)
{
}

/* FUNCTION: HGSHELL 0x10017b13 */
void EnableIfDataAction::Run()
{
    if (m_enabled == 0)
        return;
    if (m_list->Selected() != -1 && m_list->SelectedData() != nullptr)
        m_item->Enable(-1);
    else
        m_item->Disable(-1);
}

/* FUNCTION: HGSHELL 0x10017c88 */
SelectListAction::SelectListAction(ShellListBox *list, int index) : m_list(list), m_index(index) {}

/* FUNCTION: HGSHELL 0x10017cd7 */
void SelectListAction::Run()
{
    if (m_enabled != 0)
        m_list->Select(m_index);
}

/* FUNCTION: HGSHELL 0x100e948a */
ResetResultsAction::ResetResultsAction(HGApp *app) : m_app(app) {}

/* FUNCTION: HGSHELL 0x100e955c */
void ResetResultsAction::Run()
{
    if (m_enabled != 0)
        m_app->Pilot()->ResetResults();
}

/* FUNCTION: HGSHELL 0x100163d3 */
NothingAction::NothingAction(void *object) : m_object(object) {}

/* FUNCTION: HGSHELL 0x10016419 */
void NothingAction::Run() {}

/* FUNCTION: HGSHELL 0x10106950 */
DeathMovieAction::DeathMovieAction(ShellApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x1010699f (1.2 handed the display the name as a resource record, as MissionMovieAction) */
void DeathMovieAction::Run()
{
    ShellResRecord record;

    if (m_enabled == 0)
        return;
    memset(&record, 0, sizeof(record));
    if (m_app->Value(m_index) == 1)
        strcpy(record.name, "NDEATH");
    else
        strcpy(record.name, "SDEATH");
    m_app->Display()->PlayMovieRecord(&record);
}

/* FUNCTION: HGSHELL 0x10016c95 */
IfNotValueAction::IfNotValueAction(ShellApp *app, int index, int value, ShellAction *action)
    : m_app(app), m_index(index), m_value(value), m_action(action)
{
}

/* FUNCTION: HGSHELL 0x10016d52 */
void IfNotValueAction::Run()
{
    if (m_enabled != 0 && m_app->Value(m_index) != m_value)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x10016db0 */
SetForwardAction::SetForwardAction(ShellProxyItem *item, int forward) : m_item(item), m_forward(forward) {}

/* FUNCTION: HGSHELL 0x10016dff */
void SetForwardAction::Run()
{
    if (m_enabled != 0)
        m_item->SetForward(m_forward);
}

/* FUNCTION: HGSHELL 0x100160cd */
ClockValueAction::ClockValueAction(ShellApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x1001611c */
void ClockValueAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_index, (int)clock());
}

/* FUNCTION: HGSHELL 0x1001bf4f */
ValueFromNumberAction::ValueFromNumberAction(ShellApp *app, int index, ShellNumberSpin *spin)
    : m_app(app), m_index(index), m_spin(spin)
{
}

/* FUNCTION: HGSHELL 0x1001bfa7 */
void ValueFromNumberAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_index, m_spin->Value());
}

/* FUNCTION: HGSHELL 0x100d2c22 */
SetPasswordAction::SetPasswordAction(ShellApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x100d2c71 */
void SetPasswordAction::Run()
{
    if (m_enabled != 0)
        m_app->Net()->SetPassword(m_app->String(m_index));
}

/* FUNCTION: HGSHELL 0x100d2b6f */
SetMissionsLeftAction::SetMissionsLeftAction(ShellApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x100d2bbe */
void SetMissionsLeftAction::Run()
{
    if (m_enabled != 0)
        m_app->Net()->SetMissionsLeft(m_app->Value(m_index));
}

/* FUNCTION: HGSHELL 0x100d37b7 */
CreateGameAction::CreateGameAction(ShellNet *net, HGApp *app, int typeValue, int maxValue, int nameString,
                                   int passwordString)
    : m_net(net), m_app(app), m_typeValue(typeValue), m_nameString(nameString), m_maxValue(maxValue),
      m_passwordString(passwordString)
{
}

/* FUNCTION: HGSHELL 0x100d382a (1.2 ignored the create's result, as here: every path to it left the session
 * before) */
void CreateGameAction::Run()
{
    uint16_t cncsGroup;
    uint16_t astGroup;
    int password;
    int faction;

    if (m_enabled == 0)
        return;
    password = m_passwordString != -1 && m_app->HasString(m_passwordString) != 0;
    m_net->CreateGame((int16_t)m_app->Value(m_typeValue), (int16_t)m_app->Value(m_maxValue),
                      m_app->String(m_nameString), password);
    m_net->CreatePilotPlayer(m_app->Pilot(), 1);
    m_net->CreateGroup(m_app->String(10), &cncsGroup);
    m_net->CreateGroup(m_app->String(9), &astGroup);
    faction = m_app->Pilot()->Faction();
    if (faction == 1)
        m_net->JoinGroup(cncsGroup);
    else if (faction == 0)
        m_net->JoinGroup(astGroup);
}

/* FUNCTION: HGSHELL 0x100d3a70 */
JoinGameAction::JoinGameAction(HGApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x100d3abf (the group id starts at 0: 1.2 left it unset, as JoinSessionAction) */
void JoinGameAction::Run()
{
    ShellNet *net;
    ShellPilot *pilot;

    if (m_enabled == 0)
        return;
    net = m_app->Net();
    pilot = m_app->Pilot();
    if (net->JoinByKarma((int16_t)m_app->Value(m_index)) != 0) {
        uint16_t group = 0;
        int faction;

        net->CreatePilotPlayer(pilot, 0);
        faction = pilot->Faction();
        for (;;) {      /* until the side's group is known, without a limit (as 1.2) */
            net->EnumGroups();
            if (faction == 1 && net->GroupByName(&g_joinCncsForces, &group) == 0)
                continue;
            if (faction != 0)
                break;
            if (net->GroupByName(&g_joinAstForces, &group) != 0)
                break;
        }
        net->JoinGroup(group);
    }
}

/* FUNCTION: HGSHELL 0x100d2dd2 */
SendPasswordAction::SendPasswordAction(ShellNet *net) : m_net(net) {}

/* FUNCTION: HGSHELL 0x100d2e18 */
void SendPasswordAction::Run()
{
    if (m_enabled != 0)
        m_net->SendPassword();
}

/* FUNCTION: HGSHELL 0x100da65f */
RejectedBackAction::RejectedBackAction(ShellNet *net, HGApp *app, int ipx, int internet, int modem, int serial)
    : m_app(app), m_net(net)
{
    m_screens[0] = ipx;
    m_screens[1] = internet;
    m_screens[2] = modem;
    m_screens[3] = serial;
}

/* FUNCTION: HGSHELL 0x100da718 */
void RejectedBackAction::Run()
{
    int slot;

    if (m_enabled == 0 || m_net->Rejected() == 0)
        return;
    m_net->Close();
    m_net->EnumSessions((int16_t)m_app->Value(0xc));
    m_net->JoinLobby();
    m_net->CreatePilotPlayer(m_app->Pilot(), 0);
    slot = m_net->Slot();
    if (slot >= 0 && slot <= 3)
        m_app->Goto(m_screens[slot]);
}

/* FUNCTION: HGSHELL 0x100daa23 */
AcceptedGotoAction::AcceptedGotoAction(ShellNet *net, HGApp *app, int screen)
    : m_app(app), m_net(net), m_screen(screen)
{
}

/* FUNCTION: HGSHELL 0x100dab21 */
void AcceptedGotoAction::Run()
{
    if (m_enabled != 0 && m_net->Accepted() != 0)
        m_app->Goto(m_screen);
}

/* FUNCTION: HGSHELL 0x100d844c */
AiChangedAction::AiChangedAction(ShellNet *net, ShellPlayerList *friends, ShellPlayerList *enemies)
    : m_net(net), m_friends(friends), m_enemies(enemies), m_friendAi(0), m_enemyAi(0)
{
}

/* FUNCTION: HGSHELL 0x100d86e8 */
void AiChangedAction::Run()
{
    int friendAi;
    int enemyAi;

    if (m_enabled == 0)
        return;
    friendAi = m_friends->AiCount();
    enemyAi = m_enemies->AiCount();
    if (friendAi != m_friendAi || enemyAi != m_enemyAi) {
        m_net->SetAi0(friendAi);
        m_net->SetAi1(enemyAi);
        m_friendAi = friendAi;
        m_enemyAi = enemyAi;
        m_net->SendAi();
        m_friends->Draw();
        m_enemies->Draw();
    }
}

/* FUNCTION: HGSHELL 0x100d8910 */
AiFromNetAction::AiFromNetAction(ShellNet *net, ShellPlayerList *friends, ShellPlayerList *enemies)
    : m_net(net), m_friends(friends), m_enemies(enemies)
{
}

/* FUNCTION: HGSHELL 0x100d8968 */
void AiFromNetAction::Run()
{
    int friendAi;
    int enemyAi;

    if (m_enabled == 0)
        return;
    friendAi = m_net->Ai0();
    enemyAi = m_net->Ai1();
    if (friendAi != m_friends->AiCount()) {
        m_friends->SetAi(friendAi);
        m_friends->Draw();
    }
    if (enemyAi != m_enemies->AiCount()) {
        m_enemies->SetAi(enemyAi);
        m_enemies->Draw();
    }
}

/* FUNCTION: HGSHELL 0x100d8b2f */
SkillBitsAction::SkillBitsAction(HGApp *app, ShellNet *net) : m_app(app), m_net(net) {}

/* FUNCTION: HGSHELL 0x100d8b7e */
void SkillBitsAction::Run()
{
    if (m_enabled != 0)
        m_net->SetSkillBits(m_app->Pilot()->SkillBits());
}

/* FUNCTION: HGSHELL 0x100d8bcf */
RejectPlayerAction::RejectPlayerAction(ShellNet *net, ShellPlayerList *list) : m_net(net), m_list(list) {}

/* FUNCTION: HGSHELL 0x100d8c1e (only a player: 1.2 also sent "H4" for a selected computer player, whose id 0 sends
 * to everyone, rejecting every guest) */
void RejectPlayerAction::Run()
{
    ShellPlayerEntry *entry;

    if (m_enabled == 0)
        return;
    entry = reinterpret_cast<ShellPlayerEntry *>(m_list->SelectedData());
    if (entry != nullptr && entry->state == 0)
        m_net->SendReject(entry->id);
}

/* FUNCTION: HGSHELL 0x100d24ff */
LaunchGameAction::LaunchGameAction(ShellNet *net) : m_net(net) {}

/* FUNCTION: HGSHELL 0x100d2545 */
void LaunchGameAction::Run()
{
    if (m_enabled == 0)
        return;
    m_net->SendLaunch();
    m_net->WriteNmsave();
}

/* FUNCTION: HGSHELL 0x100f0690 */
PriorityValueAction::PriorityValueAction(HGApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x100f06df */
void PriorityValueAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_index, m_app->Pilot()->CombatPriority(0));
}

/* FUNCTION: HGSHELL 0x100d2856 */
LaunchEnableAction::LaunchEnableAction(HGApp *app, ShellBoundItem *launch, ShellGearList *gears)
    : m_app(app), m_net(app->Net()), m_launch(launch), m_gears(gears)
{
}

/* FUNCTION: HGSHELL 0x100d28ec */
void LaunchEnableAction::Run()
{
    ShellNetGroup group0;
    ShellNetGroup group1;
    int priority;
    int needed;
    int players;

    if (m_enabled == 0)
        return;
    priority = m_app->Pilot()->CombatPriority(0);
    needed = m_gears->Priority();
    players = m_net->PlayerCount();
    if (priority < needed || players < 2 || m_net->AllReady() == 0) {
        m_launch->Disable(-1);
        return;
    }
    m_net->GroupAt(0, &group0);
    m_net->GroupAt(1, &group1);
    {
        int size0 = m_net->GroupSize(group0.id);
        int size1 = m_net->GroupSize(group1.id);

        if (m_net->Slot() != 1 || players < 5 || m_net->Type() == 0xd)   /* the Internet clause compiled (Q19) */
            m_launch->Enable(-1);
        else if (size0 > 0 && size1 > 0)
            m_launch->Enable(-1);
        else
            m_launch->Disable(-1);
    }
}

/* FUNCTION: HGSHELL 0x100d258e */
SidesChangedAction::SidesChangedAction(ShellPlayerList *friends, ShellPlayerList *enemies, ShellAction *first,
                                       ShellAction *second, ShellAction *third, ShellAction *fourth,
                                       ShellAction *fifth)
    : m_friends(friends), m_enemies(enemies), m_friendsEmpty(1), m_enemiesEmpty(1)
{
    m_actions[0] = first;
    m_actions[1] = second;
    m_actions[2] = third;
    m_actions[3] = fourth;
    m_actions[4] = fifth;
}

/* FUNCTION: HGSHELL 0x100d2752 */
void SidesChangedAction::Run()
{
    int friendsEmpty;
    int enemiesEmpty;

    if (m_enabled == 0)
        return;
    friendsEmpty = m_friends->PlayerCount() == 0;
    enemiesEmpty = m_enemies->PlayerCount() == 0;
    if (friendsEmpty != m_friendsEmpty || enemiesEmpty != m_enemiesEmpty) {
        m_friendsEmpty = friendsEmpty;
        m_enemiesEmpty = enemiesEmpty;
        m_actions[0]->Run();
        for (int i = 1; i < 5; i++) {
            if (m_actions[i] != nullptr)
                m_actions[i]->Run();
        }
    }
}

/* FUNCTION: HGSHELL 0x100d31f7 */
GearFileToNetAction::GearFileToNetAction(ShellNet *net, ShellGearList *gears) : m_net(net), m_gears(gears) {}

/* FUNCTION: HGSHELL 0x100d3246 */
void GearFileToNetAction::Run()
{
    if (m_enabled != 0) {
        HgString file = m_gears->File();

        m_net->SetGearFile(file.ToBytes());
    }
}

/* FUNCTION: HGSHELL 0x100d9a2e */
BriefingTitleAction::BriefingTitleAction(HGApp *app, ShellTextItem *text) : m_app(app), m_text(text) {}

/* FUNCTION: HGSHELL 0x100d9b09 */
void BriefingTitleAction::Run()
{
    if (m_enabled == 0)
        return;
    m_text->SetText(HgString(reinterpret_cast<const char *>(m_app->Briefing()) + 0x1a, g_shellLanguage));
    m_text->Draw();
}

/* FUNCTION: HGSHELL 0x100d8ed7 */
RoomMissionAction::RoomMissionAction(HGApp *app, int seedValue, int typeValue, int priorityValue, int regionValue)
    : m_app(app), m_cncs(g_joinCncsForces), m_ast(g_joinAstForces), m_seedValue(seedValue),
      m_typeValue(typeValue), m_priorityValue(priorityValue), m_regionValue(regionValue)
{
}

/*
 * FUNCTION: HGSHELL 0x100d90eb: with the chosen type (value; -1 none): with a side empty the generator's kind 1
 * (against the computer), else the multiplayer one with this machine's side's squad first; seeded from a value; the
 * mission made into the application's briefing; its unit sides, side values, region, type and scene type kept in the
 * session and the mission sent ("H2"); the region to a value; the scene's first 8 characters kept
 */
void RoomMissionAction::Run()
{
    ShellNetGroup group0;
    ShellNetGroup group1;
    ShellNet *net;
    ShellPilot *pilot;
    ShellRandomMission *mission;
    int type;
    int priority;
    int seed;
    int region = 0;     /* written by Generate */
    int count;

    if (m_enabled == 0)
        return;
    type = m_app->Value(m_typeValue);
    if (type == -1)
        return;
    net = m_app->Net();
    pilot = m_app->Pilot();
    priority = m_app->Value(m_priorityValue);
    net->GroupAt(0, &group0);
    net->GroupAt(1, &group1);
    {
        int size0 = net->GroupSize(group0.id);
        int size1 = net->GroupSize(group1.id);
        int faction = pilot->Faction();

        if (size0 < 1 || size1 < 1)
            mission = new ShellRandomMission(1, type, 0, faction != 1, priority, 0, 0, 0, pilot->Territory(0x22));
        else if (faction == 1)
            mission = new ShellRandomMission(type, 0, 0, 0, m_cncs, m_ast, priority, pilot->Territory(0x22));
        else
            mission = new ShellRandomMission(type, 0, 1, 0, m_ast, m_cncs, priority, pilot->Territory(0x22));
    }
    seed = m_app->Value(m_seedValue);
    mission->Seed(seed);
    mission->Generate(&region, 1, m_app->Briefing());
    count = mission->RawObjectCount();
    net->SetPlayerCount(count);
    for (int i = 0; i < count; i++)
        net->SetPlayerSide(i, (uint8_t)mission->Object(i));
    net->SetSide1055(mission->SideValue0());
    net->SetSide1059(mission->SideValue1());
    net->SetRegion(region);
    net->SetType(type);
    net->SetSceneType(mission->MissionType());
    net->SendMission(type, priority, seed, pilot->Territory(0x22));
    m_app->SetValue(m_regionValue, region);
    net->SetScene(mission->SceneFile()->Left(8));
    delete mission;
}

/* FUNCTION: HGSHELL 0x100daf55 */
MissionTypesAction::MissionTypesAction(HGApp *app, ShellSpin *spin)
    : m_app(app), m_spin(spin), m_ast(HGNET_ID_END), m_cncs(HGNET_ID_END)
{
}

/*
 * FUNCTION: HGSHELL 0x100db123: the sides' groups found once (nothing done until both are); this machine's side's
 * squads (their unit number, decoded and unencoded; 1.2 left out the unencode 0x1011ec41, so each unit got the mission
 * types of the unit before it: fixed) allow Pursue, Rear Area Raid and Rear Area Strike; the spinner
 * emptied and filled with Free for All and the types offered after the last mission's type (Duel also for a combat
 * priority of 0x1a with at most one player a side); the type chosen before chosen again, and when it is gone the new
 * one kept and the mission sent again ("H2"); drawn. 1.2 also made a copy of each name on the heap that it never
 * freed (not kept). Each player's record is decoded into 0x102 bytes (1.2: 0x18, which a 16-byte name's NUL passed).
 */
void MissionTypesAction::Run()
{
    ShellNetPlayer player;
    ShellNet *net;
    ShellPilot *pilot;
    int pursue = 0;
    int raid = 0;
    int strike = 0;
    int cncsCount;
    int astCount;
    int before;
    int duel;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    net = m_app->Net();
    if (m_cncs == HGNET_ID_END) {
        if (net->GroupByName(&g_joinCncsForces, &m_cncs) == 0)
            return;
        if (net->GroupByName(&g_joinAstForces, &m_ast) == 0)
            return;
    }
    cncsCount = net->GroupSize(m_cncs);
    astCount = net->GroupSize(m_ast);
    if (pilot->Faction() == 1) {
        for (int i = 0; i < cncsCount; i++) {
            uint8_t record[0x102];

            net->GroupPlayer(m_cncs, i, &player);
            ShellNet::Decode(&player.name, record);
            ShellNet::Unencode(record);         /* 1.2 compared the +1 byte: fixed, see the top */
            switch (record[4]) {
            case 5:
                raid = 1;
                break;
            case 6:
            case 9:
                raid = 1;
                strike = 1;
                break;
            case 8:
                pursue = 1;
                raid = 1;
                break;
            default:
                break;
            }
        }
    } else {
        for (int i = 0; i < astCount; i++) {
            uint8_t record[0x102];

            net->GroupPlayer(m_ast, i, &player);
            ShellNet::Decode(&player.name, record);
            ShellNet::Unencode(record);         /* 1.2 compared the +1 byte: fixed, see the top */
            if (record[4] > 0xe) {
                if (record[4] < 0x11)
                    raid = 1;
                else if (record[4] == 0x12)
                    strike = 1;
            }
        }
    }
    if (m_spin->Count() == 0)
        before = -1;
    else
        before = m_spin->CurrentData();
    m_spin->Clear();
    m_spin->Add(g_netMissionTypes[0xd], 0xd);
    duel = 0;
    switch (net->LastType()) {
    case 0:
        m_spin->Add(g_netMissionTypes[4], 4);
        m_spin->Add(g_netMissionTypes[1], 1);
        m_spin->Add(g_netMissionTypes[7], 7);
        m_spin->Add(g_netMissionTypes[2], 2);
        if (pursue != 0)
            m_spin->Add(g_netMissionTypes[3], 3);
        if (raid != 0)
            m_spin->Add(g_netMissionTypes[6], 6);
        if (strike != 0)
            m_spin->Add(g_netMissionTypes[8], 8);
        break;
    case 1:
        m_spin->Add(g_netMissionTypes[0], 0);
        m_spin->Add(g_netMissionTypes[3], 3);
        m_spin->Add(g_netMissionTypes[4], 4);
        if (raid != 0)
            m_spin->Add(g_netMissionTypes[6], 6);
        if (strike != 0)
            m_spin->Add(g_netMissionTypes[8], 8);
        duel = 1;
        break;
    case 2:
        m_spin->Add(g_netMissionTypes[1], 1);
        m_spin->Add(g_netMissionTypes[7], 7);
        if (pursue != 0)
            m_spin->Add(g_netMissionTypes[3], 3);
        if (raid != 0)
            m_spin->Add(g_netMissionTypes[6], 6);
        if (strike != 0)
            m_spin->Add(g_netMissionTypes[8], 8);
        duel = 1;
        break;
    case 3:
        m_spin->Add(g_netMissionTypes[0], 0);
        m_spin->Add(g_netMissionTypes[4], 4);
        m_spin->Add(g_netMissionTypes[5], 5);
        m_spin->Add(g_netMissionTypes[6], 6);
        m_spin->Add(g_netMissionTypes[8], 8);
        m_spin->Add(g_netMissionTypes[1], 1);
        if (pursue != 0)
            m_spin->Add(g_netMissionTypes[3], 3);
        break;
    case 4:
        m_spin->Add(g_netMissionTypes[0], 0);
        m_spin->Add(g_netMissionTypes[1], 1);
        m_spin->Add(g_netMissionTypes[2], 2);
        m_spin->Add(g_netMissionTypes[7], 7);
        if (pursue != 0)
            m_spin->Add(g_netMissionTypes[3], 3);
        if (raid != 0)
            m_spin->Add(g_netMissionTypes[6], 6);
        if (strike != 0)
            m_spin->Add(g_netMissionTypes[8], 8);
        break;
    case 7:
        m_spin->Add(g_netMissionTypes[0], 0);
        m_spin->Add(g_netMissionTypes[4], 4);
        m_spin->Add(g_netMissionTypes[1], 1);
        m_spin->Add(g_netMissionTypes[5], 5);
        if (pursue != 0)
            m_spin->Add(g_netMissionTypes[3], 3);
        if (raid != 0)
            m_spin->Add(g_netMissionTypes[6], 6);
        if (strike != 0)
            m_spin->Add(g_netMissionTypes[8], 8);
        duel = 1;
        break;
    case 9:
        m_spin->Add(g_netMissionTypes[0], 0);
        m_spin->Add(g_netMissionTypes[1], 1);
        m_spin->Add(g_netMissionTypes[4], 4);
        m_spin->Add(g_netMissionTypes[5], 5);
        m_spin->Add(g_netMissionTypes[9], 9);
        if (pursue != 0)
            m_spin->Add(g_netMissionTypes[3], 3);
        if (raid != 0)
            m_spin->Add(g_netMissionTypes[6], 6);
        if (strike != 0)
            m_spin->Add(g_netMissionTypes[8], 8);
        break;
    case 5:
    case 6:
    case 8:
    case -1:
    case 0xd:
        m_spin->Add(g_netMissionTypes[2], 2);
        m_spin->Add(g_netMissionTypes[7], 7);
        if (pursue != 0)
            m_spin->Add(g_netMissionTypes[3], 3);
        if (raid != 0)
            m_spin->Add(g_netMissionTypes[6], 6);
        if (strike != 0)
            m_spin->Add(g_netMissionTypes[8], 8);
        break;
    default:            /* 0xa .. 0xc and the others: nothing more */
        break;
    }
    if (duel != 0 && pilot->CombatPriority(0) == 0x1a && cncsCount < 2 && astCount < 2)
        m_spin->Add(g_netMissionTypes[9], 9);
    if (before != -1) {
        int now;

        m_spin->SelectData(before);
        now = m_spin->CurrentData();
        if (now != before) {
            net->SetType(now);
            net->ResendMission(1);
        }
    }
    m_spin->Draw();
}

/* FUNCTION: HGSHELL 0x100d498f */
HostSideAction::HostSideAction(HGApp *app, int stringIndex, ShellPlayerList *list)
    : m_app(app), m_list(list), m_stringIndex(stringIndex)
{
}

/*
 * FUNCTION: HGSHELL 0x100d49e7: the side's group (listed again at most 10 times until known); the list emptied (its
 * computer players kept on as many as before) and filled with the group's players (their decoded records; a record
 * not decoded yet is decoded here, as 1.2 without its unencoding), the player selected before selected again; one
 * not listed before gets the mission and the AI again ("H2", "H3"). Records go through 0x102 bytes (1.2: 0x18, so a
 * 16-byte name had no end; see the top). A session holds at most 8 players, so the 22 ids of 1.2 suffice.
 */
void HostSideAction::Run()
{
    ShellNetPlayer player;
    ShellNet *net = m_app->Net();
    uint16_t group;
    uint16_t selectedId;
    uint16_t ids[22];
    int tries;
    int found;
    int select;
    int count;
    int ai;
    int members;
    int added;

    if (m_enabled == 0)
        return;
    tries = 0;
    for (;;) {
        found = net->GroupByName(m_app->String(m_stringIndex), &group);
        if (found != 0 || tries >= 10)
            break;
        net->EnumGroups();
        tries++;
    }
    if (found == 0)
        return;
    if (m_list->Selected() == -1) {
        selectedId = HGNET_ID_END;
    } else {
        ShellPlayerEntry *entry = reinterpret_cast<ShellPlayerEntry *>(m_list->DataAt(m_list->Selected()));

        selectedId = entry != nullptr ? entry->id : (uint16_t)HGNET_ID_END;
    }
    select = -1;
    count = m_list->Count();
    for (int i = 0; i < count; i++) {
        ShellPlayerEntry *entry = reinterpret_cast<ShellPlayerEntry *>(m_list->DataAt(i));

        if (entry == nullptr)
            count = i;
        else
            ids[i] = entry->id;
    }
    ai = m_list->AiCount();
    m_list->Clear();
    m_list->SetAi(ai);
    added = 0;
    members = net->GroupSize(group);
    for (int i = 0; i < members; i++) {
        uint8_t record[0x102] = {};

        net->GroupPlayer(group, i, &player);
        if (player.decoded != nullptr)
            memcpy(record, player.decoded, 0x18);
        else
            ShellNet::Decode(&player.name, record);
        m_list->AddPlayer(HgString(reinterpret_cast<const char *>(record + 8), g_shellLanguage), player.id, record[5],
                          record[6], record[4]);
        if (selectedId == player.id)
            select = i;
        if (added == 0) {
            int j;

            for (j = 0; j < count && ids[j] != player.id; j++)
                ;
            if (j == count)
                added = 1;
        }
    }
    if (added != 0) {
        net->ResendMission(1);
        net->SendAi();
    }
    m_list->Select(select);
    m_list->Draw();
}

/* FUNCTION: HGSHELL 0x100d46fb */
GuestSideAction::GuestSideAction(HGApp *app, int stringIndex, ShellPlayerList *list)
    : m_app(app), m_list(list), m_stringIndex(stringIndex)
{
}

/* FUNCTION: HGSHELL 0x100d4753: as the host's (0x100d49e7) without the selection and the resends */
void GuestSideAction::Run()
{
    ShellNetPlayer player;
    ShellNet *net = m_app->Net();
    uint16_t group;
    int tries;
    int found;
    int ai;
    int members;

    if (m_enabled == 0)
        return;
    tries = 0;
    for (;;) {
        found = net->GroupByName(m_app->String(m_stringIndex), &group);
        if (found != 0 || tries >= 10)
            break;
        net->EnumGroups();
        tries++;
    }
    if (found == 0)
        return;
    ai = m_list->AiCount();
    m_list->Clear();
    m_list->SetAi(ai);
    members = net->GroupSize(group);
    for (int i = 0; i < members; i++) {
        uint8_t record[0x102] = {};

        net->GroupPlayer(group, i, &player);
        if (player.decoded != nullptr)
            memcpy(record, player.decoded, 0x18);
        else
            ShellNet::Decode(&player.name, record);
        m_list->AddPlayer(HgString(reinterpret_cast<const char *>(record + 8), g_shellLanguage), player.id, record[5],
                          record[6], record[4]);
    }
    m_list->Draw();
}

/* FUNCTION: HGSHELL 0x100d8c79 */
RejectedClickAction::RejectedClickAction(HGApp *app, ShellNet *net, ShellItem *item, int index)
    : m_app(app), m_net(net), m_item(item), m_index(index)
{
}

/* FUNCTION: HGSHELL 0x100d8cda (the click's data 0: 1.2 left it unset; a button does not read it) */
void RejectedClickAction::Run()
{
    ShellEvent event;

    if (m_enabled == 0 || m_net->Rejected() == 0)
        return;
    m_app->SetValue(m_index, 1);
    event.type = 8;
    event.data = 0;
    m_item->Event(&event);
}

/* FUNCTION: HGSHELL 0x100d32e9 */
BecameHostAction::BecameHostAction(HGApp *app, ShellNet *net, int screen) : m_app(app), m_net(net), m_screen(screen)
{
}

/* FUNCTION: HGSHELL 0x100d3341 */
void BecameHostAction::Run()
{
    if (m_enabled == 0 || m_net->BecameHost() == 0)
        return;
    m_net->ClearBecameHost();
    m_app->Goto(m_screen);
}

/* FUNCTION: HGSHELL 0x100dea5a */
IfSimSeenAction::IfSimSeenAction(ShellNet *net, ShellAction *action) : m_net(net), m_action(action) {}

/* FUNCTION: HGSHELL 0x100deb05 */
void IfSimSeenAction::Run()
{
    if (m_enabled != 0 && m_net->SimSeen() != 0)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x100d3682 */
RoomBackAction::RoomBackAction(ShellNet *net, HGApp *app, int index, int popup, int internet, int ipx)
    : m_app(app), m_net(net), m_index(index), m_popup(popup), m_internet(internet), m_ipx(ipx)
{
}

/* FUNCTION: HGSHELL 0x100d36f5 */
void RoomBackAction::Run()
{
    int back;

    if (m_enabled == 0)
        return;
    back = m_net->Slot() == 0 ? m_ipx : m_internet;
    if (m_app->Value(m_index) == 0) {
        m_app->Goto(back);
    } else {
        m_app->SetValue(2, back);
        m_app->Goto(m_popup);
    }
}

/* FUNCTION: HGSHELL 0x100d9c4c */
RoomBriefingAction::RoomBriefingAction(HGApp *app, ShellTextItem *type, ShellTextItem *title)
    : m_app(app), m_type(type), m_title(title)
{
}

/* FUNCTION: HGSHELL 0x100d9d30: with a type item and a scene type: the session's briefing's title and the scene
 * type's name, each set and drawn when it is not the one shown last (two strings of the function, 0x10253e68 /
 * 0x10253c20) */
void RoomBriefingAction::Run()
{
    static HgString lastType;      /* 0x10253c20 */
    static HgString lastTitle;     /* 0x10253e68 */
    ShellNet *net;
    uint8_t *briefing;
    int type;

    if (m_enabled == 0)
        return;
    net = m_app->Net();
    briefing = net->Briefing();
    type = net->SceneType();
    if (m_type != nullptr && type != -1) {
        HgString title(reinterpret_cast<const char *>(briefing) + 0x1a, g_shellLanguage);

        if (lastTitle.Differs(title) != 0) {
            lastTitle = title;
            m_title->SetText(lastTitle);
            m_title->Draw();
        }
        if (lastType.Differs(g_netMissionTypes[type]) != 0) {
            lastType = g_netMissionTypes[type];
            m_type->SetText(g_netMissionTypes[type]);
            m_type->Draw();
        }
    }
}

/* FUNCTION: HGSHELL 0x10108f04 */
IfGearAboveAction::IfGearAboveAction(ShellGearList *gears, ShellAction *action, int above)
    : m_gears(gears), m_action(action), m_above(above)
{
}

/* FUNCTION: HGSHELL 0x10108fb8 */
void IfGearAboveAction::Run()
{
    if (m_enabled != 0 && m_gears->AboveLimit() == m_above)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x100f2458 */
BlinkGearAction::BlinkGearAction(ShellGearView *view) : m_view(view) {}

/* FUNCTION: HGSHELL 0x100f249e */
void BlinkGearAction::Run()
{
    if (m_enabled != 0)
        m_view->ToggleBlink();
}

/* ---------------------------------------------------------------- the after-action screen 0x27 */

/* FUNCTION: HGSHELL 0x1000c7bf: the scrolling list's fields (0x10001970), the font, its height, the colours; drawn */
ShellReportList::ShellReportList(ShellDisplay *display, int background, int backgroundHover, int up, int upHover,
                                 int upPressed, int thumb, int thumbHover, int thumbPressed, int down, int downHover,
                                 int downPressed, const ShellRect *rect, const ShellRect *inner,
                                 const ShellRect *upRect, const ShellRect *barRect, const ShellRect *downRect,
                                 int hasBar, int font, uint8_t color)
{
    Setup(display, background, backgroundHover, up, upHover, upPressed, thumb, thumbHover, thumbPressed, down,
          downHover, downPressed, rect, inner, upRect, barRect, downRect, hasBar);
    m_font = font;
    m_color = color;
    m_selectedColor = color;
    m_fontHeight = m_display->FontHeight(m_font);
    m_drawn = 1;
}

/* FUNCTION: HGSHELL 0x1000cb60 (0x1000c98c; the texts freed: see the class) */
ShellReportList::~ShellReportList()
{
    FreeTexts();
}

/* the texts (1.2 kept them: see the class) */
void ShellReportList::FreeTexts()
{
    if (m_list.First() != 0) {
        do {
            delete static_cast<HgString *>(m_list.Get());
        } while (m_list.Next() != 0);
    }
}

/* FUNCTION: HGSHELL 0x1000ca72 */
void ShellReportList::Draw()
{
    if (m_drawn != 0)
        ShellListBox::Draw();
}

/* the base's 0x100022d9 with the texts freed (see the class) */
void ShellReportList::Clear()
{
    FreeTexts();
    ShellListBox::Clear();
}

/* FUNCTION: HGSHELL 0x1000c9d5: the text's height wrapped in the entries' width */
int ShellReportList::EntryHeight(void *entry, int selected)
{
    (void)selected;
    return m_display->TextHeight(m_font, static_cast<HgString *>(entry), m_inner.right - m_inner.left + 1);
}

/* FUNCTION: HGSHELL 0x1000ca0b: the text wrapped in the rectangle, in the selected colour when selected */
void ShellReportList::DrawEntry(void *entry, const ShellRect *rect, int selected)
{
    m_display->SetTextColor(selected == 0 ? m_color : m_selectedColor);
    m_display->DrawTextInRect(static_cast<HgString *>(entry), rect, m_font);
    m_display->ResetTextColor();
}

/* 1 when the chosen pilot is CNCS (faction 1); 0 without a chosen pilot (1.2 read through null) */
static int PilotCncs(HGApp *app)
{
    return app->Pilot() != nullptr && app->Pilot()->Faction() == 1;
}

/* FUNCTION: HGSHELL 0x101067e0 */
KilledValueAction::KilledValueAction(HGApp *app, int index, ShellObjectiveList *list)
    : m_app(app), m_index(index), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x10106838 (without a chosen pilot 0: 1.2 read through null) */
void KilledValueAction::Run()
{
    ShellPilot *pilot;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot != nullptr && pilot->Field(0xb) != 0xd && m_list->MissionTotal() < -199)
        m_app->SetValue(m_index, 1);
    else
        m_app->SetValue(m_index, 0);
}

/* FUNCTION: HGSHELL 0x101068c0 */
DeleteChosenPilotAction::DeleteChosenPilotAction(HGApp *app) : m_app(app) {}

/* FUNCTION: HGSHELL 0x10106906 */
void DeleteChosenPilotAction::Run()
{
    if (m_enabled != 0)
        m_app->DeletePilot(m_app->Pilot());
}

/* FUNCTION: HGSHELL 0x10106a19 */
FactionValueAction::FactionValueAction(HGApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x10106a68 (without a chosen pilot nothing: 1.2 read through null) */
void FactionValueAction::Run()
{
    if (m_enabled != 0 && m_app->Pilot() != nullptr)
        m_app->SetValue(m_index, m_app->Pilot()->Faction());
}

/* FUNCTION: HGSHELL 0x100de915 */
RenamePilotAction::RenamePilotAction(HGApp *app, ShellNet *net) : m_app(app), m_net(net) {}

/* FUNCTION: HGSHELL 0x100de964 (dpSetPlayerName through ShellNet::RenamePilot; without a chosen pilot nothing: 1.2
 * read through null) */
void RenamePilotAction::Run()
{
    if (m_enabled != 0 && m_app->Pilot() != nullptr)
        m_net->RenamePilot(m_app->Pilot());
}

/* FUNCTION: HGSHELL 0x100d33a6 */
ContinueAction::ContinueAction(HGApp *app, ShellNet *net, int lobbyIpx, int lobbyInternet, int lobbyModem,
                               int lobbySerial, int hostIpx, int hostInternet, int hostModem, int hostSerial,
                               int guestIpx, int guestInternet, int guestModem, int guestSerial)
    : m_app(app), m_net(net)
{
    m_lobby[0] = lobbyIpx;
    m_lobby[1] = lobbyInternet;
    m_lobby[2] = lobbyModem;
    m_lobby[3] = lobbySerial;
    m_host[0] = hostIpx;
    m_host[1] = hostInternet;
    m_host[2] = hostModem;
    m_host[3] = hostSerial;
    m_guest[0] = guestIpx;
    m_guest[1] = guestInternet;
    m_guest[2] = guestModem;
    m_guest[3] = guestSerial;
}

/*
 * FUNCTION: HGSHELL 0x100d3461: the picture presented; with no mission left (+0x1051) the game left (slot 0x0c),
 * the sessions listed (type 0x44e), the lobby joined, this machine's player made from the chosen pilot (not the
 * room's host) and the lobby screen of the transport (modem / serial: the session destroyed first); else the room's
 * host's or a guest's screen of the transport. A transport slot outside 0 .. 3 goes nowhere (1.2 went to an unset
 * screen in the second case).
 */
void ContinueAction::Run()
{
    int slot;

    if (m_enabled == 0)
        return;
    m_app->Display()->Present();
    if (m_net->MissionsLeft() == 0) {
        m_net->Close();
        m_net->EnumSessions(0x44e);
        m_net->JoinLobby();
        m_net->CreatePilotPlayer(m_app->Pilot(), 0);
        switch (m_net->Slot()) {
        case 0:
            m_app->Goto(m_lobby[0]);
            break;
        case 1:
            m_app->Goto(m_lobby[1]);
            break;
        case 2:
            m_net->Destroy();
            m_app->Goto(m_lobby[2]);
            break;
        case 3:
            m_net->Destroy();
            m_app->Goto(m_lobby[3]);
            break;
        }
    } else {
        int host = m_net->IsRoomHost();

        slot = m_net->Slot();
        if (slot >= 0 && slot <= 3)
            m_app->Goto(host == 0 ? m_guest[slot] : m_host[slot]);
    }
}

/* FUNCTION: HGSHELL 0x100d2e56 */
NetStatsAction::NetStatsAction(HGApp *app, ShellNet *net) : m_net(net), m_app(app) {}

/* FUNCTION: HGSHELL 0x100d2ea5 (hgmsn.cfg's and HGCAR.CFG's records: 1.2 copied them to the stack first) */
void NetStatsAction::Run()
{
    if (m_enabled != 0)
        m_net->SetStats(PilotCncs(m_app), m_app->Missions(), m_app->Career());
}

/* FUNCTION: HGSHELL 0x100de6e2 */
SetReportListAction::SetReportListAction(ShellNet *net, ShellListBox *list) : m_net(net), m_list(list) {}

/* FUNCTION: HGSHELL 0x100de731 */
void SetReportListAction::Run()
{
    if (m_enabled != 0)
        m_net->SetReport(m_list);
}

/* FUNCTION: HGSHELL 0x100de80a */
IfAllReportedAction::IfAllReportedAction(ShellNet *net, int value, ShellAction *action)
    : m_net(net), m_action(action), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x100de8be */
void IfAllReportedAction::Run()
{
    if (m_enabled != 0 && m_net->AllReported() == m_value)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x100d3051 */
NetResultsAction::NetResultsAction(HGApp *app, ShellNet *net, ShellButton *next, ShellReportList *list)
    : m_net(net), m_app(app), m_next(next), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x100d30b2 (hgmsn.cfg's record changed in a copy, then given back: 0x1012e519 / 0x1012e540) */
void NetResultsAction::Run()
{
    uint8_t *missions;

    if (m_enabled == 0 || m_net->AllReported() == 0)
        return;
    missions = new uint8_t[CFG_MISSIONS_SIZE];
    memcpy(missions, m_app->Missions(), CFG_MISSIONS_SIZE);
    m_net->ApplyResults(PilotCncs(m_app), missions);
    m_app->SetMissions(missions);
    delete[] missions;
    m_net->SendResult();
    m_net->SetReport(nullptr);
    m_next->Enable(-1);
    m_next->Draw();
    m_list->Clear();
    m_list->Draw();
    m_list->SetDrawn(0);
}

/* FUNCTION: HGSHELL 0x100d2f4b */
SendReportAction::SendReportAction(HGApp *app, ShellNet *net) : m_net(net), m_app(app) {}

/* FUNCTION: HGSHELL 0x100d2f9a: hgmsn.cfg's outcome (+0x10) 2 is this side's win */
void SendReportAction::Run()
{
    uint32_t outcome;
    int won;

    if (m_enabled == 0)
        return;
    memcpy(&outcome, m_app->Missions() + 0x10, 4);
    won = outcome == 2;
    if (PilotCncs(m_app) != 0)
        m_net->SendReport(won, 0);
    else
        m_net->SendReport(0, won);
}

/* ---------------------------------------------------------------- screens */

/*
 * FUNCTION: HGSHELL 0x1014a59f: screen 0x15, the transport: B21UNDER in B21MPLOC's rectangle; the list of the
 * visible transports the session holds (IPX 0x3a, Internet 0x32, modem 0x17, null modem 0x1c as the numbers; the
 * helpers report only IPX), the first selected; Accept puts the chosen number in value 0xb, value 1 to 1, and goes
 * there; Cancel to screen 1. On entering: the pilot's results reset, value 0x25 (clear the chat) to 1.
 */
void HGApp::BuildTransportScreen()
{
    PopupScreen *screen;
    ShellTextList *list;
    ShellButton *button;
    ShellRect rect, inner, up, down, window;

    rect = Shell_PictureRect(0x2a2);
    screen = new PopupScreen(this, &rect, 0x2a1, -1, 3, 2);
    m_screens[0x15] = screen;

    rect = Shell_PictureRect(0x2a3);
    inner = Shell_PictureRect(0x2ab);
    up = Shell_PictureRect(0x2a4);
    down = Shell_PictureRect(0x2a7);
    window = Shell_PictureRect(0x2aa);
    list = new ShellTextList(m_display, 0x2a3, 0x2a3, 0x2a4, 0x2a5, 0x2a6, 0x2a7, 0x2a8, 0x2a9, &rect, &inner, &up,
                             &down, 9, 0xfe, &window);
    for (int i = 0; i < 4; i++) {
        const ShellNetTransport *transport = m_net->Transport(i);

        if (transport != nullptr && (transport->info.capabilities & HGNET_TRANSPORT_VISIBLE) != 0) {
            int *screenNumber = new int;

            switch (i) {
            case 0:
                *screenNumber = 0x3a;
                break;
            case 1:
                *screenNumber = 0x32;
                break;
            case 2:
                *screenNumber = 0x17;
                break;
            case 3:
                *screenNumber = 0x1c;
                break;
            }
            list->AddItem(new HgString(transport->info.name, g_shellLanguage), screenNumber);
        }
    }
    list->Select(0);
    screen->SetItem(0, list);

    rect = Shell_PictureRect(0x2ad);
    button = new ShellButton(3, &rect, m_display, 0x2ac, 0x2ad, 0x2ae, 0x2af, 1);     /* accept */
    button->SetBinding(0, 8, new ValueFromListAction(this, list, 0xb), 0);
    button->SetBinding(1, 8, new SetValueAction(this, 1, 1), 0);
    button->SetBinding(2, 8, new GotoValueAction(this, 0xb), 0);
    screen->SetItem(1, button);

    rect = Shell_PictureRect(0x2b1);
    button = new ShellButton(1, &rect, m_display, 0x2b0, 0x2b1, 0x2b2, 0x2b3, 1);     /* cancel */
    button->SetBinding(0, 8, new GotoScreenAction(this, 1), 0);
    screen->SetItem(2, button);

    screen->SetBinding(0, 0, new ResetResultsAction(this), 0);
    screen->SetBinding(1, 0, new SetValueAction(this, 0x25, 1), 0);
}

/* FUNCTION: HGSHELL 0x1016a747: screen 0x46, B70UNDER in B70_LOC_'s rectangle ("you are now the host": the text is
 * the picture's): Continue goes to the host's room 0x2e */
void HGApp::BuildNewHostScreen()
{
    PopupScreen *screen;
    ShellButton *button;
    ShellRect rect;

    rect = Shell_PictureRect(0x67a);
    screen = new PopupScreen(this, &rect, 0x679, -1, 1, 0);
    m_screens[0x46] = screen;

    rect = Shell_PictureRect(0x67c);
    button = new ShellButton(1, &rect, m_display, 0x67b, 0x67c, 0x67d, 0x67e, 1);
    button->SetBinding(0, 8, new GotoScreenAction(this, 0x2e), 0);
    screen->SetItem(0, button);
}

/* FUNCTION: HGSHELL 0x1016aebf: screen 0x4a, B74UNDER in B74_LOC_'s rectangle: string 0x13 centred over B74_TEXT;
 * Continue goes to the screen in value 2 */
void HGApp::BuildNetMessageScreen()
{
    PopupScreen *screen;
    ShellTextItem *text;
    ShellButton *button;
    ShellRect rect;
    ShellRect textRect;

    rect = Shell_PictureRect(0x694);
    screen = new PopupScreen(this, &rect, 0x693, -1, 2, 1);
    m_screens[0x4a] = screen;

    rect = Shell_PictureRect(0x695);
    textRect = Shell_PictureRect(0x696);
    text = new ShellTextItem(m_display, 0x695, &rect, &textRect, 9, 0xfe);
    text->SetCentered(1);
    screen->SetItem(0, text);

    rect = Shell_PictureRect(0x698);
    button = new ShellButton(1, &rect, m_display, 0x697, 0x698, 0x699, 0x69a, 1);
    button->SetBinding(0, 8, new GotoValueAction(this, 2), 0);
    screen->SetItem(1, button);

    screen->SetBinding(0, 0, new TextFromStringAction(text, this, 0x13), 0);
}

/* FUNCTION: HGSHELL 0x1016b0fa: screen 0x4b, killed in battle: the faction's death movie (value 0x26), the session
 * left and destroyed, then screen 1 */
void HGApp::BuildKilledScreen()
{
    ActionScreen *screen;

    screen = new ActionScreen(this, 4);
    m_screens[0x4b] = screen;
    screen->SetAction(0, new DeathMovieAction(this, 0x26));
    screen->SetAction(1, new LeaveSessionAction(m_net));
    screen->SetAction(2, new EndSessionAction(m_net));
    screen->SetAction(3, new GotoScreenAction(this, 1));
}

/*
 * FUNCTION: HGSHELL 0x1015e872: screen 0x3a, the LAN connect: the session made on IPX, its result in value 8; on 0
 * the sessions listed (type value 0xc), the lobby joined or made with this machine's player, then the lobby 0x24;
 * else the session destroyed and "Unable to connect to the network." shown by 0x4a, which goes back to screen 1
 */
void HGApp::BuildLanConnectScreen()
{
    ActionScreen *screen;

    screen = new ActionScreen(this, 9);
    m_screens[0x3a] = screen;
    screen->SetAction(0, new CreateSessionAction(m_net));
    screen->SetAction(1, new AppResultAction(this, 8));
    screen->SetAction(2, new IfFlagAction(this, 8, 0, new EnumSessionsAction(m_net, this, 0xc)));
    screen->SetAction(3, new IfFlagAction(this, 8, 0, new RejoinLobbyAction(m_net, this)));
    screen->SetAction(4, new IfFlagAction(this, 8, 0, new GotoScreenAction(this, 0x24)));
    screen->SetAction(5, new IfFlagAction(this, 8, 1, new EndSessionAction(m_net)));
    screen->SetAction(6, new IfFlagAction(this, 8, 1, new SetStringAction(this, 0x13, g_textUnableToConnectToTheNetwork)));
    screen->SetAction(7, new IfFlagAction(this, 8, 1, new SetValueAction(this, 2, 1)));
    screen->SetAction(8, new IfFlagAction(this, 8, 1, new GotoScreenAction(this, 0x4a)));
}

/*
 * FUNCTION: HGSHELL 0x1015118b: screen 0x24, the LAN lobby (B36UNDER): Create (the new game 0x31), the selected
 * session's players, the sessions (games: kind 8; selecting one asks for its players), Channel (the current
 * session's karma to value 0xd, the session left, value 1 to 0x24, the channels 0x3c), Barracks (value 1 to 0x24,
 * screen 3), Build (value 1 to 0x24, value 5 to 1, string 6 the pilot's gear file, the gear editor 7), Join (the
 * selected session's karma to value 0xd, then joined: the password screen 0x45 or the guest's room 0x2f), Abort
 * (the session left and destroyed, screen 1), the chat line (the focus; team lines by values 0x24 / 0x27, up to 40
 * bytes) and a timer item that lists the sessions again every 5 s. On entering: value 0 to 0x27, the chat emptied
 * when value 0x25 is 1, value 0x25 to 1, the sessions shown and listed again, value 0x24 to 0, the pilot's results
 * reset. Up / Down scroll the sessions; Join is enabled while a session is selected.
 */
void HGApp::BuildLanLobbyScreen()
{
    ItemScreen *screen;
    ShellButton *create;
    ShellButton *button;
    ShellButton *join;
    ShellLineList *players;
    ShellSessionList *sessions;
    ShellChatLine *chat;
    ShellBoundItem *timer;
    ShellRect none = {0, 0, 0, 0};      /* 0x10003a20 */
    ShellRect rect, inner, up, bar, down, window;

    screen = new ItemScreen(this, 0x349, -1, 10, 10);
    m_screens[0x24] = screen;

    rect = Shell_PictureRect(0x357);
    create = new ShellButton(1, &rect, m_display, 0x356, 0x357, 0x358, 0x359, 1);
    create->SetBinding(0, 8, new GotoScreenAction(this, 0x31), 0);
    screen->SetItem(0, create);

    rect = Shell_PictureRect(0x354);
    inner = Shell_PictureRect(0x355);
    players = new ShellLineList(m_display, 0x354, 0x354, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner, &none,
                                &none, &none, 0, 9, 0xfe);
    screen->SetItem(1, players);

    rect = Shell_PictureRect(0x34a);
    inner = Shell_PictureRect(0x353);
    up = Shell_PictureRect(0x34b);
    bar = Shell_PictureRect(0x352);
    down = Shell_PictureRect(0x34f);
    sessions = new ShellSessionList(m_display, 0x34a, 0x34a, 0x34b, 0x34c, 0x34c, 0x34e, 0x34e, 0x34e, 0x34f, 0x350,
                                    0x350, &rect, &inner, &up, &bar, &down, 4, 9, 0xfe, 7, 1, m_net, players, create,
                                    1);
    screen->SetItem(2, sessions);

    rect = Shell_PictureRect(0x35f);
    button = new ShellButton(4, &rect, m_display, 0x35e, 0x35f, 0x360, 0x361, 1);      /* channel */
    button->SetBinding(0, 8, new CurrentKarmaAction(m_net, this, 0xd), 0);
    button->SetBinding(1, 8, new LeaveSessionAction(m_net), 0);
    button->SetBinding(2, 8, new SetValueAction(this, 1, 0x24), 0);
    button->SetBinding(3, 8, new GotoScreenAction(this, 0x3c), 0);
    screen->SetItem(3, button);

    rect = Shell_PictureRect(0x363);
    button = new ShellButton(2, &rect, m_display, 0x362, 0x363, 0x364, 0x365, 1);      /* barracks */
    button->SetBinding(0, 8, new SetValueAction(this, 1, 0x24), 0);
    button->SetBinding(1, 8, new GotoScreenAction(this, 3), 0);
    screen->SetItem(4, button);

    rect = Shell_PictureRect(0x367);
    button = new ShellButton(4, &rect, m_display, 0x366, 0x367, 0x368, 0x369, 1);      /* build */
    button->SetBinding(0, 8, new SetValueAction(this, 1, 0x24), 0);
    button->SetBinding(1, 8, new SetValueAction(this, 5, 1), 0);
    button->SetBinding(2, 8, new PilotGearStringAction(this, 6), 0);
    button->SetBinding(3, 8, new GotoScreenAction(this, 7), 0);
    screen->SetItem(5, button);

    rect = Shell_PictureRect(0x35b);
    join = new ShellButton(2, &rect, m_display, 0x35a, 0x35b, 0x35c, 0x35d, 1);
    join->SetBinding(0, 8, new SelectedKarmaAction(this, sessions, 0xd), 0);
    join->SetBinding(1, 8, new JoinSessionAction(this, m_net, 0xd, 0x45, 0x2f), 0);
    screen->SetItem(6, join);

    rect = Shell_PictureRect(0x36b);
    button = new ShellButton(3, &rect, m_display, 0x36a, 0x36b, 0x36c, 0x36d, 1);      /* abort */
    button->SetBinding(0, 8, new LeaveSessionAction(m_net), 0);
    button->SetBinding(1, 8, new EndSessionAction(m_net), 0);
    button->SetBinding(2, 8, new GotoScreenAction(this, 1), 0);
    screen->SetItem(7, button);

    rect = Shell_PictureRect(0x36e);
    inner = Shell_PictureRect(0x378);
    up = Shell_PictureRect(0x36f);
    bar = Shell_PictureRect(0x377);
    down = Shell_PictureRect(0x373);
    window = Shell_PictureRect(0x376);
    chat = new ShellChatLine(m_display, 0x36e, 0x36e, 0x36f, 0x370, 0x371, 0x372, 0x372, 0x372, 0x373, 0x374, 0x375,
                             &rect, &inner, &up, &bar, &down, 4, &window, 9, 0xfe, 1, this, m_net, 0x24, 0x27, 1,
                             0x28, 0);
    screen->SetItem(8, chat);

    timer = new ShellBoundItem(5, &none);
    timer->SetBinding(0, 0, new SetTimerAction(m_display, 0x16, 5000), 0);
    timer->SetBinding(1, 1, new KillTimerAction(m_display, 0x16), 0);
    timer->SetBinding(2, 0x16, new EnumSessionsAction(m_net, this, 0xc), 0);
    timer->SetBinding(3, 0x16, new FillSessionsAction(m_net, sessions, 8), 0);
    timer->SetBinding(4, 0x16, new DrawItemAction(sessions), 0);
    screen->SetItem(9, timer);

    screen->SetBinding(0, 0, new SetValueAction(this, 0, 0x27), 0);
    screen->SetBinding(1, 0, new IfValueAction(this, 0x25, 1, new ClearListAction(chat)), 0);
    screen->SetBinding(2, 0, new SetValueAction(this, 0x25, 1), 0);
    screen->SetBinding(3, 0, new FillSessionsAction(m_net, sessions, 8), 0);
    screen->SetBinding(4, 0, new EnumSessionsAction(m_net, this, 0xc), 0);
    screen->SetBinding(5, 0x13, new ScrollListAction(sessions, 1), 0x26);
    screen->SetBinding(6, 0x13, new ScrollListAction(sessions, 0), 0x28);
    screen->SetBinding(7, 0x21, new EnableIfDataAction(sessions, join), 0);
    screen->SetBinding(8, 0, new SetValueAction(this, 0x24, 0), 0);
    screen->SetBinding(9, 0, new ResetResultsAction(this), 0);
    screen->SetDefaultFocus(chat);
}

/*
 * FUNCTION: HGSHELL 0x10162415: screen 0x3c, the channels: B60UNDER in B60CLIST's rectangle; the listed lobby and
 * channels (kinds 1 and 2, filled on entering), New (a new channel 0x3d), Accept (the selected session's karma to
 * value 0xd, joined, back to the lobby in value 1) and Cancel (the chat kept: value 0x25 to 0; the sessions listed,
 * the session left by the lobby's Channel button joined again, back to the lobby in value 1)
 */
void HGApp::BuildChannelsScreen()
{
    PopupScreen *screen;
    ShellTextList *list;
    ShellButton *button;
    ShellRect rect, inner, up, down, window;

    rect = Shell_PictureRect(0x52f);
    screen = new PopupScreen(this, &rect, 0x52e, -1, 4, 1);
    m_screens[0x3c] = screen;

    rect = Shell_PictureRect(0x530);
    inner = Shell_PictureRect(0x538);
    up = Shell_PictureRect(0x531);
    down = Shell_PictureRect(0x534);
    window = Shell_PictureRect(0x537);
    list = new ShellTextList(m_display, 0x530, 0x530, 0x531, 0x532, 0x533, 0x534, 0x535, 0x536, &rect, &inner, &up,
                             &down, 9, 0xfe, &window);
    screen->SetItem(0, list);

    rect = Shell_PictureRect(0x53a);
    button = new ShellButton(1, &rect, m_display, 0x539, 0x53a, 0x53b, 0x53c, 1);      /* new */
    button->SetBinding(0, 8, new GotoScreenAction(this, 0x3d), 0);
    screen->SetItem(1, button);

    rect = Shell_PictureRect(0x53e);
    button = new ShellButton(3, &rect, m_display, 0x53d, 0x53e, 0x53f, 0x540, 1);      /* accept */
    button->SetBinding(0, 8, new SelectedKarmaAction(this, list, 0xd), 0);
    button->SetBinding(1, 8, new JoinChannelAction(this, 0xd), 0);
    button->SetBinding(2, 8, new GotoValueAction(this, 1), 0);
    screen->SetItem(2, button);

    rect = Shell_PictureRect(0x542);
    button = new ShellButton(4, &rect, m_display, 0x541, 0x542, 0x543, 0x544, 1);      /* cancel */
    button->SetBinding(0, 8, new SetValueAction(this, 0x25, 0), 0);
    button->SetBinding(1, 8, new EnumSessionsAction(m_net, this, 0xc), 0);
    button->SetBinding(2, 8, new JoinChannelAction(this, 0xd), 0);
    button->SetBinding(3, 8, new GotoValueAction(this, 1), 0);
    screen->SetItem(3, button);

    screen->SetBinding(0, 0, new FillSessionsAction(m_net, list, 7), 0);
}

/*
 * FUNCTION: HGSHELL 0x10162ab5: screen 0x3d, a new channel: B61UNDER in B61_TEXT's rectangle; the name field
 * (B61TINNR, up to 16 bytes), Accept (the name to string 0xd, the channel made (type value 0xc, at most value 0xe
 * players) with this machine's player as its host, back to the lobby in value 1; enabled while the name holds more
 * than spaces) and Cancel (the channels 0x3c)
 */
void HGApp::BuildNewChannelScreen()
{
    PopupScreen *screen;
    ShellEditText *edit;
    ShellButton *accept;
    ShellButton *cancel;
    ShellRect rect;
    ShellRect textRect;

    rect = Shell_PictureRect(0x546);
    screen = new PopupScreen(this, &rect, 0x545, -1, 3, 1);
    m_screens[0x3d] = screen;

    rect = Shell_PictureRect(0x547);
    textRect = Shell_PictureRect(0x548);
    edit = new ShellEditText(m_display, &rect, &textRect, 0x547, 0x547, 9, 0xfe, HgString(), 0x10);
    screen->SetItem(0, edit);

    rect = Shell_PictureRect(0x54a);
    accept = new ShellButton(3, &rect, m_display, 0x549, 0x54a, 0x54b, 0x54c, 1);
    accept->SetBinding(0, 8, new StringFromEditAction(this, edit, 0xd), 0);
    accept->SetBinding(1, 8, new NewChannelAction(m_net, this, 0xc, 0xe, 0xd), 0);
    accept->SetBinding(2, 8, new GotoValueAction(this, 1), 0);
    screen->SetItem(1, accept);

    rect = Shell_PictureRect(0x54e);
    cancel = new ShellButton(1, &rect, m_display, 0x54d, 0x54e, 0x54f, 0x550, 1);
    cancel->SetBinding(0, 8, new GotoScreenAction(this, 0x3c), 0);
    screen->SetItem(2, cancel);

    screen->SetBinding(0, 0x21, new EnableIfTextAction(edit, accept), 0);
}

/*
 * FUNCTION: HGSHELL 0x1015d831: screen 0x31, a new game: B49UNDER in B49LOCXY's rectangle; the name and password
 * fields (up to 16 bytes each), the count of games to play (1 .. 10, step 1; Q11 as 1.2), Create (the name to
 * string 0xe, the password to string 0xf and to the session, the lobby left, the game made with this machine's
 * player as its host and the sides' groups, the count to value 0x1b and to the session's missions left, the host's
 * room 0x2e; enabled while the name holds more than spaces) and Cancel (back to the lobby of the transport). On
 * entering: the session's players listed again, both fields emptied.
 */
void HGApp::BuildNewGameScreen()
{
    PopupScreen *screen;
    ShellEditText *name;
    ShellEditText *password;
    ShellNumberSpin *count;
    ShellButton *create;
    ShellButton *cancel;
    ShellRect rect, textRect, down, up;

    rect = Shell_PictureRect(0x42b);
    screen = new PopupScreen(this, &rect, 0x42a, -1, 5, 4);
    m_screens[0x31] = screen;

    rect = Shell_PictureRect(0x42c);
    textRect = Shell_PictureRect(0x42d);
    name = new ShellEditText(m_display, &rect, &textRect, 0x42c, 0x42c, 9, 0xfe, HgString(), 0x10);
    screen->SetItem(0, name);

    rect = Shell_PictureRect(0x42e);
    textRect = Shell_PictureRect(0x42f);
    password = new ShellEditText(m_display, &rect, &textRect, 0x42e, 0x42e, 9, 0xfe, HgString(), 0x10);
    screen->SetItem(1, password);

    rect = Shell_PictureRect(0x430);
    textRect = Shell_PictureRect(0x437);
    down = Shell_PictureRect(0x431);
    up = Shell_PictureRect(0x434);
    count = new ShellNumberSpin(&rect, m_display, 0x430, 0x430, 0x431, 0x432, 0x433, 0x434, 0x435, 0x436, &textRect,
                                &down, &up, 1, 1, 10, 1, HgString(), HgString(), 9, 0xfe);
    screen->SetItem(2, count);

    rect = Shell_PictureRect(0x439);
    create = new ShellButton(8, &rect, m_display, 0x438, 0x439, 0x43a, 0x43b, 1);
    create->SetBinding(0, 8, new StringFromEditAction(this, name, 0xe), 0);
    create->SetBinding(1, 8, new StringFromEditAction(this, password, 0xf), 0);
    create->SetBinding(2, 8, new SetPasswordAction(this, 0xf), 0);
    create->SetBinding(3, 8, new LeaveSessionAction(m_net), 0);
    create->SetBinding(4, 8, new CreateGameAction(m_net, this, 0xc, 0xe, 0xe, 0xf), 0);
    create->SetBinding(5, 8, new ValueFromNumberAction(this, 0x1b, count), 0);
    create->SetBinding(6, 8, new SetMissionsLeftAction(this, 0x1b), 0);
    create->SetBinding(7, 8, new GotoScreenAction(this, 0x2e), 0);
    screen->SetItem(3, create);

    rect = Shell_PictureRect(0x43d);
    cancel = new ShellButton(1, &rect, m_display, 0x43c, 0x43d, 0x43e, 0x43f, 1);
    cancel->SetBinding(0, 8, new GotoByTransportAction(m_net, this, 0x24, 0x2d, -1, -1), 0);
    screen->SetItem(4, cancel);

    screen->SetBinding(0, 0, new SessionPlayersAction(m_net, this, -1), 0);
    screen->SetBinding(1, 0, new ClearEditAction(name), 0);
    screen->SetBinding(2, 0, new ClearEditAction(password), 0);
    screen->SetBinding(3, 0x21, new EnableIfTextAction(name, create), 0);
    screen->SetDefaultFocus(name);
}

/*
 * FUNCTION: HGSHELL 0x101581dd: screen 0x2e, the host's room (B46UNDER): the two side lists (this machine's side
 * with rank, level and squad, the other with the level; computer players turn over; a click in one list takes the
 * other's selection away and sends the AI when it changed), Abort (the game left, the sessions listed, the lobby
 * joined again, back to the lobby of the transport), the chat line (the focus), the team-chat toggle, the
 * briefing's title, the mission type spinner (a click: the type to value 0x17, the mission made and sent, the title
 * shown), Reject (the selected player of either list), the gear view and list (as the briefing screens; every
 * change checks Launch), Launch (the pilot's gear, the launch sent and NMSAVE.CFG written; enabled by the checks).
 * On entering: no type yet (value 0x17 -1), the combat priority to value 0x18, a new seed (value 0x15), the gears,
 * the team toggle to value 0x24, the types offered, the mission made, the chat emptied when value 0x25 is 1, a
 * 1.5 s timer (the types, the sides' players, the lists, Launch's check and, with the connection lost, "You have
 * lost your connection..." shown by 0x4a, which goes to 0x15: Q5, 1.2 went to 0x3b), the gear turning, the AI from
 * the session, the pilot's skills to the session, the chat emptied.
 */
void HGApp::BuildHostRoomScreen()
{
    ItemScreen *screen;
    ShellPlayerList *friends;
    ShellPlayerList *enemies;
    ShellProxyItem *friendsInner;
    ShellProxyItem *friendsOuter;
    ShellProxyItem *enemiesInner;
    ShellProxyItem *enemiesOuter;
    ShellButton *button;
    ShellChatLine *chat;
    ShellToggle *team;
    ShellTextItem *title;
    ShellSpin *types;
    ShellProxyItem *typesProxy;
    ShellGearView *view;
    ShellGearList *gears;
    ShellProxyItem *gearsProxy;
    ShellLaunchButton *launch;
    ShellProxyItem *launchProxy;
    PeriodicAction *turn;
    PeriodicAction *redraw;
    ShellRect none = {0, 0, 0, 0};      /* 0x10003a20 */
    ShellRect rect, inner, up, bar, down, window, level, squad, text, left, right;

    screen = new ItemScreen(this, 0x3ca, 2, 0x12, 0x23);
    m_screens[0x2e] = screen;

    rect = Shell_PictureRect(0x3cb);
    inner = Shell_PictureRect(0x3cc);
    level = Shell_PictureRect(0x3ce);
    squad = Shell_PictureRect(0x3cd);
    friends = new ShellPlayerList(m_display, m_net, 0x3cb, 0x3cb, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner,
                                  &none, &none, &none, 0, 9, 0xfa, 0xfe, 0xfe, 7, 1, 1, 1, 1, &level, &squad);
    friends->SetSize(4);
    friends->SetAiOffText(HgString("AI Player (disabled)", g_shellLanguage));
    friends->SetAiOnText(HgString("AI Player (enabled)", g_shellLanguage));

    rect = Shell_PictureRect(0x3cf);
    inner = Shell_PictureRect(0x3d0);
    level = Shell_PictureRect(0x3d1);
    enemies = new ShellPlayerList(m_display, m_net, 0x3cf, 0x3cf, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner,
                                  &none, &none, &none, 0, 9, 0xfa, 0xfe, 0xfe, 7, 1, 0, 1, 0, &level, &level);
    enemies->SetSize(4);
    enemies->SetAiOffText(HgString("AI Player (disabled)", g_shellLanguage));
    enemies->SetAiOnText(HgString("AI Player (enabled)", g_shellLanguage));

    rect = Shell_PictureRect(0x3cb);
    friendsInner = new ShellProxyItem(friends, 1, &rect, 1);
    friendsInner->SetBinding(0, 8, new SelectListAction(enemies, -1), 0);
    friendsOuter = new ShellProxyItem(friendsInner, 1, &rect, 0);
    friendsOuter->SetBinding(0, 8, new AiChangedAction(m_net, friends, enemies), 0);
    screen->SetItem(0, friendsOuter);
    screen->SetItem(1, friendsInner);

    rect = Shell_PictureRect(0x3cf);
    enemiesInner = new ShellProxyItem(enemies, 1, &rect, 1);
    enemiesInner->SetBinding(0, 8, new SelectListAction(friends, -1), 0);
    enemiesOuter = new ShellProxyItem(enemiesInner, 1, &rect, 0);
    enemiesOuter->SetBinding(0, 8, new AiChangedAction(m_net, friends, enemies), 0);
    screen->SetItem(2, enemiesOuter);
    screen->SetItem(3, enemiesInner);
    screen->SetItem(4, friends);
    screen->SetItem(5, enemies);

    rect = Shell_PictureRect(0x3d9);
    button = new ShellButton(4, &rect, m_display, 0x3d8, 0x3d9, 0x3da, 0x3db, 1);       /* abort */
    button->SetBinding(0, 8, new LeaveSessionAction(m_net), 0);
    button->SetBinding(1, 8, new EnumSessionsAction(m_net, this, 0xc), 0);
    button->SetBinding(2, 8, new RejoinLobbyAction(m_net, this), 0);
    button->SetBinding(3, 8, new GotoByTransportAction(m_net, this, 0x24, 0x2d, -1, -1), 0);
    screen->SetItem(6, button);

    rect = Shell_PictureRect(0x3f3);
    inner = Shell_PictureRect(0x3fc);
    up = Shell_PictureRect(0x3f4);
    bar = Shell_PictureRect(0x3fb);
    down = Shell_PictureRect(0x3f8);
    window = Shell_PictureRect(0x3fd);
    chat = new ShellChatLine(m_display, 0x3f3, 0x3f3, 0x3f4, 0x3f5, 0x3f6, 0x3f7, 0x3f7, 0x3f7, 0x3f8, 0x3f9, 0x3fa,
                             &rect, &inner, &up, &bar, &down, 4, &window, 9, 0xfe, 1, this, m_net, 0x24, 0x27, 1,
                             0x28, 0);
    screen->SetItem(7, chat);

    rect = Shell_PictureRect(0x3d2);
    team = new ShellToggle(m_display, 0x3d2, 0x3d2, 0x3d3, 0x3d3, &rect);
    screen->SetItem(8, team);

    rect = Shell_PictureRect(0x3e8);
    text = Shell_PictureRect(0x3e9);
    title = new ShellTextItem(m_display, 0x3e8, &rect, &text, 9, 0xfe);
    screen->SetItem(9, title);

    rect = Shell_PictureRect(0x3e0);
    text = Shell_PictureRect(0x3e7);
    left = Shell_PictureRect(0x3e1);
    right = Shell_PictureRect(0x3e4);
    types = new ShellSpin(&rect, m_display, 0x3e0, 0x3e0, 0x3e1, 0x3e2, 0x3e3, 0x3e4, 0x3e5, 0x3e6, &text, &left,
                          &right, HgString(), HgString(), 9, 0xfe);
    typesProxy = new ShellProxyItem(types, 3, &rect, 0);
    typesProxy->SetBinding(0, 8, new SpinValueAction(this, types, 0x17), 0);
    typesProxy->SetBinding(1, 8, new RoomMissionAction(this, 0x15, 0x17, 0x18, 0x19), 0);
    typesProxy->SetBinding(2, 8, new BriefingTitleAction(this, title), 0);
    screen->SetItem(10, typesProxy);
    screen->SetItem(0xb, types);

    rect = Shell_PictureRect(0x3dd);
    button = new ShellButton(2, &rect, m_display, 0x3dc, 0x3dd, 0x3de, 0x3df, 1);       /* reject */
    button->SetBinding(0, 8, new RejectPlayerAction(m_net, enemies), 0);
    button->SetBinding(1, 8, new RejectPlayerAction(m_net, friends), 0);
    screen->SetItem(0xc, button);

    rect = Shell_PictureRect(0x3ea);
    view = new ShellGearView(this, &rect, 0x3ea, ShellEngine_Camera(), ShellEngine_ScreenRect(),
                             ShellEngine_RenderOptions(), ShellEngine_ScreenSizes(), 0.0f, 50.0f, 500.0f, 9, 0xfe, 7);
    screen->SetItem(0xd, view);

    rect = Shell_PictureRect(0x3eb);
    text = Shell_PictureRect(0x3f2);
    left = Shell_PictureRect(0x3ec);
    right = Shell_PictureRect(0x3ef);
    gears = new ShellGearList(&rect, this, 0x3eb, 0x3eb, 0x3ec, 0x3ed, 0x3ee, 0x3ef, 0x3f0, 0x3f1, &text, &left,
                              &right, 9, 0xfe, 0);
    rect = Shell_PictureRect(0x3d5);
    launch = new ShellLaunchButton(2, &rect, m_display, 0x3d4, 0x3d5, 0x3d6, 0x3d7, view, 0x17, 400);
    rect = Shell_PictureRect(0x3eb);
    gearsProxy = new ShellProxyItem(gears, 8, &rect, 0);
    gearsProxy->SetBinding(0, 0x13, new GearNameStringAction(this, 5, gears), 0);
    gearsProxy->SetBinding(1, 0x13, new GearFileStringAction(this, 6, gears), 0);
    gearsProxy->SetBinding(2, 0x13, new ReloadGearAction(this, view, 6), 0);
    gearsProxy->SetBinding(3, 0x13, new LaunchEnableAction(this, launch, gears), 0);
    gearsProxy->SetBinding(4, 8, new GearNameStringAction(this, 5, gears), 0);
    gearsProxy->SetBinding(5, 8, new GearFileStringAction(this, 6, gears), 0);
    gearsProxy->SetBinding(6, 8, new ReloadGearAction(this, view, 6), 0);
    gearsProxy->SetBinding(7, 8, new LaunchEnableAction(this, launch, gears), 0);
    screen->SetItem(0xe, gearsProxy);
    screen->SetItem(0xf, gears);

    launch->SetBinding(0, 8, new PilotGearAction(this, gears), 0);
    launch->SetBinding(1, 8, new LaunchGameAction(m_net), 0);
    rect = Shell_PictureRect(0x3d5);
    launchProxy = new ShellProxyItem(launch, 1, &rect, 1);
    launchProxy->SetBinding(0, 4, new LaunchEnableAction(this, launch, gears), 0);
    screen->SetItem(0x10, launchProxy);
    screen->SetItem(0x11, launch);

    screen->SetBinding(0, 0, new SetValueAction(this, 0x17, -1), 0);
    screen->SetBinding(1, 0, new PriorityValueAction(this, 0x18), 0);
    screen->SetBinding(2, 0, new RandomValueAction(this, 0x15), 0);
    screen->SetBinding(3, 0, new PilotGearStringAction(this, 6), 0);
    screen->SetBinding(4, 0, new FillGearsAction(gears), 0);
    screen->SetBinding(5, 0, new SelectGearAction(this, 6, gears), 0);
    screen->SetBinding(6, 0, new GearNameStringAction(this, 5, gears), 0);
    screen->SetBinding(7, 0, new GearFileStringAction(this, 6, gears), 0);
    screen->SetBinding(8, 0, new LoadGearAction(this, view, 6), 0);
    screen->SetBinding(9, 0x21, new ValueFromToggleAction(this, 0x24, team), 0);
    screen->SetBinding(10, 0, new MissionTypesAction(this, types), 0);
    screen->SetBinding(0xb, 0, new SpinValueAction(this, types, 0x17), 0);
    screen->SetBinding(0xc, 0, new RoomMissionAction(this, 0x15, 0x17, 0x18, 0x19), 0);
    screen->SetBinding(0xd, 0, new BriefingTitleAction(this, title), 0);
    screen->SetBinding(0xe, 0x21, new GearFileToNetAction(m_net, gears), 0);
    {
        ShellAction *titleAction = new BriefingTitleAction(this, title);
        ShellAction *missionAction = new RoomMissionAction(this, 0x15, 0x17, 0x18, 0x19);
        ShellAction *typeAction = new SpinValueAction(this, types, 0x17);

        screen->SetBinding(0xf, 0x21, new SidesChangedAction(friends, enemies, typeAction, missionAction, titleAction,
                                                             nullptr, nullptr), 0);
    }
    screen->SetBinding(0x10, 0, new IfValueAction(this, 0x25, 1, new ClearListAction(chat)), 0);
    screen->SetBinding(0x11, 0, new SetTimerAction(m_display, 0x16, 1500), 0);
    screen->SetBinding(0x12, 1, new KillTimerAction(m_display, 0x16), 0);
    screen->SetBinding(0x13, 0x16, new MissionTypesAction(this, types), 0);
    screen->SetBinding(0x14, 0x16, new GroupPlayersAction(m_net, this, 0xb), 0);
    screen->SetBinding(0x15, 0x16, new GroupPlayersAction(m_net, this, 0xc), 0);
    screen->SetBinding(0x16, 0x16, new HostSideAction(this, 0xb, friends), 0);
    screen->SetBinding(0x17, 0x16, new HostSideAction(this, 0xc, enemies), 0);
    screen->SetBinding(0x18, 0x16, new LaunchEnableAction(this, launch, gears), 0);
    screen->SetBinding(0x19, 0x16, new IfLostAction(m_net, 1, new SetStringAction(this, 0x13,
                                                    g_textYouHaveLostYourConnectionToTheServerPlea)), 0);
    screen->SetBinding(0x1a, 0x16, new IfLostAction(m_net, 1, new SetValueAction(this, 2, 0x15)), 0);  /* Q5: 1.2 0x3b */
    screen->SetBinding(0x1b, 0x16, new IfLostAction(m_net, 1, new GotoScreenAction(this, 0x4a)), 0);
    turn = new PeriodicAction(0, new TurnGearAction(view, 0, 7.0f, 0));
    screen->SetBinding(0x1c, 0x20, turn, 0);
    redraw = new PeriodicAction(0, new DrawItemAction(view));
    screen->SetBinding(0x1d, 0x20, redraw, 0);
    screen->SetBinding(0x1e, 0, new StartPeriodicAction(turn, redraw), 0);
    screen->SetBinding(0x1f, 1, new StopPeriodicAction(turn, redraw), 0);
    screen->SetBinding(0x20, 0, new AiFromNetAction(m_net, friends, enemies), 0);
    screen->SetBinding(0x21, 0, new SkillBitsAction(this, m_net), 0);
    screen->SetBinding(0x22, 0, new ClearListAction(chat), 0);
    screen->SetDefaultFocus(chat);
}

/*
 * FUNCTION: HGSHELL 0x1015af7c: screen 0x2f, a guest's room (B47UNDER): Abort (the game left, the sessions listed,
 * the lobby joined again, "You have just been rejected from the game." to string 0x13, back to the lobby of the
 * transport, through 0x4a when value 0xf says rejected), the team-chat toggle, the two side lists (no computer
 * players turning over), the chat line (the focus), the gear view and list (a gear above the pilot's limit takes
 * the ready mark away), the ready toggle (with a gear above the limit it does not take clicks and the gear blinks),
 * the briefing's title and the mission type, and a timer item (every second: the sides' players and the lists;
 * rejected: value 0xf set and Abort clicked; this machine the room's host: 0x46; others already in the mission:
 * the game left, "The other players have already entered the game.  Please choose another game." shown by 0x47;
 * the connection lost: "You have lost your connection..." shown by 0x4a, which goes to 0x15 (Q5; 1.2: 0x3b)). On
 * entering: the gears, value 0xf to 0, the chat emptied when value 0x25 is 1, the gear turning; every event: the
 * briefing, the AI, the team toggle to value 0x24, the gear file to the session; back from a popup: the lobby of
 * the transport.
 */
void HGApp::BuildGuestRoomScreen()
{
    ItemScreen *screen;
    ShellButton *abort;
    ShellToggle *team;
    ShellPlayerList *friends;
    ShellPlayerList *enemies;
    ShellChatLine *chat;
    ShellGearView *view;
    ShellGearList *gears;
    ShellReadyToggle *ready;
    ShellProxyItem *gearsProxy;
    ShellProxyItem *readyProxy;
    ShellTextItem *title;
    ShellTextItem *type;
    ShellBoundItem *timer;
    PeriodicAction *turn;
    PeriodicAction *redraw;
    ShellRect none = {0, 0, 0, 0};      /* 0x10003a20 */
    ShellRect rect, inner, up, bar, down, window, level, squad, text, left, right;

    screen = new ItemScreen(this, 0x3fe, 2, 0xd, 0x12);
    m_screens[0x2f] = screen;

    rect = Shell_PictureRect(0x40f);
    abort = new ShellButton(5, &rect, m_display, 0x40e, 0x40f, 0x410, 0x411, 1);
    abort->SetBinding(0, 8, new LeaveSessionAction(m_net), 0);
    abort->SetBinding(1, 8, new EnumSessionsAction(m_net, this, 0xc), 0);
    abort->SetBinding(2, 8, new RejoinLobbyAction(m_net, this), 0);
    abort->SetBinding(3, 8, new SetStringAction(this, 0x13, g_textYouHaveJustBeenRejectedFromTheGame), 0);
    abort->SetBinding(4, 8, new RoomBackAction(m_net, this, 0xf, 0x4a, 0x2d, 0x24), 0);
    screen->SetItem(0, abort);

    rect = Shell_PictureRect(0x40b);
    team = new ShellToggle(m_display, 0x40b, 0x40c, 0x40d, 0x40d, &rect);
    screen->SetItem(1, team);

    rect = Shell_PictureRect(0x3ff);
    inner = Shell_PictureRect(0x400);
    level = Shell_PictureRect(0x402);
    squad = Shell_PictureRect(0x401);
    friends = new ShellPlayerList(m_display, m_net, 0x3ff, 0x3ff, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner,
                                  &none, &none, &none, 0, 9, 0xfa, 0xfe, 0xfe, 7, 0, 1, 1, 1, &level, &squad);
    friends->SetSize(4);
    friends->SetAiOffText(HgString("AI Player (disabled)", g_shellLanguage));
    friends->SetAiOnText(HgString("AI Player (enabled)", g_shellLanguage));
    screen->SetItem(2, friends);

    rect = Shell_PictureRect(0x403);
    inner = Shell_PictureRect(0x404);
    level = Shell_PictureRect(0x405);
    enemies = new ShellPlayerList(m_display, m_net, 0x403, 0x403, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner,
                                  &none, &none, &none, 0, 9, 0xfa, 0xfe, 0xfe, 7, 0, 0, 1, 0, &level, &level);
    enemies->SetSize(4);
    enemies->SetAiOffText(HgString("AI Player (disabled)", g_shellLanguage));
    enemies->SetAiOnText(HgString("AI Player (enabled)", g_shellLanguage));
    screen->SetItem(3, enemies);

    rect = Shell_PictureRect(0x41f);
    inner = Shell_PictureRect(0x428);
    up = Shell_PictureRect(0x420);
    bar = Shell_PictureRect(0x427);
    down = Shell_PictureRect(0x424);
    window = Shell_PictureRect(0x429);
    chat = new ShellChatLine(m_display, 0x41f, 0x41f, 0x420, 0x421, 0x422, 0x423, 0x423, 0x423, 0x424, 0x425, 0x426,
                             &rect, &inner, &up, &bar, &down, 4, &window, 9, 0xfe, 1, this, m_net, 0x24, 0x27, 1,
                             0x28, 0);
    screen->SetItem(4, chat);

    rect = Shell_PictureRect(0x416);
    view = new ShellGearView(this, &rect, 0x416, ShellEngine_Camera(), ShellEngine_ScreenRect(),
                             ShellEngine_RenderOptions(), ShellEngine_ScreenSizes(), 0.0f, 50.0f, 500.0f, 9, 0xfe, 7);
    screen->SetItem(5, view);

    rect = Shell_PictureRect(0x417);
    text = Shell_PictureRect(0x41e);
    left = Shell_PictureRect(0x418);
    right = Shell_PictureRect(0x41b);
    gears = new ShellGearList(&rect, this, 0x417, 0x417, 0x418, 0x419, 0x41a, 0x41b, 0x41c, 0x41d, &text, &left,
                              &right, 9, 0xfe, 0);
    rect = Shell_PictureRect(0x407);
    ready = new ShellReadyToggle(m_display, 0x407, 0x408, 0x409, 0x409, &rect, m_net);
    rect = Shell_PictureRect(0x3eb);    /* 1.2 takes the host's room's gear list rectangle (B46PREVR) here */
    gearsProxy = new ShellProxyItem(gears, 8, &rect, 0);
    gearsProxy->SetBinding(0, 0x13, new GearNameStringAction(this, 5, gears), 0);
    gearsProxy->SetBinding(1, 0x13, new GearFileStringAction(this, 6, gears), 0);
    gearsProxy->SetBinding(2, 0x13, new ReloadGearAction(this, view, 6), 0);
    gearsProxy->SetBinding(3, 0x13, new IfGearAboveAction(gears, new SetToggleAction(ready, 1), 1), 0);
    gearsProxy->SetBinding(4, 8, new GearNameStringAction(this, 5, gears), 0);
    gearsProxy->SetBinding(5, 8, new GearFileStringAction(this, 6, gears), 0);
    gearsProxy->SetBinding(6, 8, new ReloadGearAction(this, view, 6), 0);
    gearsProxy->SetBinding(7, 8, new IfGearAboveAction(gears, new SetToggleAction(ready, 1), 1), 0);
    screen->SetItem(6, gearsProxy);
    screen->SetItem(7, gears);

    rect = Shell_PictureRect(0x407);
    readyProxy = new ShellProxyItem(ready, 5, &rect, 1);
    readyProxy->SetBinding(0, 5, new IfGearAboveAction(gears, new SetForwardAction(readyProxy, 0), 1), 0);
    readyProxy->SetBinding(1, 5, new IfGearAboveAction(gears, new SetForwardAction(readyProxy, 1), 0), 0);
    readyProxy->SetBinding(2, 5, new IfGearAboveAction(gears, new SetTimerAction(m_display, 0x17, 400), 1), 0);
    readyProxy->SetBinding(3, 7, new IfGearAboveAction(gears, new KillTimerAction(m_display, 0x17), 1), 0);
    readyProxy->SetBinding(4, 0x17, new BlinkGearAction(view), 0);
    screen->SetItem(8, readyProxy);
    screen->SetItem(9, ready);

    rect = Shell_PictureRect(0x414);
    text = Shell_PictureRect(0x415);
    title = new ShellTextItem(m_display, 0x414, &rect, &text, 9, 0xfe);
    screen->SetItem(10, title);

    rect = Shell_PictureRect(0x412);
    text = Shell_PictureRect(0x413);
    type = new ShellTextItem(m_display, 0x412, &rect, &text, 9, 0xfe);
    type->SetCentered(1);
    screen->SetItem(0xb, type);

    timer = new ShellBoundItem(0xe, &none);
    timer->SetBinding(0, 0, new SetTimerAction(m_display, 0x16, 1000), 0);
    timer->SetBinding(1, 1, new KillTimerAction(m_display, 0x16), 0);
    timer->SetBinding(2, 0x16, new GroupPlayersAction(m_net, this, 0xb), 0);
    timer->SetBinding(3, 0x16, new GroupPlayersAction(m_net, this, 0xc), 0);
    timer->SetBinding(4, 0x16, new GuestSideAction(this, 0xb, friends), 0);
    timer->SetBinding(5, 0x16, new GuestSideAction(this, 0xc, enemies), 0);
    timer->SetBinding(6, 0x16, new RejectedClickAction(this, m_net, abort, 0xf), 0);
    timer->SetBinding(7, 0x16, new BecameHostAction(this, m_net, 0x46), 0);
    timer->SetBinding(8, 0x16, new IfSimSeenAction(m_net, new LeaveSessionAction(m_net)), 0);
    timer->SetBinding(9, 0x16, new IfSimSeenAction(m_net, new SetStringAction(this, 0x13, HgString(
                          "The other players have already entered the game.  Please choose another game.",
                          g_shellLanguage))), 0);
    timer->SetBinding(10, 0x16, new IfSimSeenAction(m_net, new PushScreenAction(this, 0x47)), 0);
    timer->SetBinding(0xb, 0x16, new IfLostAction(m_net, 1, new SetStringAction(this, 0x13,
                                                  g_textYouHaveLostYourConnectionToTheServerPlea)), 0);
    timer->SetBinding(0xc, 0x16, new IfLostAction(m_net, 1, new SetValueAction(this, 2, 0x15)), 0);  /* Q5: 1.2 0x3b */
    timer->SetBinding(0xd, 0x16, new IfLostAction(m_net, 1, new GotoScreenAction(this, 0x4a)), 0);
    screen->SetItem(0xc, timer);

    screen->SetBinding(0, 0, new PilotGearStringAction(this, 6), 0);
    screen->SetBinding(1, 0, new FillGearsAction(gears), 0);
    screen->SetBinding(2, 0, new SelectGearAction(this, 6, gears), 0);
    screen->SetBinding(3, 0, new GearNameStringAction(this, 5, gears), 0);
    screen->SetBinding(4, 0, new GearFileStringAction(this, 6, gears), 0);
    screen->SetBinding(5, 0, new LoadGearAction(this, view, 6), 0);
    screen->SetBinding(6, 0x21, new RoomBriefingAction(this, type, title), 0);
    screen->SetBinding(7, 0x21, new AiFromNetAction(m_net, friends, enemies), 0);
    screen->SetBinding(8, 0x21, new ValueFromToggleAction(this, 0x24, team), 0);
    screen->SetBinding(9, 0x21, new GearFileToNetAction(m_net, gears), 0);
    screen->SetBinding(10, 0, new SkillBitsAction(this, m_net), 0);
    screen->SetBinding(0xb, 0, new SetValueAction(this, 0xf, 0), 0);
    screen->SetBinding(0xc, 0, new IfValueAction(this, 0x25, 1, new ClearListAction(chat)), 0);
    turn = new PeriodicAction(0, new TurnGearAction(view, 0, 7.0f, 0));
    screen->SetBinding(0xd, 0x20, turn, 0);
    redraw = new PeriodicAction(0, new DrawItemAction(view));
    screen->SetBinding(0xe, 0x20, redraw, 0);
    screen->SetBinding(0xf, 0, new StartPeriodicAction(turn, redraw), 0);
    screen->SetBinding(0x10, 1, new StopPeriodicAction(turn, redraw), 0);
    screen->SetBinding(0x11, 2, new GotoByTransportAction(m_net, this, 0x24, 0x2d, -1, -1), 0);
    screen->SetDefaultFocus(chat);
}

/*
 * FUNCTION: HGSHELL 0x10169974: screen 0x45, a game's password: B69UNDER in B69_LOC_'s rectangle; the password field
 * (up to 50 bytes), Accept (the lobby left, the game joined (karma value 0xd) with this machine's player in its
 * side's group, the result to value 8; failed: the lobby joined again and back to the lobby of the transport; else
 * the text to string 0xf and to the session, sent to the room's host ("H6"), a 100 ms timer started and the time
 * to value 0x2b; on each tick, rejected ("H4"): the game left and back to the lobby, accepted ("H5"): the guest's
 * room 0x2f; no time limit, as 1.2 (Q8)) and Cancel (back to the lobby of the transport). On entering: the field
 * emptied.
 */
void HGApp::BuildPasswordScreen()
{
    PopupScreen *screen;
    ShellEditText *edit;
    ShellButton *accept;
    ShellButton *cancel;
    ShellRect rect;
    ShellRect textRect;

    rect = Shell_PictureRect(0x66e);
    screen = new PopupScreen(this, &rect, 0x66d, -1, 3, 1);
    m_screens[0x45] = screen;

    rect = Shell_PictureRect(0x66f);
    textRect = Shell_PictureRect(0x670);
    edit = new ShellEditText(m_display, &rect, &textRect, 0x66f, 0x66f, 9, 0xfe, HgString(), 0x32);
    screen->SetItem(0, edit);

    rect = Shell_PictureRect(0x672);
    accept = new ShellButton(0xd, &rect, m_display, 0x671, 0x672, 0x673, 0x674, 1);
    accept->SetBinding(0, 8, new LeaveSessionAction(m_net), 0);
    accept->SetBinding(1, 8, new JoinGameAction(this, 0xd), 0);
    accept->SetBinding(2, 8, new ResultAction(this, m_net, 8), 0);
    accept->SetBinding(3, 8, new IfNotValueAction(this, 8, 0, new RejoinLobbyAction(m_net, this)), 0);
    accept->SetBinding(4, 8, new IfNotValueAction(this, 8, 0,
                                                  new GotoByTransportAction(m_net, this, 0x24, 0x2d, -1, -1)), 0);
    accept->SetBinding(5, 8, new IfValueAction(this, 8, 0, new StringFromEditAction(this, edit, 0xf)), 0);
    accept->SetBinding(6, 8, new IfValueAction(this, 8, 0, new SetPasswordAction(this, 0xf)), 0);
    accept->SetBinding(7, 8, new IfValueAction(this, 8, 0, new SendPasswordAction(m_net)), 0);
    accept->SetBinding(8, 8, new IfValueAction(this, 8, 0, new SetTimerAction(m_display, 0x16, 100)), 0);
    accept->SetBinding(9, 8, new IfValueAction(this, 8, 0, new ClockValueAction(this, 0x2b)), 0);
    accept->SetBinding(10, 1, new IfValueAction(this, 8, 0, new KillTimerAction(m_display, 0x16)), 0);
    accept->SetBinding(0xb, 0x16, new IfValueAction(this, 8, 0,
                                                    new RejectedBackAction(m_net, this, 0x24, 0x2d, -1, -1)), 0);
    accept->SetBinding(0xc, 0x16, new IfValueAction(this, 8, 0, new AcceptedGotoAction(m_net, this, 0x2f)), 0);
    screen->SetItem(1, accept);

    rect = Shell_PictureRect(0x676);
    cancel = new ShellButton(1, &rect, m_display, 0x675, 0x676, 0x677, 0x678, 1);
    cancel->SetBinding(0, 8, new GotoByTransportAction(m_net, this, 0x24, 0x2d, -1, -1), 0);
    screen->SetItem(2, cancel);

    screen->SetBinding(0, 0, new ClearEditAction(edit), 0);
    screen->SetDefaultFocus(edit);
}

/*
 * FUNCTION: HGSHELL 0x10152777: screen 0x27, after a network mission (B39UNDER, sound loop 3): the objectives list,
 * the title (centred), Continue, Abort and the report list (the sim's messages, B39AINNR). Both buttons: value 0x26
 * the pilot's faction, value 0x28 1 when the pilot was killed (then the pilot deleted and "You have been killed in
 * battle." shown by 0x47); otherwise Continue renames this machine's player with the pilot's record and goes on
 * (ContinueAction: the room again while missions are left, else the lobby) and Abort, while not every report is in
 * and the results were not shown (value 0x1c), debriefs the pilot and its units' offers here, then leaves the game
 * for the lobby of the transport. Continue is enabled once every report is in. Entering it: after a mission
 * (value 7) the mission's statistics kept by the session and the sessions listed; the side names; the report list
 * the session's; value 0x1a = 0x22, the models loaded, value 0x29 = 2, 0x24 = 0, 0 = 0x27, 0x25 = 1; the players
 * listed; value 7 = 0; value 0x1c = 1 while not every report is in; the title, statistics and messages drawn; the
 * groups and both sides' players listed; a 3 s timer. Each tick: the results once every report is in
 * (NetResultsAction), the players, then with every report in and value 0x1c set the debriefing, units' offers,
 * title / text, objectives and the list drawn, value 0x1c = 0; while not every report is in this machine's report
 * ("H8") again; on a lost connection "You have lost your connection ..." shown by 0x4a, which goes to the transport
 * screen 0x15 (Q5; 1.2: the Internet server list 0x3b). Resumed: 0x4b. Left: the report list no longer the
 * session's.
 */
void HGApp::BuildAfterActionScreen()
{
    ItemScreen *screen;
    ShellObjectiveList *list;
    ShellTextItem *title;
    ShellButton *next;
    ShellButton *abort;
    ShellReportList *report;
    ShellRect rect, inner, column0, column1, column2, stats, text;

    screen = new ItemScreen(this, 0x379, 3, 5, 0x22);
    m_screens[0x27] = screen;

    rect = Shell_PictureRect(0x37c);
    inner = Shell_PictureRect(0x37d);
    column0 = Shell_PictureRect(0x37e);
    column1 = Shell_PictureRect(0x37f);
    column2 = Shell_PictureRect(0x380);
    list = new ShellObjectiveList(m_display, 0x37c, 0x37c, &rect, &inner, 9, 0xfe, &column0, &column1, &column2);
    screen->SetItem(0, list);

    rect = Shell_PictureRect(0x37a);
    inner = Shell_PictureRect(0x37b);
    title = new ShellTextItem(m_display, 0x37a, &rect, &inner, 9, 0xfe);
    title->SetCentered(1);
    screen->SetItem(1, title);

    rect = Shell_PictureRect(0x38a);
    next = new ShellButton(7, &rect, m_display, 0x389, 0x38a, 0x38b, 0x38c, 1);     /* Continue */
    next->SetBinding(0, 8, new FactionValueAction(this, 0x26), 0);
    next->SetBinding(1, 8, new KilledValueAction(this, 0x28, list), 0);
    next->SetBinding(2, 8, new IfValueAction(this, 0x28, 1, new DeleteChosenPilotAction(this)), 0);
    next->SetBinding(3, 8, new IfValueAction(this, 0x28, 1, new SetStringAction(this, 0x13,
                                                                                  g_textYouHaveBeenKilledInBattle)), 0);
    next->SetBinding(4, 8, new IfValueAction(this, 0x28, 1, new PushScreenAction(this, 0x47)), 0);
    next->SetBinding(5, 8, new IfValueAction(this, 0x28, 0, new RenamePilotAction(this, m_net)), 0);
    next->SetBinding(6, 8, new IfValueAction(this, 0x28, 0, new ContinueAction(this, m_net, 0x24, 0x2d, 1, 1, 0x2e,
                                                                               0x2e, 0x18, 0x18, 0x2f, 0x2f, 0x19,
                                                                               0x19)), 0);
    next->Disable(-1);
    screen->SetItem(2, next);

    rect = Shell_PictureRect(0x386);
    abort = new ShellButton(0xb, &rect, m_display, 0x385, 0x386, 0x387, 0x388, 1);  /* Abort */
    abort->SetBinding(0, 8, new FactionValueAction(this, 0x26), 0);
    abort->SetBinding(1, 8, new KilledValueAction(this, 0x28, list), 0);
    abort->SetBinding(2, 8, new IfValueAction(this, 0x28, 1, new DeleteChosenPilotAction(this)), 0);
    abort->SetBinding(3, 8, new IfValueAction(this, 0x28, 1, new SetStringAction(this, 0x13,
                                                                                   g_textYouHaveBeenKilledInBattle)), 0);
    abort->SetBinding(4, 8, new IfValueAction(this, 0x28, 1, new PushScreenAction(this, 0x47)), 0);
    abort->SetBinding(5, 8, new IfValueAction(this, 0x28, 0, new IfAllReportedAction(m_net, 0, new IfValueAction(
                          this, 0x1c, 1, new DebriefAction(this, 4, list, 0x1d)))), 0);
    abort->SetBinding(6, 8, new IfValueAction(this, 0x28, 0, new IfAllReportedAction(m_net, 0, new IfValueAction(
                          this, 0x1c, 1, new UnitOffersAction(this, 4)))), 0);
    abort->SetBinding(7, 8, new IfValueAction(this, 0x28, 0, new LeaveSessionAction(m_net)), 0);
    abort->SetBinding(8, 8, new IfValueAction(this, 0x28, 0, new EnumSessionsAction(m_net, this, 0xc)), 0);
    abort->SetBinding(9, 8, new IfValueAction(this, 0x28, 0, new RejoinLobbyAction(m_net, this)), 0);
    abort->SetBinding(10, 8, new IfValueAction(this, 0x28, 0, new GotoByTransportAction(m_net, this, 0x24, 0, 0x2d, 0,
                                                                                         1, 1, 1, 1)), 0);
    screen->SetItem(3, abort);

    rect = Shell_PictureRect(0x383);
    inner = Shell_PictureRect(0x384);
    report = new ShellReportList(m_display, 0x383, 0x383, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner, &rect,
                                 &rect, &rect, 0, 9, 0xfe);
    screen->SetItem(4, report);

    stats = Shell_PictureRect(0x381);
    text = Shell_PictureRect(0x383);
    screen->SetBinding(0, 0, new IfValueAction(this, 7, 1, new NetStatsAction(this, m_net)), 0);
    screen->SetBinding(1, 0, new SideNamesAction(this), 0);
    screen->SetBinding(2, 0, new SetReportListAction(m_net, report), 0);
    screen->SetBinding(3, 0, new SetValueAction(this, 0x1a, 0x22), 0);
    screen->SetBinding(4, 0, new LoadModelsAction(this), 0);
    screen->SetBinding(5, 0, new SetValueAction(this, 0x29, 2), 0);
    screen->SetBinding(6, 0, new SetValueAction(this, 0x24, 0), 0);
    screen->SetBinding(7, 0, new SetValueAction(this, 0, 0x27), 0);
    screen->SetBinding(8, 0, new SetValueAction(this, 0x25, 1), 0);
    screen->SetBinding(9, 0, new IfValueAction(this, 7, 1, new EnumSessionsAction(m_net, this, 0xc)), 0);
    screen->SetBinding(10, 0, new SessionPlayersAction(m_net, this, -1), 0);
    screen->SetBinding(0xb, 0, new SetValueAction(this, 7, 0), 0);
    screen->SetBinding(0xc, 0, new IfAllReportedAction(m_net, 0, new SetValueAction(this, 0x1c, 1)), 0);
    screen->SetBinding(0xd, 0, new DebriefTextAction(this, title, &stats, &text, 4, 9, 9, 0xfe, 0), 0);
    screen->SetBinding(0xe, 0, new NothingAction(report), 0);
    screen->SetBinding(0xf, 0, new EnumGroupsAction(m_net), 0);
    screen->SetBinding(0x10, 0, new GroupPlayersAction(m_net, this, 0xb), 0);
    screen->SetBinding(0x11, 0, new GroupPlayersAction(m_net, this, 0xc), 0);
    screen->SetBinding(0x12, 0, new SetTimerAction(m_display, 0x16, 3000), 0);
    screen->SetBinding(0x13, 1, new KillTimerAction(m_display, 0x16), 0);
    screen->SetBinding(0x14, 0x16, new NetResultsAction(this, m_net, next, report), 0);
    screen->SetBinding(0x15, 0x16, new SessionPlayersAction(m_net, this, -1), 0);
    screen->SetBinding(0x16, 0x16, new IfAllReportedAction(m_net, 1, new IfValueAction(
                           this, 0x1c, 1, new DebriefAction(this, 4, list, 0x1d))), 0);
    screen->SetBinding(0x17, 0x16, new IfAllReportedAction(m_net, 1, new IfValueAction(
                           this, 0x1c, 1, new UnitOffersAction(this, 4))), 0);
    screen->SetBinding(0x18, 0x16, new IfAllReportedAction(m_net, 1, new IfValueAction(
                           this, 0x1c, 1, new DebriefTextAction(this, title, &stats, &text, 4, 9, 9, 0xfe, 0))), 0);
    screen->SetBinding(0x19, 0x16, new IfAllReportedAction(m_net, 1, new IfValueAction(
                           this, 0x1c, 1, new ObjectivesAction(this, list, 0x1d, 1))), 0);
    screen->SetBinding(0x1a, 0x16, new IfAllReportedAction(m_net, 1, new IfValueAction(
                           this, 0x1c, 1, new DrawItemAction(list))), 0);
    screen->SetBinding(0x1b, 0x16, new IfAllReportedAction(m_net, 1, new SetValueAction(this, 0x1c, 0)), 0);
    screen->SetBinding(0x1c, 0x16, new IfAllReportedAction(m_net, 0, new SendReportAction(this, m_net)), 0);
    screen->SetBinding(0x1d, 0x16, new IfLostAction(m_net, 1, new SetStringAction(this, 0x13,
                                                    g_textYouHaveLostYourConnectionToTheServerPlea)), 0);
    screen->SetBinding(0x1e, 0x16, new IfLostAction(m_net, 1, new SetValueAction(this, 2, 0x15)), 0);  /* Q5: 1.2 0x3b */
    screen->SetBinding(0x1f, 0x16, new IfLostAction(m_net, 1, new GotoScreenAction(this, 0x4a)), 0);
    screen->SetBinding(0x20, 2, new GotoScreenAction(this, 0x4b), 0);
    screen->SetBinding(0x21, 1, new SetReportListAction(m_net, nullptr), 0);
}

/* ---------------------------------------------------------------- Internet (later) */

#if 0 /* INTERNET (later): screens 0x32 (the Internet connect), 0x3b (the game servers) and 0x2d (the Internet
         lobby), their actions and HGApp::CookieStats. Not reachable: screen 0x15 lists only the transports HgNet
         reports (IPX). To enable: HgNet must report an "Internet" transport and give HgNet_EnumServers /
         HgNet_SetGameServer / HgNet_GetAppVersion (hgnet.h's own #if 0 block) and a dpDownloadUpdate; the COOKIE.INI
         stats service (shellnet.cpp's Cookie_* declarations) must exist; ShellDisplay needs 0x10030661 (the window
         hidden) for the update; ShellNet's and hgapp.h's INTERNET blocks are compiled with them. */

/* FUNCTION: HGSHELL 0x100187b9 */
CreateInternetAction::CreateInternetAction(ShellNet *net) : m_net(net) {}

/* FUNCTION: HGSHELL 0x100187ff */
void CreateInternetAction::Run()
{
    if (m_enabled != 0)
        m_net->Create(1);
}

/* FUNCTION: HGSHELL 0x10019259 */
AppVersionAction::AppVersionAction(ShellApp *app, ShellNet *net, int index) : m_app(app), m_net(net), m_index(index)
{
}

/* FUNCTION: HGSHELL 0x100192b1 */
void AppVersionAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_index, m_net->GetAppVersion());
}

/* FUNCTION: HGSHELL 0x100de9ae */
DownloadUpdateAction::DownloadUpdateAction(HGApp *app, ShellDisplay *display, ShellNet *net)
    : m_net(net), m_display(display), m_app(app)
{
}

/* FUNCTION: HGSHELL 0x100dea06 */
void DownloadUpdateAction::Run()
{
    if (m_enabled == 0)
        return;
    /* m_display: the shell's window hidden (0x10030661: the picture driver closed (0x10179adc), the flag 0x10259974
       cleared, ShowWindow(SW_HIDE)); ShellDisplay has no such method yet */
    m_net->DownloadUpdate();
    m_app->AskQuit();
}

/* FUNCTION: HGSHELL 0x100d45ee */
CookieStatsAction::CookieStatsAction(HGApp *app) : m_app(app) {}

/* FUNCTION: HGSHELL 0x100d4634 */
void CookieStatsAction::Run()
{
    if (m_enabled != 0)
        m_app->CookieStats();
}

/* FUNCTION: HGSHELL 0x1001b634 */
AttachChatAction::AttachChatAction(ShellNet *net, ShellChatLine *line) : m_net(net), m_line(line) {}

/* FUNCTION: HGSHELL 0x1001b683 */
void AttachChatAction::Run()
{
    if (m_enabled != 0)
        m_net->AttachChat(m_line);
}

/* FUNCTION: HGSHELL 0x1001a9a5 */
ListServersAction::ListServersAction(ShellNet *net, ShellPairList *list) : m_net(net), m_list(list) {}

/* FUNCTION: HGSHELL 0x1001a9f4 */
void ListServersAction::Run()
{
    if (m_enabled != 0)
        m_net->EnumServers(m_list);
}

/* FUNCTION: HGSHELL 0x1001aabd */
DetachServersAction::DetachServersAction(ShellNet *net) : m_net(net) {}

/* FUNCTION: HGSHELL 0x1001ab03 */
void DetachServersAction::Run()
{
    if (m_enabled != 0)
        m_net->DetachServers();
}

/* FUNCTION: HGSHELL 0x1001af08 */
ServerChosenAction::ServerChosenAction(ShellNet *net, ShellPairList *list, ShellApp *app, int index)
    : m_net(net), m_list(list), m_app(app), m_index(index)
{
}

/* FUNCTION: HGSHELL 0x1001af69: the selected entry's number is the server's record, its name first */
void ServerChosenAction::Run()
{
    ShellNetServer *server;

    if (m_enabled == 0)
        return;
    server = reinterpret_cast<ShellNetServer *>(m_list->SelectedData());
    if (server != nullptr) {
        m_net->SetGameServer(&server->name);
        m_net->EnumSessions((int16_t)m_app->Value(m_index));
    }
}

/* FUNCTION: HGSHELL 0x1012e6ca: 'Q' (ShellNet::CookieStats 0x1012a01e): the chosen pilot's 8 results (0x1011263a)
 * and its territory's 19 fractions (1.2 set them one by one, 0x101128f3; here through SetTerritory, the same
 * bytes) from the stats server's 0x70-byte record */
void HGApp::CookieStats()
{
    int32_t stats[0x1c];

    if (m_net->CookieStats(reinterpret_cast<uint8_t *>(stats)) != 0) {
        float territory[0x13];

        for (int i = 0; i < 8; i++)
            m_pilot->SetResult(i, stats[i]);
        memcpy(territory, stats + 8, sizeof(territory));
        m_pilot->SetTerritory(territory);
    }
}

/*
 * FUNCTION: HGSHELL 0x1015e34f: screen 0x32, the Internet connect: the session made on the Internet (the COOKIE.INI
 * server connected, the game servers listed and the nearest chosen, the version asked), its result in value 8; on 0
 * the game servers 0x3b; else the session destroyed and "Unable to connect to the network." shown by 0x4a, which goes
 * back to screen 1
 */
void HGApp::BuildInternetConnectScreen()
{
    ActionScreen *screen;

    screen = new ActionScreen(this, 7);
    m_screens[0x32] = screen;
    screen->SetAction(0, new CreateInternetAction(m_net));
    screen->SetAction(1, new AppResultAction(this, 8));
    screen->SetAction(2, new IfFlagAction(this, 8, 0, new GotoScreenAction(this, 0x3b)));
    screen->SetAction(3, new IfFlagAction(this, 8, 1, new EndSessionAction(m_net)));
    screen->SetAction(4, new IfFlagAction(this, 8, 1, new SetStringAction(this, 0x13, g_textUnableToConnectToTheNetwork)));
    screen->SetAction(5, new IfFlagAction(this, 8, 1, new SetValueAction(this, 2, 1)));
    screen->SetAction(6, new IfFlagAction(this, 8, 1, new GotoScreenAction(this, 0x4a)));
}

/*
 * FUNCTION: HGSHELL 0x10161c82: screen 0x3b, the game servers: B59UNDER in B59SLIST's rectangle; the servers'
 * list ("name: rtt ms", the servers' records as the numbers), Accept (the selected server made the game server and
 * the sessions of type value 0xc listed, the lobby joined or made with this machine's player, the Internet lobby
 * 0x2d; enabled while a server is selected) and Cancel (the session destroyed, screen 1). On entering: the list
 * emptied and the servers listed again, then every 3.5 s; on leaving the list is no longer the session's.
 */
void HGApp::BuildServersScreen()
{
    PopupScreen *screen;
    ShellTextList *list;
    ShellButton *accept;
    ShellButton *cancel;
    ShellRect rect, inner, up, down, window;

    rect = Shell_PictureRect(0x51c);
    screen = new PopupScreen(this, &rect, 0x51b, -1, 3, 7);
    m_screens[0x3b] = screen;

    rect = Shell_PictureRect(0x51d);
    inner = Shell_PictureRect(0x525);
    up = Shell_PictureRect(0x51e);
    down = Shell_PictureRect(0x521);
    window = Shell_PictureRect(0x524);
    list = new ShellTextList(m_display, 0x51d, 0x51d, 0x51e, 0x51f, 0x520, 0x521, 0x522, 0x523, &rect, &inner, &up,
                             &down, 9, 0xfe, &window);
    screen->SetItem(0, list);

    rect = Shell_PictureRect(0x527);
    accept = new ShellButton(3, &rect, m_display, 0x526, 0x527, 0x528, 0x529, 1);
    accept->SetBinding(0, 8, new ServerChosenAction(m_net, list, this, 0xc), 0);
    accept->SetBinding(1, 8, new RejoinLobbyAction(m_net, this), 0);
    accept->SetBinding(2, 8, new GotoScreenAction(this, 0x2d), 0);
    screen->SetItem(1, accept);

    rect = Shell_PictureRect(0x52b);
    cancel = new ShellButton(2, &rect, m_display, 0x52a, 0x52b, 0x52c, 0x52d, 1);
    cancel->SetBinding(0, 8, new EndSessionAction(m_net), 0);
    cancel->SetBinding(1, 8, new GotoScreenAction(this, 1), 0);
    screen->SetItem(2, cancel);

    screen->SetBinding(0, 0, new ClearListAction(list), 0);
    screen->SetBinding(1, 0, new ListServersAction(m_net, list), 0);
    screen->SetBinding(2, 0, new SetTimerAction(m_display, 0x16, 3500), 0);
    screen->SetBinding(3, 1, new KillTimerAction(m_display, 0x16), 0);
    screen->SetBinding(4, 0x16, new ListServersAction(m_net, list), 0);
    screen->SetBinding(5, 0x21, new EnableIfDataAction(list, accept), 0);
    screen->SetBinding(6, 1, new DetachServersAction(m_net), 0);
}

/*
 * FUNCTION: HGSHELL 0x1015540d: screen 0x2d, the Internet lobby (B45UNDER): as the LAN lobby 0x24 (B45's art; value
 * 1 to 0x2d before Channel, Barracks, Build and Abort; the session list in format 0 and the chat line showing the
 * server and the channel), plus the war map with the war figures and the chosen pilot's territory, and the stats
 * server's figures for the pilot ('Q') at entering and every 5 s. Create and Join call dpGetAppVersion first (value
 * 0x10): when it succeeds, value 1 = 1 (Create) or 0 (Join), value 0x2b = 0, the patch question (string 0x13) on
 * 0x48; back from it (event 2), when value 0x2b is 0: "yes" (value 0x2a 1) downloads the update and quits,
 * "no" goes on with the Join (value 1 0) or the Create (value 1 1). The connection lost: "You have lost your
 * connection..." shown by 0x4a, which goes to 0x15 (Q5; 1.2: 0x3b).
 */
void HGApp::BuildInternetLobbyScreen()
{
    static const int pictures[8] = {0x39a, 0x39b, 0x39c, 0x39d, 0x39e, 0x39f, 0x3a0, 0x3a1};
    static const ShellRect figures[8] = {
        {0xd1, 0x110, 0xfb, 0x11d},  {0xd1, 0x120, 0xfb, 0x12d},  {0xd1, 0x130, 0xfb, 0x13d},
        {0xd1, 0x140, 0xfb, 0x14d},  {0x112, 0x110, 0x13f, 0x11d}, {0x112, 0x120, 0x13f, 0x12d},
        {0x112, 0x130, 0x13f, 0x13d}, {0x112, 0x140, 0x13f, 0x14d},
    };
    ItemScreen *screen;
    ShellButton *create;
    ShellButton *button;
    ShellButton *join;
    ShellLineList *players;
    ShellSessionList *sessions;
    ShellChatLine *chat;
    ShellTerritoryMap *map;
    ShellBoundItem *timer;
    ShellRect none = {0, 0, 0, 0};      /* 0x10003a20 */
    ShellRect rect, inner, up, bar, down, window;

    screen = new ItemScreen(this, 0x38d, -1, 0xb, 0x11);
    m_screens[0x2d] = screen;

    rect = Shell_PictureRect(0x3a3);
    create = new ShellButton(6, &rect, m_display, 0x3a2, 0x3a3, 0x3a4, 0x3a5, 1);
    create->SetBinding(0, 8, new AppVersionAction(this, m_net, 0x10), 0);
    create->SetBinding(1, 8, new IfValueAction(this, 0x10, 1, new SetValueAction(this, 1, 1)), 0);
    create->SetBinding(2, 8, new IfValueAction(this, 0x10, 1, new SetValueAction(this, 0x2b, 0)), 0);
    create->SetBinding(3, 8, new IfValueAction(this, 0x10, 1, new SetStringAction(this, 0x13,
                                               g_textThereIsANewPatchForHeavyGearWouldYouLike)), 0);
    create->SetBinding(4, 8, new IfValueAction(this, 0x10, 1, new PushScreenAction(this, 0x48)), 0);
    create->SetBinding(5, 8, new IfValueAction(this, 0x10, 0, new GotoScreenAction(this, 0x31)), 0);
    screen->SetItem(0, create);

    rect = Shell_PictureRect(0x398);
    inner = Shell_PictureRect(0x399);
    players = new ShellLineList(m_display, 0x398, 0x398, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner, &none,
                                &none, &none, 0, 9, 0xfe);
    screen->SetItem(1, players);

    rect = Shell_PictureRect(0x38e);
    inner = Shell_PictureRect(0x397);
    up = Shell_PictureRect(0x38f);
    bar = Shell_PictureRect(0x396);
    down = Shell_PictureRect(0x393);
    sessions = new ShellSessionList(m_display, 0x38e, 0x38e, 0x38f, 0x390, 0x391, 0x392, 0x392, 0x392, 0x393, 0x394,
                                    0x395, &rect, &inner, &up, &bar, &down, 4, 9, 0xfe, 7, 1, m_net, players, create,
                                    0);
    screen->SetItem(2, sessions);

    rect = Shell_PictureRect(0x3ab);
    button = new ShellButton(4, &rect, m_display, 0x3aa, 0x3ab, 0x3ac, 0x3ad, 1);      /* channel */
    button->SetBinding(0, 8, new CurrentKarmaAction(m_net, this, 0xd), 0);
    button->SetBinding(1, 8, new LeaveSessionAction(m_net), 0);
    button->SetBinding(2, 8, new SetValueAction(this, 1, 0x2d), 0);
    button->SetBinding(3, 8, new GotoScreenAction(this, 0x3c), 0);
    screen->SetItem(3, button);

    rect = Shell_PictureRect(0x3af);
    button = new ShellButton(2, &rect, m_display, 0x3ae, 0x3af, 0x3b0, 0x3b1, 1);      /* barracks */
    button->SetBinding(0, 8, new SetValueAction(this, 1, 0x2d), 0);
    button->SetBinding(1, 8, new GotoScreenAction(this, 3), 0);
    screen->SetItem(4, button);

    rect = Shell_PictureRect(0x3b3);
    button = new ShellButton(4, &rect, m_display, 0x3b2, 0x3b3, 0x3b4, 0x3b5, 1);      /* build */
    button->SetBinding(0, 8, new SetValueAction(this, 1, 0x2d), 0);
    button->SetBinding(1, 8, new SetValueAction(this, 5, 1), 0);
    button->SetBinding(2, 8, new PilotGearStringAction(this, 6), 0);
    button->SetBinding(3, 8, new GotoScreenAction(this, 7), 0);
    screen->SetItem(5, button);

    rect = Shell_PictureRect(0x3a7);
    join = new ShellButton(7, &rect, m_display, 0x3a6, 0x3a7, 0x3a8, 0x3a9, 1);
    join->SetBinding(0, 8, new AppVersionAction(this, m_net, 0x10), 0);
    join->SetBinding(1, 8, new IfValueAction(this, 0x10, 1, new SetValueAction(this, 1, 0)), 0);
    join->SetBinding(2, 8, new IfValueAction(this, 0x10, 1, new SetValueAction(this, 0x2b, 0)), 0);
    join->SetBinding(3, 8, new IfValueAction(this, 0x10, 1, new SetStringAction(this, 0x13,
                                             g_textThereIsANewPatchForHeavyGearWouldYouLike)), 0);
    join->SetBinding(4, 8, new IfValueAction(this, 0x10, 1, new PushScreenAction(this, 0x48)), 0);
    join->SetBinding(5, 8, new IfValueAction(this, 0x10, 0, new SelectedKarmaAction(this, sessions, 0xd)), 0);
    join->SetBinding(6, 8, new IfValueAction(this, 0x10, 0, new JoinSessionAction(this, m_net, 0xd, 0x45, 0x2f)), 0);
    screen->SetItem(6, join);

    rect = Shell_PictureRect(0x3b7);
    button = new ShellButton(4, &rect, m_display, 0x3b6, 0x3b7, 0x3b8, 0x3b9, 1);      /* abort */
    button->SetBinding(0, 8, new LeaveSessionAction(m_net), 0);
    button->SetBinding(1, 8, new SetValueAction(this, 1, 0x2d), 0);
    button->SetBinding(2, 8, new EndSessionAction(m_net), 0);
    button->SetBinding(3, 8, new GotoScreenAction(this, 1), 0);
    screen->SetItem(7, button);

    rect = Shell_PictureRect(0x3ba);
    inner = Shell_PictureRect(0x3c4);
    up = Shell_PictureRect(0x3bb);
    bar = Shell_PictureRect(0x3c3);
    down = Shell_PictureRect(0x3bf);
    window = Shell_PictureRect(0x3c2);
    chat = new ShellChatLine(m_display, 0x3ba, 0x3ba, 0x3bb, 0x3bc, 0x3bd, 0x3be, 0x3be, 0x3be, 0x3bf, 0x3c0, 0x3c1,
                             &rect, &inner, &up, &bar, &down, 4, &window, 9, 0xfe, 1, this, m_net, 0x24, 0x27, 1,
                             0x28, 1);
    screen->SetItem(8, chat);

    rect = Shell_PictureRect(0x3c5);
    map = new ShellTerritoryMap(m_display, &rect, "B45_BASE", "B45NORTH", "B45SOUTH", 0x3c6);
    screen->SetItem(9, map);

    timer = new ShellBoundItem(10, &none);
    timer->SetBinding(0, 0, new SetTimerAction(m_display, 0x16, 5000), 0);
    timer->SetBinding(1, 1, new KillTimerAction(m_display, 0x16), 0);
    timer->SetBinding(2, 0x16, new EnumSessionsAction(m_net, this, 0xc), 0);
    timer->SetBinding(3, 0x16, new FillSessionsAction(m_net, sessions, 8), 0);
    timer->SetBinding(4, 0x16, new CookieStatsAction(this), 0);
    timer->SetBinding(5, 0x16, new WarFiguresAction(this, pictures, figures, 9, 0xfe), 0);
    timer->SetBinding(6, 0x16, new TerritoryAction(this, map, 0x1a), 0);
    timer->SetBinding(7, 0x16, new IfLostAction(m_net, 1, new SetStringAction(this, 0x13,
                                                g_textYouHaveLostYourConnectionToTheServerPlea)), 0);
    timer->SetBinding(8, 0x16, new IfLostAction(m_net, 1, new SetValueAction(this, 2, 0x15)), 0);  /* Q5: 1.2 0x3b */
    timer->SetBinding(9, 0x16, new IfLostAction(m_net, 1, new GotoScreenAction(this, 0x4a)), 0);
    screen->SetItem(10, timer);

    screen->SetBinding(0, 0, new SetValueAction(this, 0, 0x27), 0);
    screen->SetBinding(1, 0, new IfValueAction(this, 0x25, 1, new ClearListAction(chat)), 0);
    screen->SetBinding(2, 0, new AttachChatAction(m_net, chat), 0);
    screen->SetBinding(3, 0, new SetValueAction(this, 0x25, 1), 0);
    screen->SetBinding(4, 0, new EnumSessionsAction(m_net, this, 0xc), 0);
    screen->SetBinding(5, 0, new FillSessionsAction(m_net, sessions, 8), 0);
    screen->SetBinding(6, 0, new CookieStatsAction(this), 0);
    screen->SetBinding(7, 0, new WarFiguresAction(this, pictures, figures, 9, 0xfe), 0);
    screen->SetBinding(8, 0, new TerritoryAction(this, map, 0x1a), 0);
    screen->SetBinding(9, 0x13, new ScrollListAction(sessions, 1), 0x26);
    screen->SetBinding(10, 0x13, new ScrollListAction(sessions, 0), 0x28);
    screen->SetBinding(0xb, 0x21, new EnableIfSelectedAction(sessions, join), 0);
    screen->SetBinding(0xc, 0, new SetValueAction(this, 0x24, 0), 0);
    screen->SetBinding(0xd, 2, new IfValuesAction(this, 0x2b, 0, 0x2a, 1, new DownloadUpdateAction(this, m_display,
                                                                                                    m_net)), 0);
    screen->SetBinding(0xe, 2, new IfValuesAction(this, 0x2b, 0, 0x2a, 0, new IfValueAction(this, 1, 0,
                                                  new SelectedKarmaAction(this, sessions, 0xd))), 0);
    screen->SetBinding(0xf, 2, new IfValuesAction(this, 0x2b, 0, 0x2a, 0, new IfValueAction(this, 1, 0,
                                                  new JoinSessionAction(this, m_net, 0xd, 0x45, 0x2f))), 0);
    screen->SetBinding(0x10, 2, new IfValuesAction(this, 0x2b, 0, 0x2a, 0, new IfValueAction(this, 1, 1,
                                                   new GotoScreenAction(this, 0x31))), 0);
    screen->SetDefaultFocus(chat);
}
#endif

/* ---------------------------------------------------------------- modem / serial */

#if 0 /* MODEM/SERIAL: screens 0x17 (the modem), 0x1c (the null modem), 0x18 (the host's room) and 0x19 (a guest's
         room) and their actions. Not reachable: screen 0x15 lists only the transports HgNet reports (IPX). To
         enable: HgNet must report "Modem" and "Null Modem" transports and take ANET's commInitReq_t (phone number,
         init string, port, baud, dialing method) in HgNet_Create; ShellNet's MODEM/SERIAL blocks are compiled with
         them; HGApp::Goto must take the -1 of 0x1001b142's modem / serial screens (Q14: converted as 1.2; Goto
         indexes its screens with it). */

/* 0x10257eb8: the ports' names (made at start, 0x1012b0a1 ..) */
static const HgString g_netPorts[4] = {
    HgString("COMM1", 0), HgString("COMM2", 0), HgString("COMM3", 0), HgString("COMM4", 0),
};

/* 0x10257c28: the dialing methods' names (made at start, 0x1012b135 ..) */
static const HgString g_netDialing[2] = {
    HgString("Pulse", 0), HgString("Tone", 0),
};

/* 0x101a7280 (0x10018d9e) and its copy 0x101a7550 (0x10019062): the network results' texts, 0x28 bytes each */
static const char g_netResultTexts[18][0x28] = {
    "CONNECTED", "OUT OF MEMORY", "EMPTY???", "FULL???", "BAD PACKET SIZE", "BAD???", "NOT CONNECTED",
    "ALREADY CONNECTED", "BUG IN ACTIVELINK", "BUSY SIGNAL", "NO ANSWER", "NO DIAL TONE", "NO RESPONSE",
    "NETWORK NOT PRESENT", "BAD VERSION OF COMMDLL", "NETWORK NOT RESPONDING", "HOST NOT RESPONDING", "",
};

/* the text of a network result: empty past the table (1.2 read past it: HgNet's results go up to 24) */
static HgString ResultText(int result)
{
    return HgString(result >= 0 && result < 18 ? g_netResultTexts[result] : "", g_shellLanguage);
}

/* FUNCTION: HGSHELL 0x10022988 */
ClearTextAction::ClearTextAction(ShellTextItem *item) : m_item(item) {}

/* FUNCTION: HGSHELL 0x100229ce: the item's 0x100143b2 (its text emptied) */
void ClearTextAction::Run()
{
    if (m_enabled != 0)
        m_item->SetText(HgString());
}

/* FUNCTION: HGSHELL 0x10018b3d */
ModemAnswerAction::ModemAnswerAction(ShellNet *net, ShellApp *app, int portValue, int resultValue)
    : m_net(net), m_app(app), m_portValue(portValue), m_resultValue(resultValue)
{
}

/* FUNCTION: HGSHELL 0x10018b9e */
void ModemAnswerAction::Run()
{
    if (m_enabled == 0)
        return;
    m_net->SetPort(m_app->Value(m_portValue));
    m_net->SetModemInit(HgString("ATZA", 0));
    m_net->SetPhone(HgString());
    m_app->SetValue(m_resultValue, m_net->Create(2));
}

/* FUNCTION: HGSHELL 0x100188e3 */
ModemDialAction::ModemDialAction(ShellNet *net, ShellApp *app, int phoneString, int portValue, int dialingValue,
                                 int resultValue)
    : m_net(net), m_app(app), m_phoneString(phoneString), m_portValue(portValue), m_dialingValue(dialingValue),
      m_resultValue(resultValue)
{
}

/* FUNCTION: HGSHELL 0x10018956 */
void ModemDialAction::Run()
{
    if (m_enabled == 0)
        return;
    m_net->SetPort(m_app->Value(m_portValue));
    m_net->SetPhone(*m_app->String(m_phoneString));
    m_net->SetModemInit(HgString("ATZ", 0));
    m_net->SetDialing(m_app->Value(m_dialingValue));
    m_app->SetValue(m_resultValue, m_net->Create(2));
}

/* FUNCTION: HGSHELL 0x10018cb2 */
ModemResultTextAction::ModemResultTextAction(ShellApp *app, int resultValue, int string)
    : m_app(app), m_resultValue(resultValue), m_string(string)
{
}

/* FUNCTION: HGSHELL 0x10018d9e */
void ModemResultTextAction::Run()
{
    if (m_enabled != 0)
        m_app->SetString(m_string, ResultText(m_app->Value(m_resultValue)));
}

/* the side's group joined, waited for without a limit (the loop of 0x100d3bfe and of 0x100d3f4e's two join paths, as 1.2; the
 * group id starts at 0: 1.2 left it unset, as JoinGameAction) */
static void JoinSideGroup(ShellNet *net, int faction)
{
    uint16_t group = 0;

    for (;;) {
        net->EnumGroups();
        if (faction == 1 && net->GroupByName(&g_joinCncsForces, &group) == 0)
            continue;
        if (faction != 0)
            break;
        if (net->GroupByName(&g_joinAstForces, &group) != 0)
            break;
    }
    net->JoinGroup(group);
}

/* FUNCTION: HGSHELL 0x100d3b9d */
ModemJoinAction::ModemJoinAction(HGApp *app, int nameString, int typeValue, int resultValue)
    : m_app(app), m_nameString(nameString), m_resultValue(resultValue), m_typeValue(typeValue)
{
}

/* FUNCTION: HGSHELL 0x100d3bfe (the clock is the C library's, in ms) */
void ModemJoinAction::Run()
{
    ShellNet *net;
    ShellPilot *pilot;
    clock_t start;
    int waited;
    int joined;

    if (m_enabled == 0)
        return;
    net = m_app->Net();
    pilot = m_app->Pilot();
    start = clock();
    waited = 0;
    for (;;) {
        joined = net->JoinByName(m_app->String(m_nameString));
        if (joined != 0 || waited > 4999)
            break;
        net->EnumSessions((int16_t)m_app->Value(m_typeValue));
        waited = (int)(clock() - start);
    }
    if (joined != 0) {
        net->CreatePilotPlayer(pilot, 0);
        JoinSideGroup(net, pilot->Faction());
    }
}

/* FUNCTION: HGSHELL 0x10018ecb */
SerialConnectAction::SerialConnectAction(ShellNet *net, ShellApp *app, int portValue, int resultValue)
    : m_net(net), m_app(app), m_portValue(portValue), m_resultValue(resultValue)
{
}

/* FUNCTION: HGSHELL 0x10018f2c */
void SerialConnectAction::Run()
{
    if (m_enabled == 0)
        return;
    m_net->SetPort(m_app->Value(m_portValue));
    m_net->SetModemInit(HgString("ATZ", 0));
    m_app->SetValue(m_resultValue, m_net->Create(3));
}

/* FUNCTION: HGSHELL 0x1001900a */
SerialResultTextAction::SerialResultTextAction(ShellApp *app, int resultValue, int string)
    : m_app(app), m_resultValue(resultValue), m_string(string)
{
}

/* FUNCTION: HGSHELL 0x10019062 */
void SerialResultTextAction::Run()
{
    if (m_enabled != 0)
        m_app->SetString(m_string, ResultText(m_app->Value(m_resultValue)));
}

/* FUNCTION: HGSHELL 0x100d3edb */
SerialNegotiateAction::SerialNegotiateAction(ShellNet *net, HGApp *app, int typeValue, int maxValue, int nameString,
                                             int resultValue)
    : m_net(net), m_app(app), m_typeValue(typeValue), m_maxValue(maxValue), m_nameString(nameString),
      m_resultValue(resultValue)
{
}

/* FUNCTION: HGSHELL 0x100d3f4e (the clock is the C library's, in ms; 1.2 also counted the listings, never read) */
void SerialNegotiateAction::Run()
{
    HgNetSession session;
    ShellPilot *pilot;
    clock_t start;
    int16_t type;
    int joined;
    int sessions;
    int players;
    int elapsed;
    uint16_t cncsGroup;
    uint16_t astGroup;
    int faction;

    if (m_enabled == 0)
        return;
    type = (int16_t)m_app->Value(m_typeValue);
    pilot = m_app->Pilot();
    joined = 0;
    start = clock();
    do {        /* for 3 s: any listed session joined */
        m_net->EnumSessions(type);
        sessions = m_net->SessionCount();
        for (int i = 0; joined == 0 && i < sessions; i++) {
            m_net->Session(i, &session);
            joined = m_net->JoinByKarma(session.karma);
        }
        elapsed = (int)(clock() - start);
    } while (elapsed < 3000 && joined == 0);
    if (joined != 0) {
        m_net->CreatePilotPlayer(pilot, 0);
        JoinSideGroup(m_net, pilot->Faction());
        return;
    }
    m_net->CreateGame(type, (int16_t)m_app->Value(m_maxValue), m_app->String(m_nameString), 0);
    m_net->CreatePilotPlayer(pilot, 1);
    m_net->CreateGroup(m_app->String(10), &cncsGroup);
    m_net->CreateGroup(m_app->String(9), &astGroup);
    faction = pilot->Faction();
    if (faction == 1)
        m_net->JoinGroup(cncsGroup);
    else if (faction == 0)
        m_net->JoinGroup(astGroup);
    sessions = 0;
    start = clock();
    do {        /* up to 20 s for the other machine: in this session, or a second listed session */
        players = m_net->PlayerCount();
        if (players < 2) {
            m_net->EnumSessions(type);
            sessions = m_net->SessionCount();
        }
        elapsed = (int)(clock() - start);
    } while (elapsed < 20000 && sessions < 2 && players < 2);
    if (sessions == 2 && players < 2) {
        int16_t own = m_net->SessionKarma();
        int16_t first;
        int16_t best;

        m_net->Session(0, &session);
        first = session.karma;
        m_net->Session(1, &session);
        best = first > session.karma ? first : session.karma;      /* 0x1008f240 */
        if (own < best) {       /* the lower karma leaves and joins the other's session */
            int tries = 0;

            joined = 0;
            do {
                m_net->Close();
                joined = m_net->JoinByKarma(best);
                if (joined != 0)
                    m_net->CreatePilotPlayer(m_app->Pilot(), 0);
                tries++;
            } while (joined == 0 && tries < 10);
            if (joined != 0)
                JoinSideGroup(m_net, pilot->Faction());
        }
    } else if (players < 2) {   /* nobody came */
        m_net->Close();
        m_net->Destroy();
        m_app->SetValue(m_resultValue, 0x10);
    }
}

/* FUNCTION: HGSHELL 0x100de60d */
RoomByHostAction::RoomByHostAction(ShellNet *net, HGApp *app, int hostScreen, int guestScreen)
    : m_app(app), m_net(net), m_hostScreen(hostScreen), m_guestScreen(guestScreen)
{
}

/* FUNCTION: HGSHELL 0x100de66e */
void RoomByHostAction::Run()
{
    if (m_enabled == 0)
        return;
    if (m_net->IsRoomHost() == 0)
        m_app->Goto(m_guestScreen);
    else
        m_app->Goto(m_hostScreen);
}

/*
 * FUNCTION: HGSHELL 0x1014ab94: screen 0x17, the modem: B23UNDER in B23DIALD's rectangle; the phone number (up to 50
 * bytes; the focus), the status line, Cancel (screen 1), the port (COMM1 .. COMM4) and the dialing method (Pulse /
 * Tone), Answer ("WAITING...", the modem made to answer, the result shown; on 0 the game "MODEMGAME" joined (5 s)
 * and a guest's room 0x19) and Dial ("DIALING...", the number dialed, the result shown, value 0x1b (games to play)
 * 100000; on 0 the game "MODEMGAME" made with this machine's player as its host, the host's room 0x18; enabled while
 * the number holds more than spaces). On entering: value 0x24 to 0, the status line emptied.
 */
void HGApp::BuildModemScreen()
{
    PopupScreen *screen;
    ShellEditText *phone;
    ShellTextItem *status;
    ShellButton *button;
    ShellSpin *port;
    ShellSpin *dialing;
    ShellButton *answer;
    ShellButton *dial;
    ShellRect rect, text, left, right;

    rect = Shell_PictureRect(0x2b5);
    screen = new PopupScreen(this, &rect, 0x2b4, -1, 7, 3);
    m_screens[0x17] = screen;

    rect = Shell_PictureRect(0x2c2);
    text = Shell_PictureRect(0x2c3);
    phone = new ShellEditText(m_display, &rect, &text, 0x2c2, 0x2c2, 9, 0xfe, HgString(), 0x32);
    screen->SetItem(0, phone);

    rect = Shell_PictureRect(0x2c4);
    text = Shell_PictureRect(0x2c5);
    status = new ShellTextItem(m_display, 0x2c4, &rect, &text, 9, 0xfe);
    screen->SetItem(1, status);

    rect = Shell_PictureRect(0x2bf);
    button = new ShellButton(1, &rect, m_display, 0x2be, 0x2bf, 0x2c0, 0x2c1, 1);      /* cancel */
    button->SetBinding(0, 8, new GotoScreenAction(this, 1), 0);
    screen->SetItem(2, button);

    rect = Shell_PictureRect(0x2c6);
    text = Shell_PictureRect(0x2cd);
    left = Shell_PictureRect(0x2c7);
    right = Shell_PictureRect(0x2ca);
    port = new ShellSpin(&rect, m_display, 0x2c6, 0x2c6, 0x2c7, 0x2c8, 0x2c9, 0x2ca, 0x2cb, 0x2cc, &text, &left,
                         &right, HgString(), HgString(), 9, 0xfe);
    for (int i = 0; i < 4; i++)
        port->Add(g_netPorts[i], i);
    port->SelectData(0);
    screen->SetItem(3, port);

    rect = Shell_PictureRect(0x2ce);
    text = Shell_PictureRect(0x2d5);
    left = Shell_PictureRect(0x2cf);
    right = Shell_PictureRect(0x2d2);
    dialing = new ShellSpin(&rect, m_display, 0x2ce, 0x2ce, 0x2cf, 0x2d0, 0x2d1, 0x2d2, 0x2d3, 0x2d4, &text, &left,
                            &right, HgString(), HgString(), 9, 0xfe);
    for (int i = 0; i < 2; i++)
        dialing->Add(g_netDialing[i], i);
    dialing->SelectData(0);
    screen->SetItem(4, dialing);

    rect = Shell_PictureRect(0x2bb);
    answer = new ShellButton(0xb, &rect, m_display, 0x2ba, 0x2bb, 0x2bc, 0x2bd, 1);
    answer->SetBinding(0, 8, new SpinValueAction(this, port, 9), 0);
    answer->SetBinding(1, 8, new SetStringAction(this, 7, HgString("WAITING...", g_shellLanguage)), 0);
    answer->SetBinding(2, 8, new TextFromStringAction(status, this, 7), 0);
    answer->SetBinding(3, 8, new PresentAction(m_display), 0);
    answer->SetBinding(4, 8, new ModemAnswerAction(m_net, this, 9, 8), 0);
    answer->SetBinding(5, 8, new ModemResultTextAction(this, 8, 7), 0);
    answer->SetBinding(6, 8, new TextFromStringAction(status, this, 7), 0);
    answer->SetBinding(7, 8, new SetStringAction(this, 0xe, HgString("MODEMGAME", 0)), 0);
    answer->SetBinding(8, 8, new IfZeroAction(this, 8, new EnumSessionsAction(m_net, this, 0xc)), 0);
    answer->SetBinding(9, 8, new IfZeroAction(this, 8, new ModemJoinAction(this, 0xe, 0xc, 8)), 0);
    answer->SetBinding(10, 8, new IfZeroAction(this, 8, new GotoScreenAction(this, 0x19)), 0);
    screen->SetItem(5, answer);

    rect = Shell_PictureRect(0x2b7);
    dial = new ShellButton(0xe, &rect, m_display, 0x2b6, 0x2b7, 0x2b8, 0x2b9, 1);
    dial->SetBinding(0, 8, new StringFromEditAction(this, phone, 8), 0);
    dial->SetBinding(1, 8, new SpinValueAction(this, port, 9), 0);
    dial->SetBinding(2, 8, new SpinValueAction(this, dialing, 10), 0);
    dial->SetBinding(3, 8, new SetStringAction(this, 7, HgString("DIALING...", g_shellLanguage)), 0);
    dial->SetBinding(4, 8, new TextFromStringAction(status, this, 7), 0);
    dial->SetBinding(5, 8, new PresentAction(m_display), 0);
    dial->SetBinding(6, 8, new ModemDialAction(m_net, this, 8, 9, 10, 8), 0);
    dial->SetBinding(7, 8, new ModemResultTextAction(this, 8, 7), 0);
    dial->SetBinding(8, 8, new TextFromStringAction(status, this, 7), 0);
    dial->SetBinding(9, 8, new SetStringAction(this, 0xe, HgString("MODEMGAME", 0)), 0);
    dial->SetBinding(10, 8, new SetValueAction(this, 0x1b, 100000), 0);
    dial->SetBinding(0xb, 8, new SetMissionsLeftAction(this, 0x1b), 0);
    dial->SetBinding(0xc, 8, new IfZeroAction(this, 8, new CreateGameAction(m_net, this, 0xc, 0xe, 0xe, -1)), 0);
    dial->SetBinding(0xd, 8, new IfZeroAction(this, 8, new GotoScreenAction(this, 0x18)), 0);
    screen->SetItem(6, dial);

    screen->SetBinding(0, 0, new SetValueAction(this, 0x24, 0), 0);
    screen->SetBinding(1, 0, new ClearTextAction(status), 0);
    screen->SetBinding(2, 0x21, new EnableIfTextAction(phone, dial), 0);
    screen->SetDefaultFocus(phone);
}

/*
 * FUNCTION: HGSHELL 0x101501fd: screen 0x1c, the null modem: B28UNDER in B28CNCTD's rectangle; the status line, the
 * port (COMM1 .. COMM4), Connect ("CONNECTING...", the null modem connected, the result shown; on 0 "ENTERING
 * BRIEFING...", the negotiation (one machine hosts "MODEMGAME", the other joins), the result shown, the host's room
 * 0x18 or a guest's room 0x19; on the button's entering: string 0xe "MODEMGAME", value 0x1b (games to play) 100000)
 * and Cancel (screen 1). On entering: the status line emptied.
 */
void HGApp::BuildSerialScreen()
{
    PopupScreen *screen;
    ShellTextItem *status;
    ShellSpin *port;
    ShellButton *connect;
    ShellButton *cancel;
    ShellRect rect, text, left, right;

    rect = Shell_PictureRect(0x336);
    screen = new PopupScreen(this, &rect, 0x335, -1, 4, 1);
    m_screens[0x1c] = screen;

    rect = Shell_PictureRect(0x33f);
    text = Shell_PictureRect(0x340);
    status = new ShellTextItem(m_display, 0x33f, &rect, &text, 9, 0xfe);
    screen->SetItem(0, status);

    rect = Shell_PictureRect(0x341);
    text = Shell_PictureRect(0x348);
    left = Shell_PictureRect(0x342);
    right = Shell_PictureRect(0x345);
    port = new ShellSpin(&rect, m_display, 0x341, 0x341, 0x342, 0x343, 0x344, 0x345, 0x346, 0x347, &text, &left,
                         &right, HgString(), HgString(), 9, 0xfe);
    for (int i = 0; i < 4; i++)
        port->Add(g_netPorts[i], i);
    screen->SetItem(1, port);

    rect = Shell_PictureRect(0x338);
    connect = new ShellButton(0x11, &rect, m_display, 0x337, 0x338, 0x339, 0x33a, 1);
    connect->SetBinding(0, 8, new SpinValueAction(this, port, 9), 0);
    connect->SetBinding(1, 8, new SetStringAction(this, 7, HgString("CONNECTING...", g_shellLanguage)), 0);
    connect->SetBinding(2, 8, new TextFromStringAction(status, this, 7), 0);
    connect->SetBinding(3, 8, new PresentAction(m_display), 0);
    connect->SetBinding(4, 8, new SerialConnectAction(m_net, this, 9, 8), 0);
    connect->SetBinding(5, 8, new SerialResultTextAction(this, 8, 7), 0);
    connect->SetBinding(6, 8, new TextFromStringAction(status, this, 7), 0);
    connect->SetBinding(7, 8, new PresentAction(m_display), 0);
    connect->SetBinding(8, 0, new SetStringAction(this, 0xe, HgString("MODEMGAME", 0)), 0);
    connect->SetBinding(9, 0, new SetValueAction(this, 0x1b, 100000), 0);
    connect->SetBinding(10, 0, new SetMissionsLeftAction(this, 0x1b), 0);
    connect->SetBinding(0xb, 8, new IfZeroAction(this, 8, new SetStringAction(this, 7,
                                                 HgString("ENTERING BRIEFING...", g_shellLanguage))), 0);
    connect->SetBinding(0xc, 8, new IfZeroAction(this, 8, new TextFromStringAction(status, this, 7)), 0);
    connect->SetBinding(0xd, 8, new IfZeroAction(this, 8, new SerialNegotiateAction(m_net, this, 0xc, 0xe, 0xe, 8)), 0);
    connect->SetBinding(0xe, 8, new SerialResultTextAction(this, 8, 7), 0);
    connect->SetBinding(0xf, 8, new TextFromStringAction(status, this, 7), 0);
    connect->SetBinding(0x10, 8, new IfZeroAction(this, 8, new RoomByHostAction(m_net, this, 0x18, 0x19)), 0);
    screen->SetItem(2, connect);

    rect = Shell_PictureRect(0x33c);
    cancel = new ShellButton(1, &rect, m_display, 0x33b, 0x33c, 0x33d, 0x33e, 1);
    cancel->SetBinding(0, 8, new GotoScreenAction(this, 1), 0);
    screen->SetItem(3, cancel);

    screen->SetBinding(0, 0, new ClearTextAction(status), 0);
}

/*
 * FUNCTION: HGSHELL 0x1014c40b: screen 0x18, the host's room of a modem / serial game (B24UNDER): as the host's room
 * 0x2e (the side lists' outer items over 0x2e's rectangles, B46FINNR / B46EINNR, and the mission spinner's over
 * B46M_LTR, as 1.2), without the team-chat toggle, Reject and the lost-connection check; Abort leaves and destroys
 * the session and goes to screen 1; Launch sends the launch and writes NMSAVE.CFG (no Launch check on its own item);
 * the AI is sent on entering; the timer runs every 750 ms.
 */
void HGApp::BuildModemHostRoomScreen()
{
    ItemScreen *screen;
    ShellPlayerList *friends;
    ShellPlayerList *enemies;
    ShellProxyItem *friendsInner;
    ShellProxyItem *friendsOuter;
    ShellProxyItem *enemiesInner;
    ShellProxyItem *enemiesOuter;
    ShellButton *button;
    ShellChatLine *chat;
    ShellGearView *view;
    ShellLaunchButton *launch;
    ShellTextItem *title;
    ShellSpin *types;
    ShellProxyItem *typesProxy;
    ShellGearList *gears;
    ShellProxyItem *gearsProxy;
    PeriodicAction *turn;
    PeriodicAction *redraw;
    ShellRect none = {0, 0, 0, 0};      /* 0x10003a20 */
    ShellRect rect, inner, up, bar, down, window, level, squad, text, left, right;

    screen = new ItemScreen(this, 0x2d6, 2, 0xf, 0x1e);
    m_screens[0x18] = screen;

    rect = Shell_PictureRect(0x2d7);
    inner = Shell_PictureRect(0x2d8);
    level = Shell_PictureRect(0x2da);
    squad = Shell_PictureRect(0x2d9);
    friends = new ShellPlayerList(m_display, m_net, 0x2d7, 0x2d7, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner,
                                  &none, &none, &none, 0, 9, 0xfa, 0xfe, 0xfe, 7, 1, 1, 1, 1, &level, &squad);
    friends->SetSize(4);
    friends->SetAiOffText(HgString("AI Player (disabled)", g_shellLanguage));
    friends->SetAiOnText(HgString("AI Player (enabled)", g_shellLanguage));

    rect = Shell_PictureRect(0x2db);
    inner = Shell_PictureRect(0x2dc);
    level = Shell_PictureRect(0x2dd);
    enemies = new ShellPlayerList(m_display, m_net, 0x2db, 0x2db, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner,
                                  &none, &none, &none, 0, 9, 0xfa, 0xfe, 0xfe, 7, 1, 0, 1, 0, &level, &level);
    enemies->SetSize(4);
    enemies->SetAiOffText(HgString("AI Player (disabled)", g_shellLanguage));
    enemies->SetAiOnText(HgString("AI Player (enabled)", g_shellLanguage));

    rect = Shell_PictureRect(0x2d7);
    friendsInner = new ShellProxyItem(friends, 1, &rect, 1);
    friendsInner->SetBinding(0, 8, new SelectListAction(enemies, -1), 0);
    rect = Shell_PictureRect(0x3cb);    /* 1.2 takes the IPX host's room's rectangle (B46FINNR) here */
    friendsOuter = new ShellProxyItem(friendsInner, 1, &rect, 0);
    friendsOuter->SetBinding(0, 8, new AiChangedAction(m_net, friends, enemies), 0);
    screen->SetItem(0, friendsOuter);
    screen->SetItem(1, friendsInner);

    rect = Shell_PictureRect(0x2db);
    enemiesInner = new ShellProxyItem(enemies, 1, &rect, 1);
    enemiesInner->SetBinding(0, 8, new SelectListAction(friends, -1), 0);
    rect = Shell_PictureRect(0x3cf);    /* 1.2: B46EINNR */
    enemiesOuter = new ShellProxyItem(enemiesInner, 1, &rect, 0);
    enemiesOuter->SetBinding(0, 8, new AiChangedAction(m_net, friends, enemies), 0);
    screen->SetItem(2, enemiesOuter);
    screen->SetItem(3, enemiesInner);
    screen->SetItem(4, friends);
    screen->SetItem(5, enemies);

    rect = Shell_PictureRect(0x2e3);
    button = new ShellButton(3, &rect, m_display, 0x2e2, 0x2e3, 0x2e4, 0x2e5, 1);       /* abort */
    button->SetBinding(0, 8, new LeaveSessionAction(m_net), 0);
    button->SetBinding(1, 8, new EndSessionAction(m_net), 0);
    button->SetBinding(2, 8, new GotoScreenAction(this, 1), 0);
    screen->SetItem(6, button);

    rect = Shell_PictureRect(0x2f9);
    inner = Shell_PictureRect(0x302);
    up = Shell_PictureRect(0x2fa);
    bar = Shell_PictureRect(0x301);
    down = Shell_PictureRect(0x2fe);
    window = Shell_PictureRect(0x303);
    chat = new ShellChatLine(m_display, 0x2f9, 0x2f9, 0x2fa, 0x2fb, 0x2fc, 0x2fd, 0x2fd, 0x2fd, 0x2fe, 0x2ff, 0x300,
                             &rect, &inner, &up, &bar, &down, 4, &window, 9, 0xfe, 1, this, m_net, 0x24, 0x27, 1,
                             0x28, 0);
    screen->SetItem(7, chat);

    rect = Shell_PictureRect(0x2f0);
    view = new ShellGearView(this, &rect, 0x2f0, ShellEngine_Camera(), ShellEngine_ScreenRect(),
                             ShellEngine_RenderOptions(), ShellEngine_ScreenSizes(), 0.0f, 50.0f, 500.0f, 9, 0xfe, 7);
    screen->SetItem(8, view);

    rect = Shell_PictureRect(0x2df);
    launch = new ShellLaunchButton(1, &rect, m_display, 0x2de, 0x2df, 0x2e0, 0x2e1, view, 0x17, 400);
    launch->SetBinding(0, 8, new LaunchGameAction(m_net), 0);
    screen->SetItem(9, launch);

    rect = Shell_PictureRect(0x2ee);
    text = Shell_PictureRect(0x2ef);
    title = new ShellTextItem(m_display, 0x2ee, &rect, &text, 9, 0xfe);
    screen->SetItem(10, title);

    rect = Shell_PictureRect(0x2e6);
    text = Shell_PictureRect(0x2ed);
    left = Shell_PictureRect(0x2e7);
    right = Shell_PictureRect(0x2ea);
    types = new ShellSpin(&rect, m_display, 0x2e6, 0x2e6, 0x2e7, 0x2e8, 0x2e9, 0x2ea, 0x2eb, 0x2ec, &text, &left,
                          &right, HgString(), HgString(), 9, 0xfe);
    rect = Shell_PictureRect(0x3e0);    /* 1.2: B46M_LTR */
    typesProxy = new ShellProxyItem(types, 3, &rect, 0);
    typesProxy->SetBinding(0, 8, new SpinValueAction(this, types, 0x17), 0);
    typesProxy->SetBinding(1, 8, new RoomMissionAction(this, 0x15, 0x17, 0x18, 0x19), 0);
    typesProxy->SetBinding(2, 8, new BriefingTitleAction(this, title), 0);
    screen->SetItem(0xb, typesProxy);
    screen->SetItem(0xc, types);

    rect = Shell_PictureRect(0x2f1);
    text = Shell_PictureRect(0x2f2);
    left = Shell_PictureRect(0x2f3);
    right = Shell_PictureRect(0x2f6);
    gears = new ShellGearList(&rect, this, 0x2f1, 0x2f1, 0x2f3, 0x2f4, 0x2f5, 0x2f6, 0x2f7, 0x2f8, &text, &left,
                              &right, 9, 0xfe, 0);
    gearsProxy = new ShellProxyItem(gears, 8, &rect, 0);
    gearsProxy->SetBinding(0, 0x13, new GearNameStringAction(this, 5, gears), 0);
    gearsProxy->SetBinding(1, 0x13, new GearFileStringAction(this, 6, gears), 0);
    gearsProxy->SetBinding(2, 0x13, new ReloadGearAction(this, view, 6), 0);
    gearsProxy->SetBinding(3, 0x13, new LaunchEnableAction(this, launch, gears), 0);
    gearsProxy->SetBinding(4, 8, new GearNameStringAction(this, 5, gears), 0);
    gearsProxy->SetBinding(5, 8, new GearFileStringAction(this, 6, gears), 0);
    gearsProxy->SetBinding(6, 8, new ReloadGearAction(this, view, 6), 0);
    gearsProxy->SetBinding(7, 8, new LaunchEnableAction(this, launch, gears), 0);
    screen->SetItem(0xd, gearsProxy);
    screen->SetItem(0xe, gears);

    screen->SetBinding(0, 0, new SetValueAction(this, 0x17, -1), 0);
    screen->SetBinding(1, 0, new SetValueAction(this, 0, 0x27), 0);
    screen->SetBinding(2, 0, new PriorityValueAction(this, 0x18), 0);
    screen->SetBinding(3, 0, new RandomValueAction(this, 0x15), 0);
    screen->SetBinding(4, 0, new PilotGearStringAction(this, 6), 0);
    screen->SetBinding(5, 0, new FillGearsAction(gears), 0);
    screen->SetBinding(6, 0, new SelectGearAction(this, 6, gears), 0);
    screen->SetBinding(7, 0, new GearNameStringAction(this, 5, gears), 0);
    screen->SetBinding(8, 0, new GearFileStringAction(this, 6, gears), 0);
    screen->SetBinding(9, 0, new LoadGearAction(this, view, 6), 0);
    screen->SetBinding(10, 0, new MissionTypesAction(this, types), 0);
    screen->SetBinding(0xb, 0, new SpinValueAction(this, types, 0x17), 0);
    screen->SetBinding(0xc, 0, new RoomMissionAction(this, 0x15, 0x17, 0x18, 0x19), 0);
    screen->SetBinding(0xd, 0, new BriefingTitleAction(this, title), 0);
    screen->SetBinding(0xe, 0, new AiChangedAction(m_net, friends, enemies), 0);
    screen->SetBinding(0xf, 0x21, new GearFileToNetAction(m_net, gears), 0);
    {
        ShellAction *titleAction = new BriefingTitleAction(this, title);
        ShellAction *missionAction = new RoomMissionAction(this, 0x15, 0x17, 0x18, 0x19);
        ShellAction *typeAction = new SpinValueAction(this, types, 0x17);

        screen->SetBinding(0x10, 0x21, new SidesChangedAction(friends, enemies, typeAction, missionAction,
                                                              titleAction, nullptr, nullptr), 0);
    }
    screen->SetBinding(0x11, 0, new SetTimerAction(m_display, 0x16, 750), 0);
    screen->SetBinding(0x12, 1, new KillTimerAction(m_display, 0x16), 0);
    screen->SetBinding(0x13, 0x16, new GroupPlayersAction(m_net, this, 0xb), 0);
    screen->SetBinding(0x14, 0x16, new GroupPlayersAction(m_net, this, 0xc), 0);
    screen->SetBinding(0x15, 0x16, new HostSideAction(this, 0xb, friends), 0);
    screen->SetBinding(0x16, 0x16, new HostSideAction(this, 0xc, enemies), 0);
    screen->SetBinding(0x17, 0x16, new LaunchEnableAction(this, launch, gears), 0);
    turn = new PeriodicAction(0, new TurnGearAction(view, 0, 7.0f, 0));
    screen->SetBinding(0x18, 0x20, turn, 0);
    redraw = new PeriodicAction(0, new DrawItemAction(view));
    screen->SetBinding(0x19, 0x20, redraw, 0);
    screen->SetBinding(0x1a, 0, new StartPeriodicAction(turn, redraw), 0);
    screen->SetBinding(0x1b, 1, new StopPeriodicAction(turn, redraw), 0);
    screen->SetBinding(0x1c, 0, new AiFromNetAction(m_net, friends, enemies), 0);
    screen->SetBinding(0x1d, 0, new ClearListAction(chat), 0);
    screen->SetDefaultFocus(chat);
}

/*
 * FUNCTION: HGSHELL 0x1014e974: screen 0x19, a guest's room of a modem / serial game (B25UNDER): as a guest's room
 * 0x2f without the team-chat toggle and the rejected / became-host / already-entered / lost-connection checks; Abort
 * leaves and destroys the session and goes to screen 1; the gear list sets the pilot's gear (no limit check, no
 * blink); the ready toggle is an item of its own; the other side's list shows ranks; the timer runs every 750 ms.
 */
void HGApp::BuildModemGuestRoomScreen()
{
    ItemScreen *screen;
    ShellButton *abort;
    ShellPlayerList *friends;
    ShellPlayerList *enemies;
    ShellChatLine *chat;
    ShellGearView *view;
    ShellGearList *gears;
    ShellProxyItem *gearsProxy;
    ShellReadyToggle *ready;
    ShellTextItem *title;
    ShellTextItem *type;
    PeriodicAction *turn;
    PeriodicAction *redraw;
    ShellRect none = {0, 0, 0, 0};      /* 0x10003a20 */
    ShellRect rect, inner, up, bar, down, window, level, squad, text, left, right;

    screen = new ItemScreen(this, 0x304, 2, 10, 0x15);
    m_screens[0x19] = screen;

    rect = Shell_PictureRect(0x311);
    abort = new ShellButton(3, &rect, m_display, 0x310, 0x311, 0x312, 0x313, 1);
    abort->SetBinding(0, 8, new LeaveSessionAction(m_net), 0);
    abort->SetBinding(1, 8, new EndSessionAction(m_net), 0);
    abort->SetBinding(2, 8, new GotoScreenAction(this, 1), 0);
    screen->SetItem(0, abort);

    rect = Shell_PictureRect(0x305);
    inner = Shell_PictureRect(0x306);
    level = Shell_PictureRect(0x308);
    squad = Shell_PictureRect(0x307);
    friends = new ShellPlayerList(m_display, m_net, 0x305, 0x305, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner,
                                  &none, &none, &none, 0, 9, 0xfa, 0xfe, 0xfe, 7, 0, 1, 1, 1, &level, &squad);
    friends->SetSize(4);
    friends->SetAiOffText(HgString("AI Player (disabled)", g_shellLanguage));
    friends->SetAiOnText(HgString("AI Player (enabled)", g_shellLanguage));
    screen->SetItem(1, friends);

    rect = Shell_PictureRect(0x309);
    inner = Shell_PictureRect(0x30a);
    level = Shell_PictureRect(0x30b);
    enemies = new ShellPlayerList(m_display, m_net, 0x309, 0x309, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner,
                                  &none, &none, &none, 0, 9, 0xfa, 0xfe, 0xfe, 7, 0, 1, 1, 0, &level, &level);
    enemies->SetSize(4);
    enemies->SetAiOffText(HgString("AI Player (disabled)", g_shellLanguage));
    enemies->SetAiOnText(HgString("AI Player (enabled)", g_shellLanguage));
    screen->SetItem(2, enemies);

    rect = Shell_PictureRect(0x321);
    inner = Shell_PictureRect(0x32a);
    up = Shell_PictureRect(0x322);
    bar = Shell_PictureRect(0x329);
    down = Shell_PictureRect(0x326);
    window = Shell_PictureRect(0x32b);
    chat = new ShellChatLine(m_display, 0x321, 0x321, 0x322, 0x323, 0x324, 0x325, 0x325, 0x325, 0x326, 0x327, 0x328,
                             &rect, &inner, &up, &bar, &down, 4, &window, 9, 0xfe, 1, this, m_net, 0x24, 0x27, 1,
                             0x28, 0);
    screen->SetItem(3, chat);

    rect = Shell_PictureRect(0x318);
    view = new ShellGearView(this, &rect, 0x318, ShellEngine_Camera(), ShellEngine_ScreenRect(),
                             ShellEngine_RenderOptions(), ShellEngine_ScreenSizes(), 0.0f, 50.0f, 500.0f, 9, 0xfe, 7);
    screen->SetItem(4, view);

    rect = Shell_PictureRect(0x319);
    text = Shell_PictureRect(0x320);
    left = Shell_PictureRect(0x31a);
    right = Shell_PictureRect(0x31d);
    gears = new ShellGearList(&rect, this, 0x319, 0x319, 0x31a, 0x31b, 0x31c, 0x31d, 0x31e, 0x31f, &text, &left,
                              &right, 9, 0xfe, 0);
    gearsProxy = new ShellProxyItem(gears, 8, &rect, 0);
    gearsProxy->SetBinding(0, 0x13, new GearNameStringAction(this, 5, gears), 0);
    gearsProxy->SetBinding(1, 0x13, new GearFileStringAction(this, 6, gears), 0);
    gearsProxy->SetBinding(2, 0x13, new PilotGearAction(this, gears), 0);
    gearsProxy->SetBinding(3, 0x13, new ReloadGearAction(this, view, 6), 0);
    gearsProxy->SetBinding(4, 8, new GearNameStringAction(this, 5, gears), 0);
    gearsProxy->SetBinding(5, 8, new GearFileStringAction(this, 6, gears), 0);
    gearsProxy->SetBinding(6, 8, new PilotGearAction(this, gears), 0);
    gearsProxy->SetBinding(7, 8, new ReloadGearAction(this, view, 6), 0);
    screen->SetItem(5, gearsProxy);
    screen->SetItem(6, gears);

    rect = Shell_PictureRect(0x30d);
    ready = new ShellReadyToggle(m_display, 0x30d, 0x30e, 0x30f, 0x30f, &rect, m_net);
    screen->SetItem(7, ready);

    rect = Shell_PictureRect(0x316);
    text = Shell_PictureRect(0x317);
    title = new ShellTextItem(m_display, 0x316, &rect, &text, 9, 0xfe);
    screen->SetItem(8, title);

    rect = Shell_PictureRect(0x314);
    text = Shell_PictureRect(0x315);
    type = new ShellTextItem(m_display, 0x314, &rect, &text, 9, 0xfe);
    type->SetCentered(1);
    screen->SetItem(9, type);

    screen->SetBinding(0, 0, new SetValueAction(this, 0, 0x27), 0);
    screen->SetBinding(1, 0x21, new RoomBriefingAction(this, type, title), 0);
    screen->SetBinding(2, 0x21, new AiFromNetAction(m_net, friends, enemies), 0);
    screen->SetBinding(3, 0x21, new GearFileToNetAction(m_net, gears), 0);
    screen->SetBinding(4, 0, new SetTimerAction(m_display, 0x16, 750), 0);
    screen->SetBinding(5, 1, new KillTimerAction(m_display, 0x16), 0);
    screen->SetBinding(6, 0x16, new GroupPlayersAction(m_net, this, 0xb), 0);
    screen->SetBinding(7, 0x16, new GroupPlayersAction(m_net, this, 0xc), 0);
    screen->SetBinding(8, 0x16, new GuestSideAction(this, 0xb, friends), 0);
    screen->SetBinding(9, 0x16, new GuestSideAction(this, 0xc, enemies), 0);
    screen->SetBinding(10, 0, new PilotGearStringAction(this, 6), 0);
    screen->SetBinding(0xb, 0, new FillGearsAction(gears), 0);
    screen->SetBinding(0xc, 0, new SelectGearAction(this, 6, gears), 0);
    screen->SetBinding(0xd, 0, new GearNameStringAction(this, 5, gears), 0);
    screen->SetBinding(0xe, 0, new GearFileStringAction(this, 6, gears), 0);
    screen->SetBinding(0xf, 0, new LoadGearAction(this, view, 6), 0);
    turn = new PeriodicAction(0, new TurnGearAction(view, 0, 7.0f, 0));
    screen->SetBinding(0x10, 0x20, turn, 0);
    redraw = new PeriodicAction(0, new DrawItemAction(view));
    screen->SetBinding(0x11, 0x20, redraw, 0);
    screen->SetBinding(0x12, 0, new StartPeriodicAction(turn, redraw), 0);
    screen->SetBinding(0x13, 1, new StopPeriodicAction(turn, redraw), 0);
    screen->SetBinding(0x14, 0, new ClearListAction(chat), 0);
    screen->SetDefaultFocus(chat);
}
#endif
