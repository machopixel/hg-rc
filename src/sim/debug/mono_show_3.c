#include "../ai/group_give.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../ai/hudobj_fill.h"
#include "mono_clear.h"
#include "../files/crt_f.h"
#include "../data/objectives.h"
#include "../data/missions.h"
#include "../data/mono.h"
#include "../data/orders.h"
#include "../data/strings10.h"
#include "../crt/crt_f_4.h"
#include "mono_blank.h"
#include "mono_show_3.h"
static const char g_strTertiaryB[12] = "Tertiary ";  /* Tertiary  (was 0x10131260) */
static const char g_strTertiary[12] = "Tertiary ";  /* Tertiary  (was 0x10131248) */
static const char g_strStarFmtDMissionSuccessfulAtFmtDSec[40] = "Star %d mission: Successful at %d sec";  /* Star %d mission: Successful at %d sec (was 0x101311bc) */
static const char g_strStarFmtDMissionOutOfTimeAtFmtDSec[40] = "Star %d mission: Out of time at %d sec";  /* Star %d mission: Out of time at %d sec (was 0x10131208) */
static const char g_strStarFmtDMissionInProgress[32] = "Star %d mission: in progress";  /* Star %d mission: in progress (was 0x1013119c) */
static const char g_strStarFmtDMissionFmtDSecLeft[32] = "Star %d mission: %d sec left";  /* Star %d mission: %d sec left (was 0x1013117c) */
static const char g_strStarFmtDMissionFailedAtFmtDSec[36] = "Star %d mission: Failed at %d sec";  /* Star %d mission: Failed at %d sec (was 0x101311e4) */
static const char g_strSecondary[12] = "Secondary";  /* Secondary (was 0x1013123c) */
static const char g_strReturn[12] = "Return   ";  /* Return    (was 0x10131254) */
static const char g_strPrimary[12] = "Primary  ";  /* Primary   (was 0x10131230) */
static const char g_strInactive[12] = "inactive   ";  /* inactive    (was 0x101312d8) */
static const char g_strInProgress[12] = "in progress";  /* in progress (was 0x101312cc) */
static const char g_strFmtSSuccessfulAtFmt33dSecFmtS[32] = "%s successful at %3.3d sec   %s";  /* %s successful at %3.3d sec   %s (was 0x1013128c) */
static const char g_strFmtSFmtSFmtSB[24] = "%s %s             %s";  /* %s %s             %s (was 0x101312fc) */
static const char g_strFmtSFmtSFmt33dSecFmtS[24] = "%s %s   %3.3d sec   %s";  /* %s %s   %3.3d sec   %s (was 0x101312e4) */
static const char g_strFmtSFailedAtFmt33dSecFmtS[32] = "%s failed     at %3.3d sec   %s";  /* %s failed     at %3.3d sec   %s (was 0x101312ac) */
static const char g_strFmt22sFmt22dFmtSFmt33s[24] = "%2.2s  %2.2d %s: %3.3s";  /* %2.2s  %2.2d %s: %3.3s (was 0x10131274) */
static const char g_strEmptyE[4] = "  ";  /*    (was 0x10131270) */
static const char g_strEmptyD[4] = "=>";  /* => (was 0x1013126c) */


