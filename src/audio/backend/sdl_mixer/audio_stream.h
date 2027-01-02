#pragma once

#include "ryolib/audio/backend/audio_stream.h"

#include <SDL3/SDL_audio.h>
#include <SDL3_mixer/SDL_mixer.h>

namespace ryo {
    class SDLMixerStreamBackend final : public IAudioStreamBackend {
    public:
        explicit SDLMixerStreamBackend(const Ref<IAudioDeviceBackend>& device);
        ~SDLMixerStreamBackend() override;

        bool initialize(const AudioStreamDesc& desc) override;
        bool destroy() override;

        bool isValid() const override;

        Ref<IAudioDeviceBackend> getAudioDevice() const override;

        uint32_t write(const void* frames, uint32_t frameCount) override;
        uint32_t getAvailable() const override;

        bool play() override;
        bool resume() override;
        bool pause() override;
        bool stop() override;

        void setVolume(float volume) override;

        void clear() override;

    private:
        bool m_initialized = false;
        bool m_valid = false;

        SDL_AudioStream* m_stream = nullptr;
        MIX_Track* m_track = nullptr;
        SDL_AudioFormat m_format = SDL_AUDIO_S16;
        uint16_t m_channels = 0;
        uint32_t m_bufferFrames = 0;
        bool m_paused = false;
    };
}
