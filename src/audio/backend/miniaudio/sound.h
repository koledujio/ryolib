#pragma once

#include "ryolib/audio/backend/sound.h"

#include "vendor/miniaudio.h"

namespace ryo {
    class MiniaudioSoundBackend final : public ISoundBackend {
    public:
        explicit MiniaudioSoundBackend(const Ref<IAudioDeviceBackend>& device);
        ~MiniaudioSoundBackend() override;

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

        ma_sound* m_sound = nullptr;
        bool m_paused = false;
    };
}
