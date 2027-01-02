#include "../audio_device.h"

#include "ryolib/debug/assert.h"
#include "ryolib/audio/backend/audio_system.h"

#include "../audio_stream.h"
#include "../sound.h"

namespace ryo {
    bool StubAudioDeviceBackend::kInitialized = false;

    StubAudioDeviceBackend::StubAudioDeviceBackend(const Ref<IAudioSystemBackend>& system)
        : IAudioDeviceBackend(system) {}

    bool StubAudioDeviceBackend::initialize(const AudioDeviceEntry &entry) {
        RYO_ENSURE(m_system && m_system->isValid(), false, "Invalid audio system backend");
        RYO_ENSURE(!m_initialized, false, "Audio device backend has already been initialized");
        RYO_ENSURE(entry.uniqueId == 123456, false, "Invalid audio device entry unique identfier");
        RYO_ENSURE(!kInitialized, false, "The audio device with this unique identifier has already been initialized");

        kInitialized = true;
        m_initialized = true;
        m_valid = true;
        m_volume = 1.0f;

        return true;
    }

    bool StubAudioDeviceBackend::initializeDefault() {
        RYO_ENSURE(m_system && m_system->isValid(), false, "Invalid audio system backend");
        RYO_ENSURE(!m_initialized, false, "Audio device backend has already been initialized");
        RYO_ENSURE(!kInitialized, false, "The default audio device has already been initialized and no other devices are available");

        kInitialized = true;
        m_initialized = true;
        m_valid = true;

        return true;
    }

    bool StubAudioDeviceBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid audio device");

        kInitialized = false;
        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool StubAudioDeviceBackend::isValid() const {
        return m_valid;
    }

    Ref<IAudioSystemBackend> StubAudioDeviceBackend::getAudioSystem() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio device");

        return m_system;
    }

    bool StubAudioDeviceBackend::setMasterVolume(const float volume) {
        RYO_ENSURE(isValid(), false, "Invalid audio device");
        RYO_ENSURE(volume >= 0.0f, false, "Invalid target volume value");

        m_volume = volume;

        return true;
    }

    Ref<IAudioStreamBackend> StubAudioDeviceBackend::createAudioStream(const AudioStreamDesc& desc) {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio device");
        RYO_ENSURE(desc.volume >= 0.0f, nullptr, "Invalid audio stream configuration volume value");

        Ref<IAudioStreamBackend> audioStream = Make<StubAudioStreamBackend>(Ref<IAudioDeviceBackend>(this));

        if (!audioStream)
            return nullptr;

        return std::move(audioStream);
    }

    Ref<ISoundBackend> StubAudioDeviceBackend::createSound(const SoundDesc& desc) {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio device");
        RYO_ENSURE(desc.path != nullptr, nullptr, "Invalid sound path");
        RYO_ENSURE(desc.config.volume >= 0.0f, nullptr, "Invalid sound configuration volume value");

        Ref<ISoundBackend> audioStream = Make<StubSoundBackend>(Ref<IAudioDeviceBackend>(this));

        if (!audioStream)
            return nullptr;

        return std::move(audioStream);
    }
}
