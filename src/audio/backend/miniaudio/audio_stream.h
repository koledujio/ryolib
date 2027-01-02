#pragma once

#include "ryolib/audio/backend/audio_stream.h"

#include "vendor/miniaudio.h"

namespace ryo {
    class MiniaudioStreamBackend final : public IAudioStreamBackend {
    public:
        explicit MiniaudioStreamBackend(const Ref<IAudioDeviceBackend>& device);
        ~MiniaudioStreamBackend() override;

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

        ma_pcm_rb* m_ring = nullptr;
        ma_sound* m_sound = nullptr;
        ma_format m_format = ma_format_s16;
        ma_uint32 m_channels = 0;
        bool m_paused = false;
    };
}
