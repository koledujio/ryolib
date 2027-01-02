#pragma once

#include "ryolib/audio/backend/audio_stream.h"

namespace ryo {
    class StubAudioStreamBackend final : public IAudioStreamBackend {
    public:
        explicit StubAudioStreamBackend(const Ref<IAudioDeviceBackend>& device);

        bool initialize(const AudioStreamDesc& desc) override;
        bool destroy() override;

        bool isValid() const override;

        Ref<IAudioDeviceBackend> getAudioDevice() const override;

        uint32_t write(const void *frames, uint32_t frameCount) override;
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

        float m_volume = 1.0f;
        uint32_t m_queuedFrameCount = 0;
    };
}