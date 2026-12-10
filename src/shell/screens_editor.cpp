/*
 * The gear editor (screens_editor.h), ported from HGSHELL 1.2. Strings: 5 the gear's name, 6 its file (the squad
 * briefing's). Values: 1 the screen to go back to, 4 a part popup changed the picked part's word (6), 5 the screen
 * is shown from the squad briefing (1) or came back from a popup (0), 0x2a / 0x2b the question popup's answer and
 * what it asked (0 clear the gear, 1 save a slow gear, 2 a part popup).
 *
 * The files the editor writes: Save (and "yes" to the slow-gear question) writes the gear as a gear file (0x100c04e5
 * with strings 5 and 6: a stock gear or __TEMP__.GDF gets a new name made from the gear's name, 0x100fb719); a click
 * on the gear list while a new name is typed writes __TEMP__.GDF (0x100fb545), deleted when the screen is left
 * (0x100fb672).
 *
 * Deviations: reads 1.2 made through a null chosen pilot, a missing part
 * model or the popups' unbuilt screens are skipped; the part popups 0x34, 0x35, 0x37 and 0x38 are in
 * editor_popups.cpp (step 5), built when first pushed (HGApp:Push); the key-turn action drops the waiting key messages through the platform
 * (1.2: PeekMessage); the parts list's turn and the periodic actions use the platform's millisecond clock (1.2:
 * ftime); a file's existence is asked of the platform's file search (1.2: _access).
 */
#include <cctype>
#include <cstdio>
#include <cstring>

#include "controls.h"
#include "display.h"
#include "editor_items.h"
#include "editor_stats.h"
#include "engine.h"
#include "environment.h"
#include "gear.h"
#include "gearmodel.h"
#include "hgapp.h"
#include "items.h"
#include "lists.h"
#include "model3d.h"
#include "pilot.h"
#include "screens_editor.h"
#include "screens_squad.h"
#include "screens_title.h"
#include "screens_tour.h"
#include "shell.h"
#include "text.h"
#include "texts.h"

extern "C" {
#include "../platform/plat.h"
}

/* 0x10254738 / 0x10254a50: the view's messages (made at start, 0x100f2243 / 0x100f228d) */
static const HgString g_textNotLegal("This is not a legal gear.", 0);
static const HgString g_textNeedName("You must enter a name for your gear.", 0);
/* 0x10254a20: the gear file a gear being named is kept in (made at start with language 0, 0x100fb4fa) */
static const HgString g_tempGear("__TEMP__.GDF", 0);

/* 0x10244398: KEYBOARD.DLL's record's language word, 9 (English) as 1.2 starts it; KEYBOARD.DLL is not loaded
 * (text.cpp), so it stays 9 and the fire group keys are Shift+1 / 2 / 3 */
static int16_t g_keyboardLanguage = 9;

/* 1.2's _stricmp */
static int StrICmp(const char *a, const char *b)
{
    for (;; a++, b++) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);

        if (ca != cb || ca == 0)
            return ca - cb;
    }
}

/* 0x10002f00 */
static int Inside(int x, int y, const ShellRect *rect)
{
    return !(x < rect->left || rect->right < x || y < rect->top || rect->bottom < y);
}

static int16_t Get16(const uint8_t *p)
{
    int16_t value;

    memcpy(&value, p, 2);
    return value;
}

static void Put16(uint8_t *p, int16_t value)
{
    memcpy(p, &value, 2);
}

static void Put32(uint8_t *p, uint32_t value)
{
    memcpy(p, &value, 4);
}

/* a weapon whose ammunition can be chosen: kinds 5 .. 10 with ammunition kind 2, 3 or 4 (0x100a8cee / 0x100a98fe /
   0x100a9033 inline it) */
static int AmmoWeapon(int type)
{
    int kind = g_shellPartTypes[type].kind;
    int ammo = g_shellPartAmmoKind[type];

    if (kind < 5 || kind > 10)
        return 0;
    return ammo == 2 || ammo == 3 || ammo == 4;
}

/* the amount spinner's top for a part: the type's base amount and both materials' amounts (0x101b0026,
   0x101c382c) */
static int AmountTop(int type, int material0, int material1)
{
    return g_shellPartRatingBase[type] + g_shellMaterialAmount[material0] + g_shellMaterialAmount[material1];
}

static int ChosenPriority(HGApp *app)
{
    ShellPilot *pilot = app->Pilot();

    return pilot != nullptr ? pilot->CombatPriority(0) : 0;     /* 1.2 read through a null pilot */
}

/* ---------------------------------------------------------------- the editor's view */

/* FUNCTION: HGSHELL 0x100a6bb5 (its base 0x100be960; the part list made): the items, the rectangles, the message
 * hidden, nothing picked */
ShellEditorView::ShellEditorView(HGApp *app, const ShellRect *rect, int background, void *camera, void *screenRect,
                                 void *options, void *sizes, float x, float y, float z, ShellEditorGearList *gears,
                                 ShellButton *buttonA, ShellButton *buttonB, ShellSpin *armorSpin,
                                 ShellNumberSpin *amountSpin, ShellSpin *alloySpin, ShellNumberSpin *powerSpin,
                                 ShellSpin *kindSpin, ShellPartTextList *weapons, ShellTextItem *stats,
                                 const ShellRect *statsRect, const ShellRect *weaponRect,
                                 const ShellRect *engineRect, int font, uint8_t color, uint8_t blinkColor, int timer,
                                 int period)
    : m_gears(gears), m_buttonA(buttonA), m_buttonB(buttonB), m_amountSpin(amountSpin), m_powerSpin(powerSpin),
      m_armorSpin(armorSpin), m_alloySpin(alloySpin), m_kindSpin(kindSpin), m_stats(stats), m_weapons(weapons),
      m_lastPicked(nullptr), m_message(0), m_blink(0), m_font(font), m_color(color), m_blinkColor(blinkColor),
      m_timer(timer), m_period(period), m_statsRect(*statsRect), m_weaponRect(*weaponRect),
      m_engineRect(*engineRect), m_first(0), m_loading(0), m_leaving(0)
{
    m_rect = *rect;
    m_background = background;
    m_parts = new ShellList();
    m_app = app;
    m_display = app->Display();
    m_camera = camera;
    m_screenRect = screenRect;
    m_options = options;
    m_screenSizes = sizes;
    memcpy(&m_place[0], &x, 4);
    memcpy(&m_place[1], &y, 4);
    memcpy(&m_place[2], &z, 4);
    m_vdf = nullptr;
    m_root = nullptr;
    m_picked = nullptr;
    m_pickedNode = nullptr;
    m_picked9a = 0;
    m_dragging = 0;
}

/* FUNCTION: HGSHELL 0x100aeec0 (the 3D view's end) */
ShellEditorView::~ShellEditorView() {}

/* FUNCTION: HGSHELL 0x100a6ee1: shown, the statistics to come with the first drawing, the model dropped (slot 0x50) */
void ShellEditorView::Enter()
{
    ShellItem::Enter();
    m_lastPicked = nullptr;
    m_first = 1;
    m_leaving = 0;
    Unload();
}

/* FUNCTION: HGSHELL 0x100a6f26: the weapons' list emptied (its records are the view's), then the 3D view's */
void ShellEditorView::Leave()
{
    m_leaving = 1;
    m_weapons->DetachData();
    m_weapons->Clear();
    ShellView3D::Leave();
}

/* the picked part's amount (and the engine's or weapon's word) taken from the spinners into its nodes and its record;
 * a stock gear being changed starts a new name (the first part of 0x100a8cee and 0x100a9033) */
void ShellEditorView::StorePicked()
{
    if (m_gears->IsStock() != 0 && m_gears->Editing() == 0)
        m_gears->StartNew();
    if (m_picked != nullptr && m_picked9a != 0) {
        ShellPartNode *node = m_picked;
        int partClass = Gdf_PartClass(m_picked->type);
        int16_t amount = (int16_t)m_amountSpin->Value();
        int weapon = AmmoWeapon(m_picked->type);
        uint32_t word = 0;

        if (partClass == 1)
            word = Part_EngineWord(m_kindSpin->CurrentData(), (uint32_t)m_powerSpin->Value());
        else if (weapon != 0)
            word = Part_WeaponWord((uint32_t)m_kindSpin->CurrentData(), Part_WordHigh(m_picked->word));
        do {
            node->amount = amount;
            if (partClass == 1 || weapon != 0)
                node->word = word;
            node = node->ring;
        } while (node != m_picked && node != nullptr);
        node = m_picked;
        Put16(node->rec->bytes + 0xc, amount);
        if (partClass == 1 || weapon != 0)
            Put32(node->rec->bytes + 0xe, word);
    }
}

/* the ammunition spinner filled for the chosen pilot's combat priority: NORMAL, then Anti-Tank from 2, Explosive from
 * 0x13 and Anti-Armor from 0x16 (0x100a98fe / 0x100a9033) */
