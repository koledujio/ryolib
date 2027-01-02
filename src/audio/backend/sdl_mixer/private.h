#pragma once

#include "audio.h"

#include "ryolib/debug/assert.h"

#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_error.h>
#include <SDL3_mixer/SDL_mixer.h>

namespace ryo {
    constexpr uint32_t kSDLMixerMaxBufferFrames = 1024u * 1024u;
    constexpr uint32_t kSDLMixerMaxSampleRate = 384000u;

    bool _sdlToAudioFormat(AudioFormat format, SDL_AudioFormat& result);
    uint32_t _sdlBytesPerFrame(SDL_AudioFormat format, uint16_t channels);
}
