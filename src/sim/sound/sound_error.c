#include "../ai/entry_collect.h"
#include "../../platform/plat.h"
#include "../debug/mono_clear.h"
#include "../net/sky_set.h"
#include "../misc/menu_key.h"
#include "../world/str_compare.h"
#include "../crt/crt_c.h"
#include "../hud/screen_state.h"
#include "../data/renderstate.h"
#include "../platform/drivers.h"
#include "../data/display.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "sound_error.h"
static const char g_strUnknownHRESULT[16] = "Unknown HRESULT";  /* Unknown HRESULT (was 0x1013a68c) */
static const char g_strDSERRUNSUPPORTED[20] = "DSERR_UNSUPPORTED";  /* DSERR_UNSUPPORTED (was 0x1013a5f8) */
static const char g_strDSERRUNINITIALIZED[20] = "DSERR_UNINITIALIZED";  /* DSERR_UNINITIALIZED (was 0x1013a678) */
static const char g_strDSERRPRIOLEVELNEEDED[24] = "DSERR_PRIOLEVELNEEDED";  /* DSERR_PRIOLEVELNEEDED (was 0x1013a5bc) */
static const char g_strDSERROUTOFMEMORY[20] = "DSERR_OUTOFMEMORY";  /* DSERR_OUTOFMEMORY (was 0x1013a5d4) */
static const char g_strDSERROTHERAPPHASPRIO[24] = "DSERR_OTHERAPPHASPRIO";  /* DSERR_OTHERAPPHASPRIO (was 0x1013a660) */
static const char g_strDSERRNODRIVER[16] = "DSERR_NODRIVER";  /* DSERR_NODRIVER (was 0x1013a60c) */
static const char g_strDSERRNOAGGREGATION[20] = "DSERR_NOAGGREGATION";  /* DSERR_NOAGGREGATION (was 0x1013a638) */
static const char g_strDSERRINVALIDPARAM[20] = "DSERR_INVALIDPARAM";  /* DSERR_INVALIDPARAM (was 0x1013a584) */
static const char g_strDSERRINVALIDCALL[20] = "DSERR_INVALIDCALL";  /* DSERR_INVALIDCALL (was 0x1013a598) */
static const char g_strDSERRGENERIC[16] = "DSERR_GENERIC";  /* DSERR_GENERIC (was 0x1013a5ac) */
static const char g_strDSERRCONTROLUNAVAIL[24] = "DSERR_CONTROLUNAVAIL";  /* DSERR_CONTROLUNAVAIL (was 0x1013a56c) */
static const char g_strDSERRBUFFERLOST[20] = "DSERR_BUFFERLOST";  /* DSERR_BUFFERLOST (was 0x1013a64c) */
static const char g_strDSERRBADFORMAT[16] = "DSERR_BADFORMAT";  /* DSERR_BADFORMAT (was 0x1013a5e8) */
static const char g_strDSERRALREADYINITIALIZED[28] = "DSERR_ALREADYINITIALIZED";  /* DSERR_ALREADYINITIALIZED (was 0x1013a61c) */
static const char g_strDSERRALLOCATED[16] = "DSERR_ALLOCATED";  /* DSERR_ALLOCATED (was 0x1013a55c) */

// FUNCTION: HGSIM 0x10039540
const char *__cdecl Sound_ErrorName(int32_t hr)
{
    const char *text;

    switch ((uint32_t)hr) {
    case 0x8878000au: text = g_strDSERRALLOCATED; break;     /* DSERR_ALLOCATED */
    case 0x8878001eu: text = g_strDSERRCONTROLUNAVAIL; break;     /* DSERR_CONTROLUNAVAIL */
    case 0x80070057u: text = g_strDSERRINVALIDPARAM; break;     /* DSERR_INVALIDPARAM */
    case 0x88780032u: text = g_strDSERRINVALIDCALL; break;     /* DSERR_INVALIDCALL */
    case 0x80004005u: text = g_strDSERRGENERIC; break;     /* DSERR_GENERIC */
    case 0x88780046u: text = g_strDSERRPRIOLEVELNEEDED; break;     /* DSERR_PRIOLEVELNEEDED */
    case 0x8007000eu: text = g_strDSERROUTOFMEMORY; break;     /* DSERR_OUTOFMEMORY */
    case 0x88780064u: text = g_strDSERRBADFORMAT; break;     /* DSERR_BADFORMAT */
    case 0x80004001u: text = g_strDSERRUNSUPPORTED; break;     /* DSERR_UNSUPPORTED */
    case 0x88780078u: text = g_strDSERRNODRIVER; break;     /* DSERR_NODRIVER */
    case 0x88780082u: text = g_strDSERRALREADYINITIALIZED; break;     /* DSERR_ALREADYINITIALIZED */
    case 0x80040110u: text = g_strDSERRNOAGGREGATION; break;     /* DSERR_NOAGGREGATION */
    case 0x88780096u: text = g_strDSERRBUFFERLOST; break;     /* DSERR_BUFFERLOST */
    case 0x887800a0u: text = g_strDSERROTHERAPPHASPRIO; break;     /* DSERR_OTHERAPPHASPRIO */
    case 0x887800aau: text = g_strDSERRUNINITIALIZED; break;     /* DSERR_UNINITIALIZED */
    default: text = g_strUnknownHRESULT; break;              /* "Unknown HRESULT" */
    }
    return text;
}