void ShellEditorView::FillAmmo()
{
    int priority = ChosenPriority(m_app);

    m_kindSpin->Clear();
    m_kindSpin->Add(HgString("NORMAL", g_shellLanguage), 0x2f);
    if (priority > 1) {
        m_kindSpin->Add(HgString("Anti-Tank", g_shellLanguage), 0x30);
        if (priority > 0x12) {
            m_kindSpin->Add(HgString("Explosive", g_shellLanguage), 0x31);
            if (priority > 0x15)
                m_kindSpin->Add(HgString("Anti-Armor", g_shellLanguage), 0x32);
        }
    }
}

/*
 * FUNCTION: HGSHELL 0x100a9033: the pointer's events (and 0, 1: shown, left) store the picked part's spinners, then
 * are the 3D view's (picking); the statistics are made again, and a part picked anew sets the amount spinner (its
 * amount, up to its type's base and the materials'), for an engine the power spinner (the type's power +- 0x32) and
 * the level spinner (Normal, Electric), for a weapon with ammunition the ammunition spinner. The message's timer
 * makes it blink; other events are the 3D view's.
 */
int ShellEditorView::Event(ShellEvent *event)
{
    int handled = 0;    /* 1.2: unset for the timer */

    switch (event->type) {
    case 0:
    case 1:
    case 8:
    case 0xf: {
        ShellPartNode *old = m_picked;

        StorePicked();
        handled = ShellView3D::Event(event);
        Stats();
        if (old != m_picked) {
            m_lastPicked = m_picked;
            if (m_picked == nullptr || m_picked9a == 0) {
                m_amountSpin->Disable();
            } else {
                int type = m_picked->type;

                m_amountSpin->Enable();
                m_amountSpin->SetMinimum(0);
                m_amountSpin->SetValue(m_picked->amount);
                m_amountSpin->SetMaximum(AmountTop(type, m_dataHead[0], m_dataHead[1]));
                if (g_shellPartTypes[type].kind == 1) {
                    m_powerSpin->SetMinimum(g_shellPartPower[type] - 0x32);
                    m_powerSpin->SetValue(Part_EnginePower(m_picked->word));
                    m_powerSpin->SetMaximum(g_shellPartPower[type] + 0x32);
                    m_powerSpin->Draw();
                    m_kindSpin->Clear();
                    m_kindSpin->Add(HgString("Normal", g_shellLanguage), 0x2d);
                    m_kindSpin->Add(HgString("Electric", g_shellLanguage), 0x2e);
                    m_kindSpin->SelectData(Part_EngineLevel(m_picked->word));
                    m_kindSpin->Draw();
                } else if (AmmoWeapon(type) != 0) {
                    FillAmmo();
                    m_kindSpin->SelectData(Part_WordLow(m_picked->word));
                    m_kindSpin->Draw();
                }
            }
            m_amountSpin->Draw();
        }
        break;
    }
    default:
        if (event->type == m_timer) {
            ToggleBlink();
            Draw();
        } else {
            handled = ShellView3D::Event(event);
        }
        break;
    }
    return handled;
}

/*
 * FUNCTION: HGSHELL 0x100a79b2: the 3D view (0x100c5013), the gear list and the two buttons over it; the message
 * centred in the view's height (in its blink colour while blinking); the statistics after the first drawing.
 */
void ShellEditorView::Draw()
{
    ShellView3D::Draw();
    m_gears->Draw();
    m_buttonA->Draw();
    m_buttonB->Draw();
    if (m_message != 0) {
        int height = m_display->TextHeight(m_font, &m_messageText, m_rect.right - m_rect.left + 1);
        ShellRect place = {m_rect.left, (m_rect.top + m_rect.bottom - height) / 2, m_rect.right, m_rect.bottom};

        m_display->SetTextColor(m_blink == 0 ? m_color : m_blinkColor);
        m_display->DrawTextCentered(&m_messageText, &place, m_font);
        m_display->ResetTextColor();
    }
    if (m_first != 0) {
        m_first = 0;
        Stats();
    }
}

/* FUNCTION: HGSHELL 0x100a9d8a: the 3D view's (a dragged part added), then the statistics */
void ShellEditorView::Slot34(void *point, int kind, void *spec)
{
    ShellView3D::Slot34(point, kind, spec);
    Stats();
}

/* FUNCTION: HGSHELL 0x100a8c43: not where the gear list or the two buttons are, inside the rectangle */
int ShellEditorView::HitTest(int x, int y)
{
    if (m_gears->HitTest(x, y) != 0 || m_buttonA->HitTest(x, y) != 0 || m_buttonB->HitTest(x, y) != 0)
        return 0;
    return Inside(x, y, &m_rect);
}

/* FUNCTION: HGSHELL 0x100a9db6: the 3D view's, then the statistics */
void ShellEditorView::DropPicked()
{
    ShellView3D::DropPicked();
    Stats();
}

/* FUNCTION: HGSHELL 0x100a9dd4: the 3D view's, then the material spinners set to the model data's two bytes */
void ShellEditorView::Load(const HgString *file)
{
    m_loading = 1;
    ShellView3D::Load(file);
    m_armorSpin->SelectData(m_dataHead[0]);
    m_armorSpin->Draw();
    m_alloySpin->SelectData(m_dataHead[1]);
    m_alloySpin->Draw();
    m_loading = 0;
}

/* FUNCTION: HGSHELL 0x100a8bbf: the 3D view's; outside loading, leaving and the first drawing the second material
 * back to 3, a new name started and the statistics made again */
void ShellEditorView::Unload()
{
    ShellView3D::Unload();
    if (m_loading == 0 && m_leaving == 0 && m_first == 0) {
        m_alloySpin->SelectData(Part_DefaultMaterial());
        m_alloySpin->Draw();
        m_gears->StartNew();
        Stats();
    }
}

/*
 * FUNCTION: HGSHELL 0x100a7b0a: the materials taken from their spinners; the weapons' list made again from the part
 * records whose model is a weapon's (kinds 5 .. 10), the picked part's selected; then the statistics text: without a
 * part picked with the pointer the whole gear's (the part spinners disabled), else the part's by its class (the engine
 * and an ammunition weapon enable their spinners), in its own rectangle; the text, the list and the spinners shown
 * drawn.
 */
void ShellEditorView::Stats()
{
    HgString text;
    int selected = -1;
    int showPower = 0;
    int showKind = 0;

    m_dataHead[0] = (uint8_t)m_armorSpin->CurrentData();
    m_dataHead[1] = (uint8_t)m_alloySpin->CurrentData();
    m_weapons->DetachData();
    m_weapons->Clear();
    if (m_records.First() != 0) {
        int index = 0;

        do {
            ShellPartRec *rec = static_cast<ShellPartRec *>(m_records.Get());
            int type = Get16(rec->bytes) >> 1;
            ShellGearModel *model = m_app->PartModel(type);
            int kind = model != nullptr ? model->PartKind() : -1;   /* 1.2 read through a missing model */

            if (kind >= 5 && kind <= 10) {
                m_weapons->AddItem(new HgString(g_shellPartTypes[type].name, g_shellLanguage),
                                   reinterpret_cast<int *>(rec));
                if (m_picked != nullptr && rec == m_picked->rec)
                    selected = index;
                index++;
            }
        } while (m_records.Next() != 0);
    }
    if (m_picked == nullptr || m_picked9a == 0) {
        m_stats->SetTextRect(&m_statsRect);
        m_amountSpin->Disable();
        m_kindSpin->Disable();
        m_powerSpin->Disable();
        m_amountSpin->Draw();
        text = EditorStats_GearText(&m_records, m_dataHead[0], m_dataHead[1]);
    } else {
        int type = m_picked->type;

        switch (Gdf_PartClass(type)) {
        case 0:
        case 2:
        case 3:
        case 4:
            m_stats->SetTextRect(&m_statsRect);
            m_kindSpin->Disable();
            m_powerSpin->Disable();
            break;
        case 1:
            m_stats->SetTextRect(&m_engineRect);
            showPower = 1;
            showKind = 1;
            m_powerSpin->Enable();
            m_kindSpin->Enable();
            break;
        default:
            m_stats->SetTextRect(&m_weaponRect);
            m_powerSpin->Disable();
            if (AmmoWeapon(type) != 0) {
                showKind = 1;
                m_kindSpin->Enable();
            } else {
                m_kindSpin->Disable();
            }
            break;
        }
        text = EditorStats_PartText(&m_records, m_dataHead[0], m_dataHead[1], type, m_picked->word,
                                    m_picked->amount);
    }
    m_weapons->Select(selected);
    m_stats->SetText(text);
    m_stats->Draw();
    m_weapons->Draw();
    if (showKind != 0)
        m_kindSpin->Draw();
    if (showPower != 0)
        m_powerSpin->Draw();
}

/* FUNCTION: HGSHELL 0x100a6f6b: the message shown (with a new text) or hidden, its blink timer started or stopped
 * (1.2 SetTimer / KillTimer on the shell's window), the view drawn */
void ShellEditorView::ShowMessage(int shown, const HgString *text)
{
    if (m_message == shown)
        return;
    if (text != nullptr)
        m_messageText = *text;
    m_message = shown;
    if (m_message == 0) {
        Shell_KillTimer(m_timer);
    } else {
        m_blink = 0;
        Shell_SetTimer(m_timer, (uint32_t)m_period);
    }
    Draw();
}

