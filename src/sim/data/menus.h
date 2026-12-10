/* The in-game menus (orders, formations, squad channels), named. Their texts are set by Menu_SetFormationTexts
   when the language is loaded (the original held the text slots' addresses until then); their routines are numbers
   (src/sim/routines.h), called by name in misc/menucalls.c. */
#ifndef HG_SIM_DATA_MENUS_H
#define HG_SIM_DATA_MENUS_H


#include <stdint.h>
#include "../util/access.h"
#include "../routines.h"

typedef struct MenuList0 {
    uint32_t routine;           /* the text routine (RT_*), 0 none */
    uint32_t count;
} MenuList0;
typedef struct MenuList7 {
    uint32_t routine;           /* the text routine (RT_*), 0 none */
    uint32_t count;
    const char *text[7];        /* set by Menu_SetFormationTexts */
} MenuList7;
typedef struct MenuList8 {
    uint32_t routine;           /* the text routine (RT_*), 0 none */
    uint32_t count;
    const char *text[8];        /* set by Menu_SetFormationTexts */
} MenuList8;
typedef struct MenuList14 {
    uint32_t routine;           /* the text routine (RT_*), 0 none */
    uint32_t count;
    const char *text[14];        /* set by Menu_SetFormationTexts */
} MenuList14;
typedef struct MenuOption {
    uint32_t type;
    uint32_t cur;
    void *list;                 /* its option list (MenuList*) */
    uint32_t arg;
    uint32_t setup;             /* 0x10 the routines (RT_*), 0 none */
    uint32_t get;               /* 0x14 */
    uint32_t set;               /* 0x18 */
    uint32_t index;             /* 0x1c */
    uint32_t ctx;               /* 0x20 */
    uint32_t word24;
} MenuOption;
struct Menu;
typedef struct MenuItem {
    uint32_t flags;
    const char *text;           /* set by Menu_SetFormationTexts */
    uint32_t draw;              /* the drawing routine (RT_*), 0 none */
    MenuOption *option;
    struct Menu *submenu;       /* the menu this item opens (data/menus9.c), 0 none */
} MenuItem;
#if UINTPTR_MAX == 0xffffffffu
#endif
/* A menu (Menu_DrawTop, the item routines). `state` is its run state: 0 new, 1 its first frame, 2 running, 3 open the
   selected item's sub-menu, 4 / 5 close. `items` has room for more than `count` in the
   channel menus (16): their spare "no squad mate" item sits at index count, and Menu_FillSlotEntries builds entries
   up to count + 2. */
typedef struct Menu {
    HgWord state;
    const char *title;          /* its title text, 0 none (set by Menu_SetFormationTexts) */
    uint32_t word08;
    HgWord count;
    HgWord selected;
    MenuCheckRt check;          /* the check routine (Menu_Check), Cockpit_Load */
    MenuItem *items;
} Menu;
#define MENU_ITEMS(m) ((m)->items)

