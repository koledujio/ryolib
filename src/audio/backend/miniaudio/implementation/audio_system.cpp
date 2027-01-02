#include "../audio_system.h"

#include "../audio_device.h"
#include "../private.h"

namespace ryo {
    bool MiniaudioSystemBackend::kInitialized = false;

    MiniaudioSystemBackend::MiniaudioSystemBackend() = default;

    MiniaudioSystemBackend::~MiniaudioSystemBackend() {
        if (m_valid)
            destroy();
    }

    bool MiniaudioSystemBackend::initialize() {
        RYO_ENSURE(!kInitialized, false, "Only one instance of an audio system for a specific backend can exist at a time (MiniaudioSystemBackend)");

        kInitialized = true;
        m_initialized = true;
        m_valid = true;

        refreshDevices();

        return true;
    }

    bool MiniaudioSystemBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid audio system backend");

        m_devices.clear();
        kInitialized = false;
        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool MiniaudioSystemBackend::isValid() const {
        return m_valid;
    }

    bool MiniaudioSystemBackend::refreshDevices() {
        RYO_ENSURE(isValid(), false, "Invalid audio system backend");

        m_devices.clear();

        ma_context context;
        const ma_result contextResult = ma_context_init(nullptr, 0, nullptr, &context);
        if (contextResult != MA_SUCCESS) {
            errorSet("Failed to initialize miniaudio context for device enumeration: %s", ma_result_description(contextResult));
            return false;
        }

        ma_device_info* playbackInfos = nullptr;
        ma_uint32 playbackCount = 0;
        const ma_result result = ma_context_get_devices(
            &context, &playbackInfos, &playbackCount, nullptr, nullptr
        );

        if (result == MA_SUCCESS && playbackInfos != nullptr) {
            for (ma_uint32 i = 0; i < playbackCount; ++i) {
                MiniaudioDeviceInfo info{};
                info.id = playbackInfos[i].id;
                std::snprintf(info.name, sizeof(info.name), "%s", playbackInfos[i].name);
                info.uniqueId = i + 1;
                info.isDefault = playbackInfos[i].isDefault != 0;
                info.hasId = true;
                m_devices.push_back(info);
            }
        } else if (result != MA_SUCCESS) {
            errorSet("Failed to enumerate miniaudio playback devices: %s", ma_result_description(result));
        }

        if (m_devices.empty()) {
            // No enumerated devices: still allow creating a default device.
            MiniaudioDeviceInfo info{};
            std::snprintf(info.name, sizeof(info.name), "System default audio device");
            info.uniqueId = 1;
            info.isDefault = true;
            info.hasId = false;
            m_devices.push_back(info);
        }

        ma_context_uninit(&context);

        return true;
    }

    const MiniaudioDeviceInfo* MiniaudioSystemBackend::findDevice(const uint32_t uniqueId) const {
        for (const MiniaudioDeviceInfo& info : m_devices) {
            if (info.uniqueId == uniqueId)
                return &info;
        }

        return nullptr;
    }

    bool MiniaudioSystemBackend::getAudioDevices(AudioDeviceEntry*& deviceEntries, unsigned int& count) {
        RYO_ENSURE(isValid(), false, "Invalid audio system backend");

        refreshDevices();

        count = static_cast<unsigned int>(m_devices.size());
        deviceEntries = new AudioDeviceEntry[count];

        for (unsigned int i = 0; i < count; ++i) {
            deviceEntries[i].num = i;
            deviceEntries[i].uniqueId = m_devices[i].uniqueId;
            deviceEntries[i].name = m_devices[i].name;
            deviceEntries[i].isDefault = m_devices[i].isDefault;
        }

        return true;
    }

    Ref<IAudioDeviceBackend> MiniaudioSystemBackend::createDevice() {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio system backend");

        return Make<MiniaudioDeviceBackend>(Ref<IAudioSystemBackend>(this));
    }
}
