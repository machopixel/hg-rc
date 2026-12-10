#ifndef HG_SIM_SOUND_SOUND_ERROR_H
#define HG_SIM_SOUND_SOUND_ERROR_H
#include <stdint.h>
#include "../ai/entry_collect.h"
#include "../util/access.h"

/* The name of a DirectSound error code ("DSERR_..."), or "Unknown HRESULT". */
const char *__cdecl Sound_ErrorName(int32_t hr);

#endif
