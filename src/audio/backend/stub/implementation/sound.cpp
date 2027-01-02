#include "../sound.h"

#include "ryolib/debug/assert.h"
#include "ryolib/audio/backend/audio_device.h"

namespace ryo {
    StubSoundBackend::StubSoundBackend(const Ref<IAudioDeviceBackend>& device)
        : ISoundBackend(device) {}

    bool StubSoundBackend::initialize(const SoundDesc &desc) {
        RYO_ENSURE(m_device && m_device->isValid(), false, "Invalid audio device backend");
        RYO_ENSURE(!m_initialized, false, "Sound backend has already been initialized");
        RYO_ENSURE(desc.config.volume >= 0.0f, false, "Invalid sound configuration volume value");

        m_desc = desc;
        m_initialized = true;
        m_valid = true;
        m_volume = desc.config.volume;
        m_looping = desc.config.looping;
        m_durationMs = 10000;
        m_durationSecs = 10.0f;
        m_currentMs = 1000;
        m_currentSecs = 1.0f;

        return true;
    }

    bool StubSoundBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool StubSoundBackend::isValid() const {
        return m_valid;
    }

    Ref<IAudioDeviceBackend> StubSoundBackend::getAudioDevice() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid sound backend");

        return m_device;
    }

    Ref<ISoundBackend> StubSoundBackend::clone() {
        RYO_ENSURE(isValid(), nullptr, "Invalid sound backend");

        Ref<StubSoundBackend> cloned = Make<StubSoundBackend>(m_device);
        if (!cloned)
            return nullptr;

        if (!cloned->initialize(m_desc))
            return nullptr;

        return cloned;
    }

    bool StubSoundBackend::play() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        return true;
    }

    bool StubSoundBackend::resume() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        return true;
    }

    bool StubSoundBackend::pause() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        return true;
    }

    bool StubSoundBackend::stop() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        return true;
    }

    void StubSoundBackend::setVolume(const float volume) {
        RYO_ENSURE_VOID(isValid(), "Invalid sound backend");
        RYO_ENSURE_VOID(volume >= 0.0f, "Invalid volume value");

        m_volume = volume;
    }

    void StubSoundBackend::setLooping(const bool looping) {
        RYO_ENSURE_VOID(isValid(), "Invalid sound backend");

        m_looping = looping;
    }

    uint32_t StubSoundBackend::getDurationMilliseconds() const {
        RYO_ENSURE(isValid(), 0, "Invalid sound backend");

        return m_durationMs;
    }

    float StubSoundBackend::getDurationSeconds() const {
        RYO_ENSURE(isValid(), 0.0f, "Invalid sound backend");

        return m_durationSecs;
    }

    uint32_t StubSoundBackend::getCurrentMilliseconds() const {
        RYO_ENSURE(isValid(), 0, "Invalid sound backend");

        return m_currentMs;
    }

    float StubSoundBackend::getCurrentSeconds() const {
        RYO_ENSURE(isValid(), 0.0f, "Invalid sound backend");

        return m_currentSecs;
    }
}
