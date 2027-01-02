#pragma once

#include "ryolib/audio/backend/audio_device.h"

#include "vendor/miniaudio.h"

namespace ryo {
    class MiniaudioDeviceBackend final : public IAudioDeviceBackend {
    public:
        explicit MiniaudioDeviceBackend(const Ref<IAudioSystemBackend>& system);
        ~MiniaudioDeviceBackend() override;

        bool initialize(const AudioDeviceEntry& entry) override;
        bool initializeDefault() override;
        bool destroy() override;

        bool isValid() const override;

        Ref<IAudioSystemBackend> getAudioSystem() const override;

        bool setMasterVolume(float volume) override;

        Ref<IAudioStreamBackend> createAudioStream(const AudioStreamDesc& desc) override;
        Ref<ISoundBackend> createSound(const SoundDesc& desc) override;

        ma_engine* getEngine() const;

    private:
        bool m_initialized = false;
        bool m_valid = false;
        ma_engine* m_engine = nullptr;
        ma_device_id m_selectedId{};
    };
}
