#pragma once

#include "ryolib/audio/backend/audio_device.h"

namespace ryo {
    class StubAudioDeviceBackend : public IAudioDeviceBackend {
    public:
        explicit StubAudioDeviceBackend(const Ref<IAudioSystemBackend>& system);

        bool initialize(const AudioDeviceEntry &entry) override;
        bool initializeDefault() override;
        bool destroy() override;

        bool isValid() const override;

        Ref<IAudioSystemBackend> getAudioSystem() const override;

        bool setMasterVolume(float volume) override;

        Ref<IAudioStreamBackend> createAudioStream(const AudioStreamDesc &desc) override;
        Ref<ISoundBackend> createSound(const SoundDesc &desc) override;

    private:
        static bool kInitialized;
        bool m_initialized = false;
        bool m_valid = false;
        float m_volume = 1.0f;
    };
}
