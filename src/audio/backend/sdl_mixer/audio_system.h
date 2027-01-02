#pragma once

#include "ryolib/audio/backend/audio_system.h"

#include <SDL3/SDL_audio.h>

#include <string>
#include <vector>

namespace ryo {
    struct SDLMixerDeviceInfo {
        SDL_AudioDeviceID id = 0;
        std::string name;
        uint32_t uniqueId = 0;
        bool isDefault = false;
    };

    class SDLMixerSystemBackend final : public IAudioSystemBackend {
    public:
        explicit SDLMixerSystemBackend();
        ~SDLMixerSystemBackend() override;

        bool initialize() override;
        bool destroy() override;

        bool isValid() const override;

        bool getAudioDevices(AudioDeviceEntry*& deviceEntries, unsigned int& count) override;
        Ref<IAudioDeviceBackend> createDevice() override;

        bool refreshDevices();
        const SDLMixerDeviceInfo* findDevice(uint32_t uniqueId) const;

    private:
        static unsigned int kInstanceCount;
        bool m_initialized = false;
        bool m_valid = false;
        std::vector<SDLMixerDeviceInfo> m_devices;
    };
}
