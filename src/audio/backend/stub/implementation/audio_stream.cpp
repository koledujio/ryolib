#include "../audio_stream.h"

#include "ryolib/debug/assert.h"
#include "ryolib/audio/backend/audio_device.h"

namespace ryo {
    StubAudioStreamBackend::StubAudioStreamBackend(const Ref<IAudioDeviceBackend>& device)
        : IAudioStreamBackend(device) {}

    bool StubAudioStreamBackend::initialize(const AudioStreamDesc& desc) {
        RYO_ENSURE(m_device && m_device->isValid(), false, "Invalid audio device");
        RYO_ENSURE(!m_initialized, false, "Audio stream backend already initialized");

        RYO_ENSURE(desc.volume >= 0.0f, false, "Invalid audio stream configuration volume value");

        m_initialized = true;
        m_valid = true;
        m_volume = desc.volume;
        m_queuedFrameCount = 0;

        return true;
    }

    bool StubAudioStreamBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool StubAudioStreamBackend::isValid() const {
        return m_valid;
    }

    Ref<IAudioDeviceBackend> StubAudioStreamBackend::getAudioDevice() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio stream backend");

        return m_device;
    }

    uint32_t StubAudioStreamBackend::write(const void *frames, const uint32_t frameCount) {
        RYO_ENSURE(isValid(), 0, "Invalid audio stream backend");
        RYO_ENSURE(frames != nullptr, 0, "Invalid frames array");
        RYO_ENSURE(frameCount > 0, 0, "Invalid frame array item count");

        m_queuedFrameCount += frameCount;

        return frameCount;
    }

    uint32_t StubAudioStreamBackend::getAvailable() const {
        RYO_ENSURE(isValid(), 0, "Invalid audio stream backend");

        return m_queuedFrameCount;
    }

    bool StubAudioStreamBackend::play() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        return true;
    }

    bool StubAudioStreamBackend::resume() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        return true;
    }

    bool StubAudioStreamBackend::pause() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        return true;
    }

    bool StubAudioStreamBackend::stop() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        m_queuedFrameCount = 0;

        return true;
    }

    void StubAudioStreamBackend::setVolume(float volume) {
        RYO_ENSURE_VOID(isValid(), "Invalid audio stream backend");
        RYO_ENSURE_VOID(volume >= 0.0f, "Invalid target volume value");

        m_volume = volume;
    }

    void StubAudioStreamBackend::clear() {
        RYO_ENSURE_VOID(isValid(), "Invalid audio stream backend");

        m_queuedFrameCount = 0;
    }
}
