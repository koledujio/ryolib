#include "../private.h"

namespace ryo {
    bool _sdlToAudioFormat(const AudioFormat format, SDL_AudioFormat& result) {
        switch (format) {
            case AUDIO_FORMAT_S16:
                result = SDL_AUDIO_S16;
                return true;
            case AUDIO_FORMAT_F32:
                result = SDL_AUDIO_F32;
                return true;
            default:
                return false;
        }
    }

    uint32_t _sdlBytesPerFrame(const SDL_AudioFormat format, const uint16_t channels) {
        return static_cast<uint32_t>(SDL_AUDIO_BYTESIZE(format)) * channels;
    }
}