// FUNCTION: HGSIM 0x10012af0
void __cdecl Mono_ShowMissions(int star)
{
    char line[0x100];
    char head[0x110];
    MissionSide *p = &g_missions.sides[star];
    int attr = 7;
    int32_t a, b, i;

    switch (p->outcome) {
    case 0:
        if (p->timeLimit > 0)
            Crt_SPrintf(line, (g_strStarFmtDMissionFmtDSecLeft), star, (int)((uint32_t)p->timeLimit - (((uint32_t)g_objectiveTime) - (uint32_t)p->startTime)));
        else
            Crt_SPrintf(line, (g_strStarFmtDMissionInProgress), star);
        break;
    case 2:
        Crt_SPrintf(line, (g_strStarFmtDMissionSuccessfulAtFmtDSec), star, p->endTime);
        break;
    case 3:
        Crt_SPrintf(line, (g_strStarFmtDMissionFailedAtFmtDSec), star, p->endTime);
        break;
    case 4:
        Crt_SPrintf(line, (g_strStarFmtDMissionOutOfTimeAtFmtDSec), star, p->endTime);
        break;
    default:
        break;      /* 1 and above 4: the line is printed as the stack had it (kept) */
    }
    if (g_monoEnabled != 0)
        Mono_PutText(line, 0, 3, (short)attr);
    if (((int32_t)g_mono.listFirst) == -1) {
        g_mono.listFirst = 0;
        a = p->rowCount - 1;
        g_mono.listLast = a < 0x14 ? a : 0x14;
    }
    if (((int32_t)g_mono.objectiveRow) < ((int32_t)g_mono.listFirst)) {
        if (((int32_t)g_mono.objectiveRow) > 0) {
            g_mono.listFirst = g_mono.objectiveRow;
            a = ((int32_t)g_mono.listFirst) + 0x14;
            b = p->rowCount - 1;
            g_mono.listLast = a < b ? a : b;
            Mono_BlankRows();
        } else {
            g_mono.objectiveRow = g_mono.listFirst;
        }
    } else if (((int32_t)g_mono.objectiveRow) > ((int32_t)g_mono.listLast)) {
        if (((int32_t)g_mono.objectiveRow) < p->rowCount) {
            g_mono.listLast = g_mono.objectiveRow;
            a = ((int32_t)g_mono.listLast) - 0x14;
            g_mono.listFirst = a > 0 ? a : 0;
            Mono_BlankRows();
        } else {
            g_mono.objectiveRow = g_mono.listLast;
        }
    }
    for (i = ((int32_t)g_mono.listFirst); i <= ((int32_t)g_mono.listLast); i++) {
        MissionRow *e = &g_missions.sides[star].rows[i];
        const char *kind, *mark, *name, *state;

        attr = 7;
        if (e->active != 0)
            attr |= 8;
        switch ((uint32_t)e->category - 1u) {
        case 0:
            kind = (g_strPrimary);
            break;
        case 1:
            kind = (g_strSecondary);
            break;
        case 3:
            kind = (g_strTertiary);
            break;
        case 7:
            kind = (g_strReturn);
            break;
        default:
            kind = (g_strTertiaryB);
            break;
        }
        name = Pairs_Find((short)(uint16_t)e->type, g_orderEventCodes, 0x13);
        mark = ((int32_t)g_mono.objectiveRow) == i ? (g_strEmptyD) : (g_strEmptyE);
        Crt_SPrintf(head, (g_strFmt22sFmt22dFmtSFmt33s), mark, i, kind, name);
        switch (e->state) {
        case 5:
            Crt_SPrintf(line, (g_strFmtSSuccessfulAtFmt33dSecFmtS), head, e->endTime, e->text);
            break;
        case 6:
            Crt_SPrintf(line, (g_strFmtSFailedAtFmt33dSecFmtS), head, e->endTime, e->text);
            break;
        default:
            state = e->active != 0 ? (g_strInProgress) : (g_strInactive);
            if (e->timeLimit > 0 && e->active != 0)
                Crt_SPrintf(line, (g_strFmtSFmtSFmt33dSecFmtS), head, state,
                            (int)((uint32_t)e->timeLimit - (((uint32_t)g_objectiveTime) - (uint32_t)e->startTime)), e->text);
            else
                Crt_SPrintf(line, (g_strFmtSFmtSFmtSB), head, state, e->text);
            break;
        }
        if (g_monoEnabled != 0)
            Mono_PutText(line, 0, (short)(i - ((int32_t)g_mono.listFirst) + 4), (short)attr);
    }
}
