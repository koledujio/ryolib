#include "../audio_system.h"

#include "../audio_device.h"
#include "ryolib/debug/assert.h"

namespace ryo {
    bool StubAudioSystemBackend::kInitialized = false;

    StubAudioSystemBackend::StubAudioSystemBackend() {}

    bool StubAudioSystemBackend::initialize() {
        RYO_ENSURE(!kInitialized, false, "Only one instance of an audio system for an specific backend can exist at a time (StubAudioSystemBackend)");

        kInitialized = true;
        m_initialized = true;
        m_valid = true;

        return true;
    }

    bool StubAudioSystemBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid audio system backend");

        kInitialized = false;
        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool StubAudioSystemBackend::isValid() const {
        return m_valid;
    }

    bool StubAudioSystemBackend::getAudioDevices(AudioDeviceEntry*& deviceEntries, unsigned int& count) {
        RYO_ENSURE(isValid(), false, "Invalid audio system backend");

        deviceEntries = new AudioDeviceEntry;
        count = 1;

        deviceEntries[0] = {
            .num = 0,
            .uniqueId = 123456,
            .name = "Stub Audio Device [no output]",
            .isDefault = true
        };

        return true;
    }

    Ref<IAudioDeviceBackend> StubAudioSystemBackend::createDevice() {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio system backend");

        Ref<IAudioDeviceBackend> deviceBackend = Make<StubAudioDeviceBackend>(Ref<IAudioSystemBackend>(this));

        if (!deviceBackend)
            return nullptr;

        return std::move(deviceBackend);
    }
}