/* FUNCTION: HGSHELL 0x100a703b: a chassis, an engine and parts of kinds 2, 3 and 4 (a Mammoth's or Naga's chassis
 * counts for all of them) */
int ShellEditorView::IsLegal()
{
    int chassis = 0, engine = 0, kind2 = 0, kind3 = 0, kind4 = 0;
    int more = m_parts->First();

    while (more != 0) {
        int type = static_cast<ShellPartNode *>(m_parts->Get())->type;

        switch (g_shellPartTypes[type].kind) {
        case 0:
            chassis = 1;
            if (type == 7 || type == 0xf) {
                engine = 1;
                kind3 = 1;
                kind4 = 1;
                kind2 = 1;
            }
            break;
        case 1:
            engine = 1;
            break;
        case 3:
            kind3 = 1;
            break;
        case 4:
            kind4 = 1;
            break;
        case 2:
            kind2 = 1;
            break;
        default:
            break;
        }
        more = m_parts->Next();
    }
    return chassis != 0 && kind3 != 0 && kind2 != 0 && kind4 != 0 && engine != 0;
}

/* FUNCTION: HGSHELL 0x100a7346: the gear's speed from its weight and load (0x100a752f, 0x100a7802, 0x100a73a0) */
int ShellEditorView::Speed()
{
    int weight = EditorStats_Weight(&m_records, m_dataHead[1], m_dataHead[0]);
    int maxLoad = EditorStats_MaxLoad(&m_records);

    return EditorStats_Speed(&m_records, weight, maxLoad);
}

/*
 * FUNCTION: HGSHELL 0x100a8cee: null: the picked part's spinners stored and nothing picked. A record: the part node of
 * that record picked as with the pointer (when it is not already), the view drawn and the amount spinner set to it.
 */
void ShellEditorView::PickRecord(ShellPartRec *rec)
{
    ShellPartNode *node = nullptr;
    int more;

    if (rec == nullptr) {
        StorePicked();
        m_picked = nullptr;
        m_pickedNode = nullptr;
        m_picked9a = 0;
        return;
    }
    more = m_parts->First();
    if (more == 0)
        return;
    do {
        node = static_cast<ShellPartNode *>(m_parts->Get());
        if (node->rec == rec)
            break;
        more = m_parts->Next();
    } while (more != 0);
    if (node->rec == rec && m_picked != node) {
        m_picked = node;
        m_pickedNode = nullptr;
        m_picked9a = 1;
        Draw();
        m_amountSpin->Enable();
        m_amountSpin->SetMinimum(0);
        m_amountSpin->SetValue(m_picked->amount);
        m_amountSpin->SetMaximum(AmountTop(m_picked->type, m_dataHead[0], m_dataHead[1]));
        m_amountSpin->Draw();
    }
}

/*
 * FUNCTION: HGSHELL 0x100a98fe: shown: the materials taken from their spinners; a weapon picked anew fills the
 * ammunition spinner (its word's low half chosen); changed materials move every part node's amount by the difference
 * of their amounts (the last node's record only, as in 1.2) and set the amount spinner again.
 */
void ShellEditorView::ApplyMaterials()
{
    uint8_t old0, old1;

    if (m_shown == 0)
        return;
    old0 = m_dataHead[0];
    old1 = m_dataHead[1];
    m_dataHead[0] = (uint8_t)m_armorSpin->CurrentData();
    m_dataHead[1] = (uint8_t)m_alloySpin->CurrentData();
    if (m_picked != nullptr && m_picked9a != 0 && m_lastPicked != m_picked) {
        m_lastPicked = m_picked;
        if (AmmoWeapon(m_picked->type) != 0) {
            FillAmmo();
            m_kindSpin->SelectData(Part_WordLow(m_picked->word));
        }
    }
    if ((old0 != m_dataHead[0] || old1 != m_dataHead[1]) && m_parts->First() != 0) {
        int16_t delta = (int16_t)((int16_t)(g_shellMaterialAmount[m_dataHead[0]] + g_shellMaterialAmount[m_dataHead[1]]) -
                                  (int16_t)(g_shellMaterialAmount[old0] + g_shellMaterialAmount[old1]));
        ShellPartNode *node;

        do {
            node = static_cast<ShellPartNode *>(m_parts->Get());
            node->amount = (int16_t)(node->amount + delta);
        } while (m_parts->Next() != 0);
        Put16(node->rec->bytes + 0xc, node->amount);
        if (m_picked != nullptr && m_picked9a != 0) {
            m_amountSpin->SetMinimum(0);
            m_amountSpin->SetValue(m_picked->amount);
            m_amountSpin->SetMaximum(AmountTop(m_picked->type, m_dataHead[0], m_dataHead[1]));
            m_amountSpin->Draw();
        }
    }
}

/* FUNCTION: HGSHELL 0x100c5d0e: the picked part's model's kind (0x1011ddcc), -1 without one */
int ShellEditorView::PickedKind()
{
    if (m_picked == nullptr)
        return -1;
    return m_picked->model != nullptr ? m_picked->model->PartKind() : -1;  /* 1.2 read through a missing model */
}

/* FUNCTION: HGSHELL 0x100bf366: the picked part's word, 0 without one */
uint32_t ShellEditorView::PickedWord() const
{
    return m_picked == nullptr ? 0 : m_picked->word;
}

/* FUNCTION: HGSHELL 0x100bf38d: the picked part's word set in its record and its every node */
void ShellEditorView::SetPickedWord(uint32_t word)
{
    ShellPartNode *node = m_picked;

    if (node == nullptr)
        return;
    Put32(node->rec->bytes + 0xe, word);
    do {
        node->word = word;
        node = node->ring;
    } while (node != m_picked && node != nullptr);
}

/* ---------------------------------------------------------------- actions */

/* FUNCTION: HGSHELL 0x100f0e11 */
FillAlloysAction::FillAlloysAction(HGApp *app, ShellSpin *spin) : m_app(app), m_spin(spin) {}

/* FUNCTION: HGSHELL 0x100f0e60 (nothing without a chosen pilot; 1.2 read through it) */
void FillAlloysAction::Run()
{
    if (m_enabled == 0)
        return;
    m_spin->Clear();
    if (m_app->Pilot() == nullptr)
        return;
    if (m_app->Pilot()->CombatPriority(0) >= 0) {
        m_spin->Add(HgString("Alloy", g_shellLanguage), 3);
        m_spin->Add(HgString("Ceramics", g_shellLanguage), 4);
        m_spin->Add(HgString("Composite", g_shellLanguage), 5);
    }
}

/* FUNCTION: HGSHELL 0x100f0ff4 */
FillArmorsAction::FillArmorsAction(HGApp *app, ShellSpin *spin) : m_app(app), m_spin(spin) {}

/* FUNCTION: HGSHELL 0x100f1043 (nothing without a chosen pilot; 1.2 read through it) */
void FillArmorsAction::Run()
{
    int priority;

    if (m_enabled == 0)
        return;
    m_spin->Clear();
    if (m_app->Pilot() == nullptr)
        return;
    priority = m_app->Pilot()->CombatPriority(0);
    if (priority >= 0) {
        m_spin->Add(HgString("Armoplast", g_shellLanguage), 1);
        m_spin->Add(HgString("Durasheet", g_shellLanguage), 0);
    }
    if (priority > 0x11)
        m_spin->Add(HgString("Duranium", g_shellLanguage), 2);
}

/* FUNCTION: HGSHELL 0x100f11d7 */
PartsPageAction::PartsPageAction(ShellPartsList *list, int page) : m_list(list), m_page(page) {}

/* FUNCTION: HGSHELL 0x100f1226 (run whether enabled or not, as in 1.2) */
void PartsPageAction::Run()
{
    m_list->SetPage(m_page);
}

/* FUNCTION: HGSHELL 0x100f14a3 */
KeyTurnAction::KeyTurnAction(ShellEditorView *view, ShellKeyboard *keyboard, int a, float b, int c, int key)
    : m_view(view), m_keyboard(keyboard), m_key(key), m_a(a), m_b(b), m_c(c)
{
}

/* FUNCTION: HGSHELL 0x100f1516: the key held: its waiting key messages dropped (1.2 PeekMessage 0x100 .. 0x108), the
 * view turned and drawn */
void KeyTurnAction::Run()
{
    if (m_enabled == 0)
        return;
    m_keyboard->Update();
    if (m_keyboard->IsDown(m_key) != 0) {
        Shell_FlushKeys();
        m_view->Turn(m_a, m_b, m_c);
        m_view->Draw();
    }
}

/* FUNCTION: HGSHELL 0x100f15cf */
WriteGearAction::WriteGearAction(HGApp *app, ShellEditorView *view, int name, int path)
    : m_app(app), m_view(view), m_name(name), m_path(path)
{
}

/* FUNCTION: HGSHELL 0x100f1630: the gear file written (slot 0x48, 0x100c04e5); nothing without both strings (1.2 read
 * through them) */
