#include "../private.h"

#include "ryolib/audio/audio.h"

#include <SDL3/SDL_audio.h>
#include <SDL3_mixer/SDL_mixer.h>

namespace ryo {
    struct InternalAudioEngine {
        MIX_Mixer* mixer = nullptr;
    };

    struct InternalAudio {
        MIX_Audio* audio = nullptr;
        unsigned int refCount = 0;
    };

    struct InternalSound {
        InternalAudio* audio = nullptr;
        MIX_Track* track = nullptr;
    };

    struct InternalAudioStream {
        SDL_AudioStream* stream = nullptr;
        MIX_Track* track = nullptr;
        SDL_AudioFormat format = SDL_AUDIO_S16;
        uint16_t channels = 0;
        uint32_t bufferFrames = 0;
    };

    extern unsigned int _num_audio_engines;
}