extern MenuList7 g_menuFormationList;  /* (was 0x1012df78) */
extern MenuList8 g_menuSquadOrderList;  /* (was 0x1012dfc0) */
extern MenuList14 g_menuUnitStateList;  /* (was 0x1012e008) */
extern MenuList0 g_menuEmptyList;  /* (was 0x1015d0a8) */
extern MenuOption g_menuOptCurrentForm;  /* (was 0x1012e050) */
extern MenuOption g_menuOptStatus;  /* (was 0x1012e078) */
extern MenuOption g_menuOptStatus2;  /* (was 0x1012e0a0) */
extern MenuOption g_menuOptStatus3;  /* (was 0x1012e0c8) */
extern MenuOption g_menuOptStatus4;  /* (was 0x1012e0f0) */
extern MenuOption g_menuOptStatus5;  /* (was 0x1012e118) */
extern MenuOption g_menuOptEchelonLeft;  /* (was 0x1012e190) */
extern MenuOption g_menuOptEchelonRight;  /* (was 0x1012e1b8) */
extern MenuOption g_menuOptLineAbreast;  /* (was 0x1012e1e0) */
extern MenuOption g_menuOptLineAstern;  /* (was 0x1012e208) */
extern MenuOption g_menuOptVForm;  /* (was 0x1012e230) */
extern MenuOption g_menuOptWedge;  /* (was 0x1012e258) */
extern MenuOption g_menuOptFlankMyTarget;  /* (was 0x1012e280) */
extern MenuOption g_menuOptScoutMyTarget;  /* (was 0x1012e2a8) */
extern MenuOption g_menuOptGetToCover;  /* (was 0x1012e2d0) */
extern MenuOption g_menuOptAttackMyTarget;  /* (was 0x1012e2f8) */
extern MenuOption g_menuOptEngageAtWill2;  /* (was 0x1012e320) */
extern MenuOption g_menuOptReturnToFormation;  /* (was 0x1012e348) */
extern MenuOption g_menuOptDefendMyTarget;  /* (was 0x1012e370) */
extern MenuOption g_menuOptFlankMyTarget2;  /* (was 0x1012e3c0) */
extern MenuOption g_menuOptMessageLine1;  /* (was 0x1012e488) */
extern MenuOption g_menuOptMessageLine2;  /* (was 0x1012e4b0) */
extern MenuOption g_menuOptMessageLine3;  /* (was 0x1012e4d8) */
extern Menu g_menuMissionChannel;  /* "MissionChannel" (was 0x1012e500) */
extern MenuItem g_menuMissionChannelItems[16];
extern Menu g_menuChangeFormation2;  /* "ChangeFormation2" (was 0x1012e658) */
extern MenuItem g_menuChangeFormation2Items[16];
extern Menu g_menuCommandSquad2;  /* "CommandSquad2" (was 0x1012e7b0) */
extern MenuItem g_menuCommandSquad2Items[16];
extern Menu g_menuSquadMate1Channel;  /* "SquadMate1Channel" (was 0x1012e908) */
extern MenuItem g_menuSquadMate1ChannelItems[16];
extern Menu g_menuSquadMate2Channel;  /* "SquadMate2Channel" (was 0x1012ea60) */
extern MenuItem g_menuSquadMate2ChannelItems[16];
extern Menu g_menuCommandPoint42;  /* "CommandPoint42" (was 0x1012ebb8) */
extern MenuItem g_menuCommandPoint42Items[16];
extern Menu g_menuCommandPoint52;  /* "CommandPoint52" (was 0x1012ed10) */
extern MenuItem g_menuCommandPoint52Items[16];
extern Menu g_menuSquadMate6Channel;  /* "SquadMate6Channel" (was 0x1012ee68) */
extern MenuItem g_menuSquadMate6ChannelItems[16];
extern Menu g_menuSquadMate5Channel;  /* "SquadMate5Channel" (was 0x1012efc0) */
extern MenuItem g_menuSquadMate5ChannelItems[16];
extern Menu g_menuSquadMate4Channel;  /* "SquadMate4Channel" (was 0x1012f118) */
extern MenuItem g_menuSquadMate4ChannelItems[16];
extern Menu g_menuSquadMate3Channel;  /* "SquadMate3Channel" (was 0x1012f270) */
extern MenuItem g_menuSquadMate3ChannelItems[16];
extern Menu g_menuSquadMate2Channel2;  /* "SquadMate2Channel" (was 0x1012f3c8) */
extern MenuItem g_menuSquadMate2Channel2Items[16];
extern Menu g_menuSquadMate1Channel2;  /* "SquadMate1Channel" (was 0x1012f520) */
extern MenuItem g_menuSquadMate1Channel2Items[16];


/* A slider's pictures (g_menuSlider, the list of a slider option such as brightness or the volumes): the bar and the
   knob shape names, language 0 then the others, each name followed by an unused
   word. Menu_DrawItem loads them (and with the light level on, turns their 8th letter into 'G'). */
typedef struct MenuSlider {
    char *bar;              /* +0x0: language 0 */
    uint32_t at04;
    char *barOther;         /* +0x8: other languages */
    uint32_t at0c;
    char *knob;             /* +0x10 */
    uint32_t at14;
    char *knobOther;        /* +0x18 */
    uint32_t at1c;
} MenuSlider;
#if UINTPTR_MAX == 0xffffffffu
typedef char MenuSliderSize[sizeof(MenuSlider) == 0x20 ? 1 : -1];
#endif

#endif
