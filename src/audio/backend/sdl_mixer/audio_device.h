#pragma once

#include "ryolib/audio/backend/audio_device.h"

#include <SDL3/SDL_audio.h>
#include <SDL3_mixer/SDL_mixer.h>

namespace ryo {
    class SDLMixerDeviceBackend final : public IAudioDeviceBackend {
    public:
        explicit SDLMixerDeviceBackend(const Ref<IAudioSystemBackend>& system);
        ~SDLMixerDeviceBackend() override;

        bool initialize(const AudioDeviceEntry& entry) override;
        bool initializeDefault() override;
        bool destroy() override;

        bool isValid() const override;

        Ref<IAudioSystemBackend> getAudioSystem() const override;

        bool setMasterVolume(float volume) override;

        Ref<IAudioStreamBackend> createAudioStream(const AudioStreamDesc& desc) override;
        Ref<ISoundBackend> createSound(const SoundDesc& desc) override;

        MIX_Mixer* getMixer() const;

    private:
        bool m_initialized = false;
        bool m_valid = false;
        MIX_Mixer* m_mixer = nullptr;
    };
}
