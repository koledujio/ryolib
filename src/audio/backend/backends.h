#pragma once

#if defined(RYO_AUDIO_STUB)
#include "stub/audio.h"
#endif

#if defined(RYO_AUDIO_MINIAUDIO)
#include "miniaudio/audio.h"
#endif

#if defined(RYO_AUDIO_SDL_MIXER)
#include "sdl_mixer/audio.h"
#endif
