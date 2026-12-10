#include "../ai/entry_collect.h"
#include "../../platform/plat.h"
#include "../debug/mono_clear.h"
#include "sky_set.h"
#include "../misc/menu_key.h"
#include "../world/str_compare.h"
#include "../crt/crt_c.h"
#include "../../net/hgnet.h"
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
#include "../crt/str_compare.h"
#include "../files/path_strip.h"
#include "anet_attach.h"

/* 1.2 (Anet_Attach("ANET2.DLL"), HGSIM12 0x100302e0): [0x1015eb68] = GetModuleHandleA("ANET2.DLL"), the ANET the shell
   had loaded, then 0x1003be30 bound its 55 functions by name. The network helpers are part of the program now
   (src/net/hgnet.h), so there is nothing to find or bind: the
   helpers say whether the shell opened a session (non-zero) or not (0, as 1.2's missing module). Case 'N' ignores
   the result, as in 1.2. */
// FUNCTION: HGSIM 0x1003c5a0
uint32_t __cdecl Net_AttachSession(void)
{
    g_netLibrary = HgNet_Present();
    return g_netLibrary;
}