void WriteGearAction::Run()
{
    if (m_enabled == 0)
        return;
    if (!m_app->HasString(m_name) || !m_app->HasString(m_path))
        return;
    m_view->WriteModel(m_app->String(m_name), m_app->String(m_path));
}

/* FUNCTION: HGSHELL 0x100f19f0 */
UnloadViewAction::UnloadViewAction(ShellEditorView *view) : m_view(view) {}

/* FUNCTION: HGSHELL 0x100f1a36 */
void UnloadViewAction::Run()
{
    if (m_enabled != 0)
        m_view->Unload();
}

/* FUNCTION: HGSHELL 0x100f1a84 */
DropPickedAction::DropPickedAction(ShellEditorView *view) : m_view(view) {}

/* FUNCTION: HGSHELL 0x100f1aca */
void DropPickedAction::Run()
{
    if (m_enabled != 0) {
        m_view->DropPicked();
        m_view->Draw();
    }
}

/* FUNCTION: HGSHELL 0x100f1b1f */
PickedWordValueAction::PickedWordValueAction(HGApp *app, ShellEditorView *view, int value)
    : m_view(view), m_app(app), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x100f1b77 */
void PickedWordValueAction::Run()
{
    if (m_enabled != 0)
        m_app->SetValue(m_value, (int)m_view->PickedWord());
}

/* FUNCTION: HGSHELL 0x100f1bc8 */
SetPickedWordAction::SetPickedWordAction(HGApp *app, ShellEditorView *view, int value)
    : m_view(view), m_app(app), m_value(value)
{
}

/* FUNCTION: HGSHELL 0x100f1c20 */
void SetPickedWordAction::Run()
{
    if (m_enabled != 0)
        m_view->SetPickedWord((uint32_t)m_app->Value(m_value));
}

/* FUNCTION: HGSHELL 0x100f1c85 */
PartPopupAction::PartPopupAction(HGApp *app, ShellEditorView *view, int kind0, int kind1, int kind2, int kind3,
                                 int kind4, int weapon)
    : m_app(app), m_view(view), m_popups{kind0, kind1, kind2, kind3, kind4, weapon}
{
}

/* FUNCTION: HGSHELL 0x100f1d0a: the picked part's kind chooses the popup; the picture presented (0x100318fa) and the
 * popup pushed (slot 0x18; the port's HGApp::Push builds it when first asked: editor_popups.cpp). Run whether
 * enabled or not, as in 1.2. */
void PartPopupAction::Run()
{
    int kind = m_view->PickedKind();
    int popup;

    if (kind >= 0 && kind <= 4)
        popup = m_popups[kind];
    else if (kind >= 5 && kind <= 10)
        popup = m_popups[5];
    else
        return;
    if (popup != -1) {
        m_app->Display()->Present();
        m_app->Push(popup);
    }
}

/* FUNCTION: HGSHELL 0x100f1ee3 */
PickListedAction::PickListedAction(ShellPartTextList *list, ShellEditorView *view) : m_list(list), m_view(view) {}

/* FUNCTION: HGSHELL 0x100f1f32: with an entry selected its record picked (0x100a8cee: the old pick stored first) */
void PickListedAction::Run()
{
    ShellPartRec *rec = nullptr;

    if (m_enabled == 0)
        return;
    if (m_list->Selected() != -1) {
        rec = reinterpret_cast<ShellPartRec *>(m_list->SelectedData());
        m_view->PickRecord(nullptr);
    }
    m_view->PickRecord(rec);
}

/* FUNCTION: HGSHELL 0x100f1fa8 */
FireGroupAction::FireGroupAction(ShellPartTextList *list, ShellEditorView *view, int group)
    : m_list(list), m_view(view), m_group(group)
{
}

/* FUNCTION: HGSHELL 0x100f2000: with an entry selected the picked part's word's high half set to the group
 * (0x1011b444 of its low half and the group) */
void FireGroupAction::Run()
{
    if (m_enabled == 0 || m_list->Selected() == -1)
        return;
    m_view->SetPickedWord(Part_WeaponWord((uint32_t)Part_WordLow(m_view->PickedWord()), m_group));
    m_list->Draw();
}

/* FUNCTION: HGSHELL 0x100f2092 */
LegalCheckAction::LegalCheckAction(ShellEditorView *view, ShellEditorGearList *gears, ShellButton *button)
    : m_view(view), m_gears(gears), m_button(button)
{
}

/* FUNCTION: HGSHELL 0x100f20ea */
void LegalCheckAction::Run()
{
    if (m_enabled == 0)
        return;
    if (m_view->IsLegal() != 0 && m_gears->Name().Length() > 0)
        m_button->Enable(-1);
    else
        m_button->Disable(-1);
}

/* FUNCTION: HGSHELL 0x100f21d6 */
LegalMessageAction::LegalMessageAction(ShellEditorView *view, ShellEditorGearList *gears)
    : m_view(view), m_gears(gears)
{
}

/* FUNCTION: HGSHELL 0x100f22b9 */
void LegalMessageAction::Run()
{
    int legal;
    int named;

    if (m_enabled == 0)
        return;
    legal = m_view->IsLegal();
    named = m_gears->Name().Length() > 0;
    if (legal == 0 || named == 0)
        m_view->ShowMessage(1, legal == 0 ? &g_textNotLegal : &g_textNeedName);
    else
        m_view->ShowMessage(0, nullptr);
}

/* FUNCTION: HGSHELL 0x100f23b8 */
ShowMessageAction::ShowMessageAction(ShellEditorView *view, int shown) : m_view(view), m_shown(shown) {}

/* FUNCTION: HGSHELL 0x100f2407 */
void ShowMessageAction::Run()
{
    if (m_enabled != 0)
        m_view->ShowMessage(m_shown, nullptr);
}

/* FUNCTION: HGSHELL 0x100f24e6 */
ApplyAction::ApplyAction(ShellEditorView *view) : m_view(view) {}

/* FUNCTION: HGSHELL 0x100f252c */
void ApplyAction::Run()
{
    if (m_enabled != 0) {
        m_view->ApplyMaterials();
        m_view->Stats();
    }
}

/* FUNCTION: HGSHELL 0x100f2585 */
SlowGateAction::SlowGateAction(ShellEditorView *view, int want, ShellAction *action)
    : m_view(view), m_want(want), m_action(action)
{
}

/* FUNCTION: HGSHELL 0x100f25c1 */
SlowGateAction::~SlowGateAction()
{
    delete m_action;
}

/* FUNCTION: HGSHELL 0x100f2639 */
void SlowGateAction::Run()
{
    if (m_enabled != 0 && (m_view->Speed() < 5 ? 1 : 0) == m_want)
        m_action->Run();
}

/* the part types the parts list gets for a chassis of each kind, in 1.2's order (0x100f2d9d) */
static const int16_t g_gearParts[] = {
    0x85, 0x86, 0x87, 0x97, 0x96, 0x88, 0x89, 0x8a, 0x50, 0x51, 0x52, 0x8b, 0x56, 0x57, 0x55, 0x54, 0x58, 0x8c,
    0x8d, 0x8e, 0x8f, 0x93, 0x94, 0x95, 0x90, 0x91, 0x92, 0x77, 0x78, 0x79, 0x7b, 0x7a, 0x7c, 0x7d, 0x7e, 0x7f,
    0x80, 0x83, 0x81, 0x84,
};
static const int16_t g_mammothParts[] = {
    0x132, 0x156, 0xa5, 0x147, 0xa6, 0x148, 0x155, 0x130, 0x131, 0x98, 0x11d, 0x134, 0x99, 0x11e, 0x135, 0x9a,
    0x11f, 0x136, 0x133, 0x157, 0x9e, 0x123, 0x13a, 0x9f, 0x124, 0x13b, 0x9d, 0x122, 0x139, 0x9c, 0x121, 0x138,
    0xa2, 0x127, 0x13e, 0x9b, 0x120, 0x137, 0x149, 0x14a, 0x14b, 0x14c, 0x152, 0x153, 0x154, 0x14d, 0x14e, 0x14f,
    0x150, 0x151, 0x12a, 0x141, 0x12b, 0x142, 0x12c, 0x143, 0x12d, 0x144, 0xa0, 0x125, 0x13c, 0xa3, 0x128, 0x13f,
    0x12f, 0x146, 0xa1, 0x126, 0x13d, 0x12e, 0x145, 0xa4, 0x129, 0x140,
};
static const int16_t g_nagaParts[] = {
    0x158, 0x159, 0x15a, 0x15b, 0x15c, 0x15d, 0x15e, 0x15f, 0x160, 0x161, 0x162, 0x163, 0x164, 0x165, 0x166,
    0x1b1, 0x1b2, 0x1b3, 0x1b4, 0x1b5, 0x1b6, 0x1b7, 0x1b8, 0x1b9, 0x1ba, 0x1bb, 0x1bc, 0x1bd, 0x1be, 0x1bf,
    0x1c0, 0x1c1, 0x1c2, 0x1c3, 0x1c4, 0x1c5, 0x1c6, 0x1c7, 0x1c8, 0x1c9, 0x1ca, 0x1cb, 0x1cc, 0x1cd, 0x1ce,
    0x1cf, 0x1d0, 0x1d1, 0x1d2, 0x1d3, 0x1d4, 0x1d5,
};

