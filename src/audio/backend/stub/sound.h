#pragma once

#include "ryolib/audio/backend/sound.h"

namespace ryo {
    class StubSoundBackend final : public ISoundBackend {
    public:
        explicit StubSoundBackend(const Ref<IAudioDeviceBackend>& device);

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

        SoundDesc m_desc = {};
        float m_volume = 1.0f;
        bool m_looping = false;

        uint32_t m_durationMs = 10000;
        float m_durationSecs = 10.0f;

        uint32_t m_currentMs = 1000;
        float m_currentSecs = 1.0f;
    };
}
