#include "../audio_system.h"

#include "../audio_device.h"
#include "../private.h"

namespace ryo {
    unsigned int SDLMixerSystemBackend::kInstanceCount = 0;

    SDLMixerSystemBackend::SDLMixerSystemBackend() = default;

    SDLMixerSystemBackend::~SDLMixerSystemBackend() {
        if (m_valid)
            destroy();
    }

    bool SDLMixerSystemBackend::initialize() {
        RYO_ENSURE(kInstanceCount == 0, false, "Only one instance of an audio system for a specific backend can exist at a time (SDLMixerSystemBackend)");

        if (!MIX_Init()) {
            errorSet("Failed to initialize SDL3_mixer: %s", SDL_GetError());
            return false;
        }

        kInstanceCount = 1;
        m_initialized = true;
        m_valid = true;

        refreshDevices();

        return true;
    }

    bool SDLMixerSystemBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid audio system backend");

        MIX_Quit();
        m_devices.clear();
        kInstanceCount = 0;
        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool SDLMixerSystemBackend::isValid() const {
        return m_valid;
    }

    bool SDLMixerSystemBackend::refreshDevices() {
        RYO_ENSURE(isValid(), false, "Invalid audio system backend");

        m_devices.clear();

        int count = 0;
        SDL_AudioDeviceID* ids = SDL_GetAudioPlaybackDevices(&count);
        if (!ids) {
            errorSet("Failed to enumerate SDL3 playback devices: %s", SDL_GetError());
            return false;
        }

        const char* defaultName = SDL_GetAudioDeviceName(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK);
        bool foundDefault = false;

        for (int i = 0; i < count && ids[i] != 0; ++i) {
            SDLMixerDeviceInfo info{};
            info.id = ids[i];
            info.uniqueId = static_cast<uint32_t>(ids[i]);

            if (const char* name = SDL_GetAudioDeviceName(ids[i]); name != nullptr)
                info.name = name;
            else
                info.name = "Audio Device";

            if (!foundDefault && defaultName != nullptr && info.name == defaultName) {
                info.isDefault = true;
                foundDefault = true;
            }

            m_devices.push_back(std::move(info));
        }

        SDL_free(ids);
        return true;
    }

    const SDLMixerDeviceInfo* SDLMixerSystemBackend::findDevice(const uint32_t uniqueId) const {
        for (const SDLMixerDeviceInfo& info : m_devices) {
            if (info.uniqueId == uniqueId)
                return &info;
        }

        return nullptr;
    }

    bool SDLMixerSystemBackend::getAudioDevices(AudioDeviceEntry*& deviceEntries, unsigned int& count) {
        RYO_ENSURE(isValid(), false, "Invalid audio system backend");

        refreshDevices();

        count = static_cast<unsigned int>(m_devices.size());
        if (count == 0) {
            deviceEntries = nullptr;
            return true;
        }

        deviceEntries = new AudioDeviceEntry[count];
        for (unsigned int i = 0; i < count; ++i) {
            deviceEntries[i].num = i;
            deviceEntries[i].uniqueId = m_devices[i].uniqueId;
            deviceEntries[i].name = m_devices[i].name.c_str();
            deviceEntries[i].isDefault = m_devices[i].isDefault;
        }

        return true;
    }

    Ref<IAudioDeviceBackend> SDLMixerSystemBackend::createDevice() {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio system backend");

        return Make<SDLMixerDeviceBackend>(Ref<IAudioSystemBackend>(this));
    }
}
