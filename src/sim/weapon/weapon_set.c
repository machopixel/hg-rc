#include "../menu/weapon_set.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../world/str_compare.h"
#include "../data/weapons.h"
#include "../data/weapons_table.h"
#include "../data/texts.h"
#include "../crt/str_compare.h"
#include "weapon_set.h"


// FUNCTION: HGSIM 0x10074710
void __cdecl Weapon_SetNames(void)
{
    Str_Copy(g_weaponDefs[0].name, g_text.lmg);
    Str_Copy(g_weaponDefs[1].name, g_text.hmg);
    Str_Copy(g_weaponDefs[2].name, g_text.lac);
    Str_Copy(g_weaponDefs[3].name, g_text.mac);
    Str_Copy(g_weaponDefs[4].name, g_text.hac);
    Str_Copy(g_weaponDefs[5].name, g_text.lfg);
    Str_Copy(g_weaponDefs[6].name, g_text.sc);
    Str_Copy(g_weaponDefs[7].name, g_text.fgc);
    Str_Copy(g_weaponDefs[8].name, g_text.dpg);
    Str_Copy(g_weaponDefs[9].name, g_text.apm);
    Str_Copy(g_weaponDefs[10].name, g_text.lgm);
    Str_Copy(g_weaponDefs[11].name, g_text.hgm);
    Str_Copy(g_weaponDefs[12].name, g_text.apgl);
    Str_Copy(g_weaponDefs[13].name, g_text.lgl);
    Str_Copy(g_weaponDefs[14].name, g_text.hgl);
    Str_Copy(g_weaponDefs[15].name, g_text.lrp8);
    Str_Copy(g_weaponDefs[16].name, g_text.lrp16);
    Str_Copy(g_weaponDefs[17].name, g_text.lrp24);
    Str_Copy(g_weaponDefs[18].name, g_text.lrp32);
    Str_Copy(g_weaponDefs[19].name, g_text.mrp9);
    Str_Copy(g_weaponDefs[20].name, g_text.mrp18);
    Str_Copy(g_weaponDefs[21].name, g_text.mrp36);
    Str_Copy(g_weaponDefs[22].name, g_text.hrp24);
    Str_Copy(g_weaponDefs[23].name, g_text.hrp48);
    Str_Copy(g_weaponDefs[24].name, g_text.irp10);
    Str_Copy(g_weaponDefs[25].name, g_text.irp20);
    Str_Copy(g_weaponDefs[26].name, g_text.irp30);
    Str_Copy(g_weaponDefs[27].name, g_text.atm);
    Str_Copy(g_weaponDefs[28].name, g_text.hg);
    Str_Copy(g_weaponDefs[29].name, g_text.lbzk);
    Str_Copy(g_weaponDefs[30].name, g_text.mbzk);
    Str_Copy(g_weaponDefs[31].name, g_text.hbzk);
    Str_Copy(g_weaponDefs[32].name, g_text.rfb);
    Str_Copy(g_weaponDefs[33].name, g_text.slc);
    Str_Copy(g_weaponDefs[34].name, g_text.llc);
    Str_Copy(g_weaponDefs[35].name, g_text.hlc);
    Str_Copy(g_weaponDefs[36].name, g_text.lrg);
    Str_Copy(g_weaponDefs[37].name, g_text.lpa);
    Str_Copy(g_weaponDefs[38].name, g_text.hwg);
    Str_Copy(g_weaponDefs[39].name, g_text.hhg);
    Str_Copy(g_weaponDefs[40].name, g_text.glc);
    Str_Copy(g_weaponDefs[41].name, g_text.agm);
    Str_Copy(g_weaponDefs[42].name, g_text.agmk);
    Str_Copy(g_weaponDefs[43].name, g_text.hfg);
    Str_Copy(g_weaponDefs[44].name, g_text.hrg);
    Str_Copy(g_weaponDefs[45].name, g_text.hpa);
}
