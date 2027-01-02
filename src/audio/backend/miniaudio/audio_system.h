#pragma once

#include "ryolib/audio/backend/audio_system.h"

#include "vendor/miniaudio.h"

#include <vector>

namespace ryo {
    struct MiniaudioDeviceInfo {
        ma_device_id id{};
        char name[MA_MAX_DEVICE_NAME_LENGTH + 1]{};
        uint32_t uniqueId = 0;
        bool isDefault = false;
        bool hasId = false;
    };

    class MiniaudioSystemBackend final : public IAudioSystemBackend {
    public:
        explicit MiniaudioSystemBackend();
        ~MiniaudioSystemBackend() override;

        bool initialize() override;
        bool destroy() override;

        bool isValid() const override;

        bool getAudioDevices(AudioDeviceEntry*& deviceEntries, unsigned int& count) override;
        Ref<IAudioDeviceBackend> createDevice() override;

        bool refreshDevices();
        const MiniaudioDeviceInfo* findDevice(uint32_t uniqueId) const;

    private:
        static bool kInitialized;
        bool m_initialized = false;
        bool m_valid = false;
        std::vector<MiniaudioDeviceInfo> m_devices;
    };
}
