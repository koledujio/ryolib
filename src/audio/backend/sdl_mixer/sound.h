#pragma once

#include "ryolib/audio/backend/sound.h"

#include <SDL3_mixer/SDL_mixer.h>

namespace ryo {
    struct SDLMixerSharedAudio {
        MIX_Audio* audio = nullptr;
        unsigned int refCount = 0;
    };

    class SDLMixerSoundBackend final : public ISoundBackend {
    public:
        explicit SDLMixerSoundBackend(const Ref<IAudioDeviceBackend>& device);
        ~SDLMixerSoundBackend() override;

        bool initialize(const SoundDesc& desc) override;
        bool destroy() override;

        bool isValid() const override;

        Ref<IAudioDeviceBackend> getAudioDevice() const override;

        Ref<ISoundBackend> clone() override;

        bool play() override;
        bool resume() override;
        bool pause() override;
        bool stop() override;

        void setVolume(float volume) override;
        void setLooping(bool looping) override;

        uint32_t getDurationMilliseconds() const override;
        float getDurationSeconds() const override;

        uint32_t getCurrentMilliseconds() const override;
        float getCurrentSeconds() const override;

    private:
        bool m_initialized = false;
        bool m_valid = false;

        SDLMixerSharedAudio* m_audio = nullptr;
        MIX_Track* m_track = nullptr;
        float m_volume = 1.0f;
        bool m_looping = false;
        bool m_paused = false;
    };
}