/* FUNCTION: HGSHELL 0x100f2cce */
PartsFollowAction::PartsFollowAction(HGApp *app, ShellEditorView *view, ShellPartsList *list,
                                     ShellCategoryButton *chassis, ShellCategoryButton *const others[10])
    : m_app(app), m_view(view), m_list(list), m_chassis(chassis), m_vdf(nullptr), m_pilot(nullptr)
{
    for (int i = 0; i < 10; i++)
        m_buttons[i] = others[i];
}

/*
 * FUNCTION: HGSHELL 0x100f2d9d: another chosen pilot: the list to be filled again and the first category enabled.
 * With a model: a new chassis (or the weapon categories disabled) enables the weapon categories, and a new chassis
 * fills the list again: the basic parts (0x100f4562), then the chassis kind's parts (0x100f267f), the body categories
 * enabled for a gear, disabled for a Mammoth or a Naga. Without a model, while the first category is enabled: the list
 * filled with the basic parts (once), the chassis category clicked when it is not selected, the other categories
 * disabled. Nothing without a chosen pilot (1.2 read through it).
 */
void PartsFollowAction::Run()
{
    ShellPilot *pilot;
    int priority;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    priority = pilot->CombatPriority(0);
    pilot->Faction();   /* 1.2 asked for the side and kept nothing */
    if (m_pilot != pilot) {
        m_pilot = pilot;
        m_vdf = nullptr;
        m_buttons[0]->Enable(-1);
    }
    if (m_view->IsEmpty() == 0) {
        ShellVdf *vdf = m_view->Template();

        if (m_vdf != vdf || m_buttons[4]->IsEnabled() == 0) {
            if (m_buttons[4]->IsEnabled() == 0) {
                for (int i = 4; i < 10; i++)
                    m_buttons[i]->Enable(-1);
            }
            if (vdf != m_vdf) {
                int kind;

                m_vdf = vdf;
                m_list->ClearAll();
                Editor_AddBasicParts(m_app, m_list);
                kind = m_app->GearKind(vdf);
                if (kind == 1) {
                    for (int i = 0; i < 4; i++)
                        m_buttons[i]->Enable(-1);
                    for (int16_t type : g_gearParts)
                        Editor_AddPartType(m_app, m_list, priority, type);
                } else if (kind == 2) {
                    for (int i = 0; i < 4; i++)
                        m_buttons[i]->Disable(-1);
                    for (int16_t type : g_mammothParts)
                        Editor_AddPartType(m_app, m_list, priority, type);
                } else if (kind == 3) {
                    for (int i = 0; i < 4; i++)
                        m_buttons[i]->Disable(-1);
                    for (int16_t type : g_nagaParts)
                        Editor_AddPartType(m_app, m_list, priority, type);
                }
            }
        }
    } else if (m_buttons[0]->IsEnabled() != 0) {
        if (m_vdf == nullptr) {
            m_list->ClearAll();
            Editor_AddBasicParts(m_app, m_list);
        } else {
            m_vdf = nullptr;
        }
        if (m_chassis->IsSelected() == 0) {
            ShellEvent event;

            event.type = 8;
            event.data = 0;     /* 1.2 left the pointer unset */
            m_chassis->Event(&event);
        }
        for (int i = 0; i < 10; i++)
            m_buttons[i]->Disable(-1);
    }
}

/* FUNCTION: HGSHELL 0x100fb545 */
SaveTempAction::SaveTempAction(ShellEditorView *view, ShellEditorGearList *gears) : m_view(view), m_gears(gears) {}

/* FUNCTION: HGSHELL 0x100fb594: the gear written as __TEMP__.GDF with the typed name (slot 0x48), and that file put
 * in the gear list again */
void SaveTempAction::Run()
{
    if (m_enabled == 0)
        return;
    {
        HgString name = m_gears->Name();

        m_view->WriteModel(&name, &g_tempGear);
    }
    m_gears->RemoveFile(g_tempGear);
    m_gears->AddFile(g_tempGear);
}

/* FUNCTION: HGSHELL 0x100fb637 */
DeleteTempAction::DeleteTempAction() {}

/* FUNCTION: HGSHELL 0x100fb672: DeleteFileA of __TEMP__.GDF (Plat_FileDelete) */
void DeleteTempAction::Run()
{
    if (m_enabled != 0)
        Plat_FileDelete(g_tempGear.ToBytes());
}

/* FUNCTION: HGSHELL 0x100fb6b8 */
NewFileAction::NewFileAction(HGApp *app, ShellEditorGearList *gears, int name, int file)
    : m_app(app), m_gears(gears), m_name(name), m_file(file)
{
}

/* 1.2's _access(name, 0) == 0 */
static int FileExists(const char *name)
{
    uint8_t found[0x140];
    uint32_t find = Plat_FileFindFirst(name, found);

    if (find == PLAT_FILE_INVALID)
        return 0;
    Plat_FileFindClose(find);
    return 1;
}

/*
 * FUNCTION: HGSHELL 0x100fb719: the file string kept when it names a gear file of the player's own (not a stock gear,
 * not __TEMP__.GDF); else a new one: the gear's name ("GEAR_" for a name that starts "GEAR0"), cut or padded with '_'
 * to 8 characters with a number from 0 up, then ".GDF", the first that is not in the game's folder; the string and the
 * gear list's new file set to it. Nothing without the name string (1.2 read through it).
 */
void NewFileAction::Run()
{
    HgString underscore('_');
    HgString base;
    HgString number;
    HgString file;
    int stock = 0;
    int exists;
    int i;

    if (m_enabled == 0)
        return;
    if (m_app->HasString(m_file)) {
        char bytes[0x14];

        m_app->String(m_file)->ToBytes(bytes);  /* 0x1002655e into 20 bytes, as 1.2 */
        for (i = 0; stock == 0 && i < SHELL_STOCK_GEARS; i++)
            stock = StrICmp(bytes, g_shellStockGears[i]) == 0;
    }
    if (stock == 0 && m_app->HasString(m_file) && g_tempGear.Equals(*m_app->String(m_file)) == 0)
        return;
    if (!m_app->HasString(m_name))
        return;
    i = 0;
    base = *m_app->String(m_name);
    if (base.Left(5).Equals(HgString("GEAR0", g_shellLanguage)) != 0)
        base = HgString("GEAR_", 0);
    do {
        number = HgString::Number(i);
        while (base.Bytes() > 8 - number.Bytes())
            base = base.Left(base.Length() - 1);
        while (base.Bytes() + number.Bytes() < 8)
            base += underscore;
        file = base + number + HgString(".GDF", g_shellLanguage);
        exists = FileExists(file.ToBytes());
        i++;
    } while (exists == 1);
    m_app->SetString(m_file, file);
    m_gears->SetNewFile(file);
}

/* FUNCTION: HGSHELL 0x100fc12d */
GearStringsAction::GearStringsAction(HGApp *app, ShellEditorGearList *gears, int name, int file)
    : m_gears(gears), m_name(name), m_file(file), m_app(app)
{
}

/* FUNCTION: HGSHELL 0x100fc18e: the name string set to the list's name (slot 0x5c), the file string to its file
 * (slot 0x58) */
void GearStringsAction::Run()
{
    if (m_enabled == 0)
        return;
    m_app->SetString(m_name, m_gears->Name());
    m_app->SetString(m_file, m_gears->File());
}

/* FUNCTION: HGSHELL 0x100fc27a */
NewNameAction::NewNameAction(ShellEditorGearList *gears) : m_gears(gears) {}

/* FUNCTION: HGSHELL 0x100fc2c0 */
void NewNameAction::Run()
{
    if (m_enabled != 0)
        m_gears->StartNew();
}

/* FUNCTION: HGSHELL 0x10106501 */
EnableButtonsAction::EnableButtonsAction(ShellBoundItem *const buttons[10], int enable) : m_enable(enable)
{
    for (int i = 0; i < 10; i++)
        m_items[i] = buttons[i];
    m_items[10] = nullptr;
    m_items[11] = nullptr;
}

/* FUNCTION: HGSHELL 0x10106718 */
void EnableButtonsAction::Run()
{
    if (m_enabled == 0)
        return;
    for (ShellBoundItem *item : m_items) {
        if (item == nullptr)
            continue;
        if (m_enable == 0)
            item->Disable(-1);
        else
            item->Enable(-1);
    }
}

/* FUNCTION: HGSHELL 0x1010888f */
PickedCheckAction::PickedCheckAction(ShellEditorView *view, ShellBoundItem *button) : m_view(view), m_button(button) {}

/* FUNCTION: HGSHELL 0x101088de */
void PickedCheckAction::Run()
{
    if (m_enabled == 0)
        return;
    if (m_view->PickedKind() == -1)
        m_button->Disable(-1);
    else
        m_button->Enable(-1);
}

/* FUNCTION: HGSHELL 0x1010894f */
PickedGearCheckAction::PickedGearCheckAction(HGApp *app, ShellEditorView *view, ShellBoundItem *button)
    : m_view(view), m_button(button), m_app(app)
{
}

