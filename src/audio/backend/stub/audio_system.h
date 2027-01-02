#pragma once

#include "ryolib/audio/backend/audio_system.h"

namespace ryo {
    class StubAudioSystemBackend final : public IAudioSystemBackend {
    public:
        explicit StubAudioSystemBackend();

        bool initialize() override;
        bool destroy() override;

        bool isValid() const override;

        bool getAudioDevices(AudioDeviceEntry *&deviceEntries, unsigned int &count) override;
        Ref<IAudioDeviceBackend> createDevice() override;

    private:
        static bool kInitialized;
        bool m_initialized = false;
        bool m_valid = false;
    };
}