/* FUNCTION: HGSHELL 0x101089a7 */
void PickedGearCheckAction::Run()
{
    if (m_enabled == 0)
        return;
    if (m_view->PickedKind() != -1 && m_app->GearKind(m_view->Template()) == 1)
        m_button->Enable(-1);
    else
        m_button->Disable(-1);
}

/* FUNCTION: HGSHELL 0x10108a75 */
ModelCheckAction::ModelCheckAction(ShellEditorView *view, ShellBoundItem *button) : m_view(view), m_button(button) {}

/* FUNCTION: HGSHELL 0x10108b46 */
void ModelCheckAction::Run()
{
    if (m_enabled == 0)
        return;
    if (m_view->IsEmpty() == 0)
        m_button->Enable(-1);
    else
        m_button->Disable(-1);
}

/* FUNCTION: HGSHELL 0x10108ce8 */
IfEditingAction::IfEditingAction(ShellEditorGearList *gears, ShellAction *action, int want)
    : m_gears(gears), m_action(action), m_want(want)
{
}

/* FUNCTION: HGSHELL 0x10108d24 */
IfEditingAction::~IfEditingAction()
{
    delete m_action;
}

/* FUNCTION: HGSHELL 0x10108d9c */
void IfEditingAction::Run()
{
    if (m_enabled != 0 && m_gears->Editing() == m_want)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x10016b10 */
IfValuesAction::IfValuesAction(ShellApp *app, int index0, int value0, int index1, int value1, ShellAction *action)
    : m_app(app), m_indexes{index0, index1}, m_values{value0, value1}, m_count(2), m_action(action)
{
}

/* FUNCTION: HGSHELL 0x10016b71 */
IfValuesAction::~IfValuesAction()
{
    delete m_action;
}

/* FUNCTION: HGSHELL 0x10016be9 */
void IfValuesAction::Run()
{
    int same = 1;

    if (m_enabled == 0)
        return;
    for (int i = 0; same != 0 && i < m_count; i++)
        same = m_app->Value(m_indexes[i]) == m_values[i];
    if (same != 0)
        m_action->Run();
}

/* FUNCTION: HGSHELL 0x100162af */
ClearStringAction::ClearStringAction(ShellApp *app, int index) : m_app(app), m_index(index) {}

/* FUNCTION: HGSHELL 0x100162fe */
void ClearStringAction::Run()
{
    if (m_enabled != 0)
        m_app->ClearString(m_index);
}

/* FUNCTION: HGSHELL 0x10017ec8 */
ScrollPartsAction::ScrollPartsAction(ShellPartsList *list, int up) : m_list(list), m_up(up) {}

/* FUNCTION: HGSHELL 0x10017f17 */
void ScrollPartsAction::Run()
{
    if (m_enabled != 0) {
        m_list->Scroll(m_up);
        m_list->Draw();
    }
}

/* FUNCTION: HGSHELL 0x10017f4e */
void ScrollPartsAction::Reset()
{
    if (m_armed != 0)
        m_list->Draw();
}

/* 0x101acda0: the combat priority levels' names (5 bytes each) */
static const char g_priorityNames[27][5] = {
    "C9", "C8", "C7", "C6", "C5", "C4", "C3", "C2", "C1", "B9", "B8", "B7", "B6", "B5",
    "B4", "B3", "B2", "B1", "A9", "A8", "A7", "A6", "A5", "A4", "A3", "A2", "A1",
};

/* FUNCTION: HGSHELL 0x100e8951 */
PriorityTextAction::PriorityTextAction(HGApp *app, ShellDisplay *display, const ShellRect *rect, int font,
                                       uint8_t color)
    : m_app(app), m_display(display), m_rect(*rect), m_font(font), m_color(color)
{
}

/* FUNCTION: HGSHELL 0x100e8a17: "Combat Priority " (text table, 0x1018c0e5) and the level's name drawn in the
 * rectangle; nothing without a chosen pilot (1.2 read through it), an empty level name outside the 27 */
void PriorityTextAction::Run()
{
    HgString text;
    ShellPilot *pilot;
    int level;

    if (m_enabled == 0)
        return;
    pilot = m_app->Pilot();
    if (pilot == nullptr)
        return;
    level = pilot->CombatPriority(0);
    text = HgString(Text_Lookup(g_shellText, "Combat Priority "), g_shellLanguage) +
           HgString(level >= 0 && level < 27 ? g_priorityNames[level] : "", g_shellLanguage);
    m_display->SetTextColor(m_color);
    m_display->DrawTextInRect(&text, &m_rect, m_font);
    m_display->ResetTextColor();
}

/* FUNCTION: HGSHELL 0x1010e952 (on the periodic base 0x1010e420: stopped) */
PartsTurnAction::PartsTurnAction(int period, ShellPartsList *list, int index, float a, float b, float c)
    : PeriodicAction(period, nullptr), m_a(a), m_b(b), m_c(c), m_index(index), m_list(list)
{
}

/* FUNCTION: HGSHELL 0x1010e9cf: started: the time gone since the last run (1.2: ftime, here the platform's ms) over
 * the period (float, x87 there) turns the shown page's models (or one entry's) by that share of the angles; the list
 * drawn */
void PartsTurnAction::Run()
{
    uint32_t now;
    int gone;
    float share;

    if (m_enabled == 0 || m_running == 0)
        return;
    now = Plat_TicksMs();
    gone = (int)(now - (uint32_t)m_ms);
    m_ms = (int32_t)now;
    share = (float)gone / (float)m_period;
    if (m_index == -1)
        m_list->TurnAll(m_a * share, m_b * share, m_c * share);
    else
        m_list->TurnOne(m_index, m_a * share, m_b * share, m_c * share);
    m_list->Draw();
}

/* ---------------------------------------------------------------- the screen */

/*
 * FUNCTION: HGSHELL 0x1013fa9f: screen 7, the gear editor (B07UNDER res 0x168, no sound loop change: -1, 0x23 items,
 * 0x28 bindings): the editor's view (0x169) with, drawn over it, the gear list with its name field (0x1af) and two
 * buttons: the part popup (0x1a8, by the picked part's kind) and Drop (0x1ac); the material spinners (0x1b7, 0x1cd),
 * the part amount (0x1bf, " mm"), engine power (0x1d5, " hp") and engine level / ammunition (0x1e3) spinners, the
 * statistics text (0x1ee) and the weapons' list (0x1ec: a click or a key picks, Shift+1 .. 3 set the fire group);
 * the parts list (0x16a, eleven pages chosen by the category buttons 0x16f .. 0x197, scrolled by
 * Up / Down, its models turning); Clear (0x19c, asks), Save (0x1a4: a slow gear asks first; the strings, the file, the
 * gear file written, the pilot's gear, back) and Back (0x1a0).
 */
void HGApp::BuildGearEditorScreen()
{
    ItemScreen *screen;
    ShellEditorGearList *gears;
    ShellButton *popupButton;
    ShellButton *dropButton;
    ShellSpin *armorSpin;
    ShellProxyItem *armorProxy;
    ShellNumberSpin *amountSpin;
    ShellProxyItem *amountProxy;
    ShellSpin *alloySpin;
    ShellProxyItem *alloyProxy;
    ShellSpin *kindSpin;
    ShellProxyItem *kindProxy;
    ShellNumberSpin *powerSpin;
    ShellProxyItem *powerProxy;
    ShellTextItem *stats;
    ShellPartTextList *weapons;
    ShellEditorView *view;
    ShellProxyItem *weaponsProxy;
    ShellPartsList *parts;
    ShellCategoryButton *categories[11];
    ShellButton *clearButton;
    ShellButton *saveButton;
    ShellProxyItem *saveProxy;
    ShellButton *backButton;
    ShellProxyItem *gearsProxy;
    ShellProxyItem *gearsProxy2;
    PeriodicAction *partsTurn;
    PeriodicAction *turnRight;
    PeriodicAction *turnLeft;
    ShellRect rect, text, left, right, down, up, fastDown, fastUp, inner, pictures, names;
    ShellRect none = {0, 0, 0, 0};
    ShellRect statsRect, weaponRect, engineRect;

    screen = new ItemScreen(this, 0x168, -1, 0x23, 0x28);
    m_screens[7] = screen;

    rect = Shell_PictureRect(0x1af);
    text = Shell_PictureRect(0x1b0);
    left = Shell_PictureRect(0x1b1);
    right = Shell_PictureRect(0x1b4);
    gears = new ShellEditorGearList(&rect, this, 0x1af, 0x1af, 0x1b1, 0x1b2, 0x1b3, 0x1b4, 0x1b5, 0x1b6, &text, &left,
                                    &right, 9, 0xfe, 0);

    rect = Shell_PictureRect(0x1a8);
    popupButton = new ShellButton(4, &rect, m_display, 0x1a7, 0x1a8, 0x1a9, 0x1aa, 1);
    rect = Shell_PictureRect(0x1ac);
    dropButton = new ShellButton(1, &rect, m_display, 0x1ab, 0x1ac, 0x1ad, 0x1ae, 1);

    rect = Shell_PictureRect(0x1b7);
    text = Shell_PictureRect(0x1b8);
    left = Shell_PictureRect(0x1b9);
    right = Shell_PictureRect(0x1bc);
    armorSpin = new ShellSpin(&rect, m_display, 0x1b7, 0x1b7, 0x1b9, 0x1ba, 0x1bb, 0x1bc, 0x1bd, 0x1be, &text, &left,
                              &right, HgString(), HgString(), 9, 0xfe);
    armorProxy = new ShellProxyItem(armorSpin, 1, &rect, 0);

    rect = Shell_PictureRect(0x1bf);
    text = Shell_PictureRect(0x1c0);
    down = Shell_PictureRect(0x1c1);
    up = Shell_PictureRect(0x1c7);
    fastDown = Shell_PictureRect(0x1c4);
    fastUp = Shell_PictureRect(0x1ca);
    amountSpin = new ShellNumberSpin(&rect, m_display, 0x1bf, 0x1bf, 0x1c1, 0x1c2, 0x1c3, 0x1c4, 0x1c5, 0x1c6, 0x1c7,
                                     0x1c8, 0x1c9, 0x1ca, 0x1cb, 0x1cc, &text, &down, &up, &fastDown, &fastUp, 0, 0, 0, 1,
                                     10, HgString(), HgString(" mm", g_shellLanguage), 9, 0xfe);   /* 0x1023d424 */
    amountProxy = new ShellProxyItem(amountSpin, 1, &rect, 0);

    rect = Shell_PictureRect(0x1cd);
    text = Shell_PictureRect(0x1ce);
    left = Shell_PictureRect(0x1cf);
    right = Shell_PictureRect(0x1d2);
    alloySpin = new ShellSpin(&rect, m_display, 0x1cd, 0x1cd, 0x1cf, 0x1d0, 0x1d1, 0x1d2, 0x1d3, 0x1d4, &text, &left,
                              &right, HgString(), HgString(), 9, 0xfe);
    alloyProxy = new ShellProxyItem(alloySpin, 1, &rect, 0);

    rect = Shell_PictureRect(0x1e3);
    text = Shell_PictureRect(0x1e4);
    left = Shell_PictureRect(0x1e5);
    right = Shell_PictureRect(0x1e8);
    kindSpin = new ShellSpin(&rect, m_display, 0x1e3, 0x1e3, 0x1e5, 0x1e6, 0x1e7, 0x1e8, 0x1e9, 0x1ea, &text, &left,
                             &right, HgString(), HgString(), 9, 0xfe);
    kindProxy = new ShellProxyItem(kindSpin, 1, &rect, 0);
    screen->SetItem(0, kindProxy);
    screen->SetItem(1, kindSpin);

    rect = Shell_PictureRect(0x1d5);
    text = Shell_PictureRect(0x1d6);
    down = Shell_PictureRect(0x1d7);
    up = Shell_PictureRect(0x1dd);
    fastDown = Shell_PictureRect(0x1da);
    fastUp = Shell_PictureRect(0x1e0);
    powerSpin = new ShellNumberSpin(&rect, m_display, 0x1d5, 0x1d5, 0x1d7, 0x1d8, 0x1d9, 0x1da, 0x1db, 0x1dc, 0x1dd,
                                    0x1de, 0x1df, 0x1e0, 0x1e1, 0x1e2, &text, &down, &up, &fastDown, &fastUp, 0, 0, 0, 1,
                                    10, HgString(), HgString(" hp", g_shellLanguage), 9, 0xfe);    /* 0x1023d428 */
    powerProxy = new ShellProxyItem(powerSpin, 1, &rect, 0);
    screen->SetItem(2, powerProxy);
    screen->SetItem(3, powerSpin);

    rect = Shell_PictureRect(0x1ee);
    text = Shell_PictureRect(0x1ef);
    stats = new ShellTextItem(m_display, 0x1ee, &rect, &text, 9, 0xfe);
    screen->SetItem(4, stats);

    rect = Shell_PictureRect(0x1ec);
    inner = Shell_PictureRect(0x1ed);
    weapons = new ShellPartTextList(m_display, 0x1ec, 0x1ec, -1, -1, -1, -1, -1, -1, -1, -1, -1, &rect, &inner, &none,
                                    &none, &none, 0, 9, 0xfe, 7, 5, 0xf, 0xb7, 7);

    rect = Shell_PictureRect(0x169);
    statsRect = Shell_PictureRect(0x1ef);
    weaponRect = Shell_PictureRect(0x1f0);
    engineRect = Shell_PictureRect(0x1f1);
    view = new ShellEditorView(this, &rect, 0x169, ShellEngine_Camera(), ShellEngine_ScreenRect(),
                               ShellEngine_RenderOptions(), ShellEngine_ScreenSizes(), 0.0f, 50.0f, 350.0f, gears,
                               popupButton, dropButton, armorSpin, amountSpin, alloySpin, powerSpin, kindSpin, weapons,
                               stats, &statsRect, &weaponRect, &engineRect, 5, 0xfe, 7, 0x1e, 400);

    rect = Shell_PictureRect(0x1ec);
    weaponsProxy = new ShellProxyItem(weapons, 6, &rect, 0);
    weaponsProxy->SetBinding(0, 0x13, new PickListedAction(weapons, view), 0);
    weaponsProxy->SetBinding(1, 8, new PickListedAction(weapons, view), 0);
    weaponsProxy->SetBinding(2, 8, new ApplyAction(view), 0);
    if (g_keyboardLanguage == 9) {
        weaponsProxy->SetBinding(3, 0x14, new FireGroupAction(weapons, view, 0), '!');
        weaponsProxy->SetBinding(4, 0x14, new FireGroupAction(weapons, view, 1), '@');
        weaponsProxy->SetBinding(5, 0x14, new FireGroupAction(weapons, view, 2), '#');
    } else {
        weaponsProxy->SetBinding(3, 0x13, new FireGroupAction(weapons, view, 0), '1');
        weaponsProxy->SetBinding(4, 0x13, new FireGroupAction(weapons, view, 1), '2');
        weaponsProxy->SetBinding(5, 0x13, new FireGroupAction(weapons, view, 2), '3');
    }
    screen->SetItem(5, weaponsProxy);
    screen->SetItem(6, weapons);
    screen->SetItem(7, view);

    kindProxy->SetBinding(0, 8, new ApplyAction(view), 0);
    powerProxy->SetBinding(0, 8, new ApplyAction(view), 0);
    armorProxy->SetBinding(0, 8, new ApplyAction(view), 0);
    screen->SetItem(8, armorProxy);
    screen->SetItem(9, armorSpin);
    amountProxy->SetBinding(0, 8, new ApplyAction(view), 0);
    screen->SetItem(10, amountProxy);
    screen->SetItem(0xb, amountSpin);
    alloyProxy->SetBinding(0, 8, new ApplyAction(view), 0);
    screen->SetItem(0xc, alloyProxy);
    screen->SetItem(0xd, alloySpin);

    rect = Shell_PictureRect(0x16a);
    inner = {5, 0x19, 0xce, 0x173};
    pictures = {5, 0x19, 0x65, 0x173};
    names = {0x70, 0x19, 0xce, 0x173};
    up = Shell_PictureRect(0x16b);
    down = Shell_PictureRect(0x16d);
    parts = new ShellPartsList(m_display, 0x16a, 0x16a, 0x16b, 0x16b, 0x16c, -1, -1, -1, 0x16d, 0x16d, 0x16e, &rect,
                               &inner, &up, &none, &down, 0, 0xb, 0, 9, 0xfe, &pictures, &names, ShellEngine_Camera(),
                               ShellEngine_ScreenSizes(), ShellEngine_ScreenRect());
    screen->SetItem(0xe, parts);

    for (int i = 0; i < 11; i++) {
        int picture = 0x16f + i * 4;     /* normal, hover, disabled, selected */

        rect = Shell_PictureRect(picture);
        categories[i] = new ShellCategoryButton(2, &rect, m_display, picture + 2, picture, picture + 1, picture + 3);
        categories[i]->SetBinding(0, 8, new PartsPageAction(parts, i), 0);
        categories[i]->SetBinding(1, 8, new DrawItemAction(parts), 0);
        screen->SetItem(0xf + i, categories[i]);
    }

    rect = Shell_PictureRect(0x19c);
    clearButton = new ShellButton(3, &rect, m_display, 0x19b, 0x19c, 0x19d, 0x19e, 1);
    clearButton->SetBinding(0, 8, new SetValueAction(this, 0x2b, 0), 0);
    clearButton->SetBinding(1, 8, new SetStringAction(this, 0x13, g_textAreYouSureYouWantToClearYourGear), 0);
    clearButton->SetBinding(2, 8, new PushScreenAction(this, 0x48), 0);
    screen->SetItem(0x1a, clearButton);

    rect = Shell_PictureRect(0x1a4);
    saveButton = new ShellButton(8, &rect, m_display, 0x1a3, 0x1a4, 0x1a5, 0x1a6, 1);
    saveButton->SetBinding(0, 8, new SlowGateAction(view, 1, new SetValueAction(this, 0x2b, 1)), 0);
    saveButton->SetBinding(1, 8, new SlowGateAction(view, 1, new SetStringAction(this, 0x13,
                                 g_textAreYouSureYouWantToAcceptThisGearWithSuc)), 0);
    saveButton->SetBinding(2, 8, new SlowGateAction(view, 1, new PushScreenAction(this, 0x48)), 0);
    saveButton->SetBinding(3, 8, new SlowGateAction(view, 0, new GearStringsAction(this, gears, 5, 6)), 0);
    saveButton->SetBinding(4, 8, new SlowGateAction(view, 0, new NewFileAction(this, gears, 5, 6)), 0);
    saveButton->SetBinding(5, 8, new SlowGateAction(view, 0, new WriteGearAction(this, view, 5, 6)), 0);
    saveButton->SetBinding(6, 8, new SlowGateAction(view, 0, new PilotGearAction(this, gears)), 0);
    saveButton->SetBinding(7, 8, new SlowGateAction(view, 0, new GotoValueAction(this, 1)), 0);
    saveProxy = new ShellProxyItem(saveButton, 3, &rect, 1);
    saveProxy->SetBinding(0, 5, new LegalCheckAction(view, gears, saveButton), 0);
    saveProxy->SetBinding(1, 5, new LegalMessageAction(view, gears), 0);
    saveProxy->SetBinding(2, 7, new ShowMessageAction(view, 0), 0);
    screen->SetItem(0x1b, saveProxy);
    screen->SetItem(0x1c, saveButton);

    rect = Shell_PictureRect(0x1a0);
    backButton = new ShellButton(1, &rect, m_display, 0x19f, 0x1a0, 0x1a1, 0x1a2, 1);
    backButton->SetBinding(0, 8, new GotoValueAction(this, 1), 0);
    screen->SetItem(0x1d, backButton);

    popupButton->SetBinding(0, 8, new SetValueAction(this, 0x2b, 2), 0);
    popupButton->SetBinding(1, 8, new SetValueAction(this, 4, 1), 0);
    popupButton->SetBinding(2, 8, new PickedWordValueAction(this, view, 6), 0);
    popupButton->SetBinding(3, 8, new PartPopupAction(this, view, 0x34, -1, 0x37, 0x35, 0x38, -1), 0);
    screen->SetItem(0x1e, popupButton);
    dropButton->SetBinding(0, 8, new DropPickedAction(view), 0);
    screen->SetItem(0x1f, dropButton);

    rect = Shell_PictureRect(0x1af);
    gearsProxy = new ShellProxyItem(gears, 4, &rect, 0);
    gearsProxy->SetBinding(0, 8, new GearNameStringAction(this, 5, gears), 0);
    gearsProxy->SetBinding(1, 8, new GearFileStringAction(this, 6, gears), 0);
    gearsProxy->SetBinding(2, 8, new IfEditingAction(gears, new ReloadGearAction(this, view, 6), 0), 0);
    gearsProxy->SetBinding(3, 8, new ApplyAction(view), 0);
    gearsProxy2 = new ShellProxyItem(gearsProxy, 1, &rect, 1);
    gearsProxy2->SetBinding(0, 8, new IfEditingAction(gears, new SaveTempAction(view, gears), 1), 0);
    screen->SetItem(0x20, gearsProxy2);
    screen->SetItem(0x21, gearsProxy);
    screen->SetItem(0x22, gears);

    for (int i = 0; i < 10; i++)
        categories[i]->SetNext(categories[i + 1]);
    categories[10]->SetNext(categories[0]);
    categories[0]->Select();

    {
        ShellBoundItem *others[10];
        ShellCategoryButton *otherButtons[10];

        for (int i = 0; i < 10; i++) {
            others[i] = categories[i + 1];
            otherButtons[i] = categories[i + 1];
        }
        screen->SetBinding(0, 0, new FillAlloysAction(this, alloySpin), 0);
        screen->SetBinding(1, 0, new FillArmorsAction(this, armorSpin), 0);
        screen->SetBinding(2, 2, new IfValuesAction(this, 0x2b, 0, 0x2a, 1, new UnloadViewAction(view)), 0);
        screen->SetBinding(3, 2, new IfValuesAction(this, 0x2b, 0, 0x2a, 1, new ClearStringAction(this, 6)), 0);
        screen->SetBinding(4, 2, new IfValuesAction(this, 0x2b, 0, 0x2a, 1, new ClearStringAction(this, 5)), 0);
        screen->SetBinding(5, 2, new IfValuesAction(this, 0x2b, 0, 0x2a, 1, new NewNameAction(gears)), 0);
        screen->SetBinding(6, 2, new IfValuesAction(this, 0x2b, 0, 0x2a, 1, new DrawItemAction(view)), 0);
        screen->SetBinding(7, 0x13, new ScrollPartsAction(parts, 1), 0x26);
        screen->SetBinding(8, 0x13, new ScrollPartsAction(parts, 0), 0x28);
        screen->SetBinding(9, 0x21, new PickedGearCheckAction(this, view, popupButton), 0);
        screen->SetBinding(10, 0x21, new PickedCheckAction(view, dropButton), 0);
        screen->SetBinding(0xb, 0x21, new ModelCheckAction(view, clearButton), 0);
        screen->SetBinding(0xc, 1, new SetValueAction(this, 5, 0), 0);
        partsTurn = new PartsTurnAction(0x32, parts, -1, 0.0f, 3.0f, 0.0f);
        screen->SetBinding(0xd, 0x20, partsTurn, 0);
        turnRight = new PeriodicAction(0, new KeyTurnAction(view, m_display->Keyboard(), 0, 7.0f, 0, 0x27));
        screen->SetBinding(0xe, 0x20, turnRight, 0);
        turnLeft = new PeriodicAction(0, new KeyTurnAction(view, m_display->Keyboard(), 0, -7.0f, 0, 0x25));
        screen->SetBinding(0xf, 0x20, turnLeft, 0);
        screen->SetBinding(0x10, 0, new StartPeriodicAction(partsTurn, turnRight, turnLeft), 0);
        screen->SetBinding(0x11, 1, new StopPeriodicAction(partsTurn, turnRight, turnLeft), 0);
        screen->SetBinding(0x12, 2, new IfNonzeroAction(this, 4, new SetPickedWordAction(this, view, 6)), 0);
        screen->SetBinding(0x13, 2, new IfNonzeroAction(this, 4, new ApplyAction(view)), 0);
        screen->SetBinding(0x14, 2, new SetValueAction(this, 4, 0), 0);
        screen->SetBinding(0x15, 0, new SetValueAction(this, 4, 0), 0);
        screen->SetBinding(0x16, 0, new IfNonzeroAction(this, 5, new PilotGearStringAction(this, 6)), 0);
        screen->SetBinding(0x17, 0, new IfNonzeroAction(this, 5, new FillGearsAction(gears)), 0);
        screen->SetBinding(0x18, 0, new IfNonzeroAction(this, 5, new SelectGearAction(this, 6, gears)), 0);
        screen->SetBinding(0x19, 0, new IfNonzeroAction(this, 5, new PilotGearAction(this, gears)), 0);
        screen->SetBinding(0x1a, 0, new IfNonzeroAction(this, 5, new GearNameStringAction(this, 5, gears)), 0);
        screen->SetBinding(0x1b, 0, new IfNonzeroAction(this, 5, new GearFileStringAction(this, 6, gears)), 0);
        screen->SetBinding(0x1c, 0, new IfNonzeroAction(this, 5, new LoadGearAction(this, view, 6)), 0);
        screen->SetBinding(0x1d, 0, new EnableButtonsAction(others, 1), 0);
        screen->SetBinding(0x1e, 0x21, new PartsFollowAction(this, view, parts, categories[0], otherButtons), 0);
        screen->SetBinding(0x1f, 1, new DeleteTempAction(), 0);
        rect = Shell_PictureRect(0x1eb);
        screen->SetBinding(0x20, 0, new PriorityTextAction(this, m_display, &rect, 9, 0xfe), 0);
        screen->SetBinding(0x21, 2, new PriorityTextAction(this, m_display, &rect, 9, 0xfe), 0);
        screen->SetBinding(0x22, 1, new SetValueAction(this, 5, 1), 0);
        screen->SetBinding(0x23, 2, new IfValuesAction(this, 0x2b, 1, 0x2a, 1, new GearStringsAction(this, gears, 5, 6)),
                           0);
        screen->SetBinding(0x24, 2, new IfValuesAction(this, 0x2b, 1, 0x2a, 1, new NewFileAction(this, gears, 5, 6)), 0);
        screen->SetBinding(0x25, 2, new IfValuesAction(this, 0x2b, 1, 0x2a, 1, new WriteGearAction(this, view, 5, 6)),
                           0);
        screen->SetBinding(0x26, 2, new IfValuesAction(this, 0x2b, 1, 0x2a, 1, new PilotGearAction(this, gears)), 0);
        screen->SetBinding(0x27, 2, new IfValuesAction(this, 0x2b, 1, 0x2a, 1, new GotoValueAction(this, 1)), 0);
    }
}
