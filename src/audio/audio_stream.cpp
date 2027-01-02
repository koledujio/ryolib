#include "ryolib/audio/audio_stream.h"

#include "ryolib/debug/assert.h"

namespace ryo {
    AudioStream::AudioStream(Ref<IAudioStreamBackend> backend, Ref<AudioDevice> device)
        : m_backend(std::move(backend)), m_device(std::move(device)) {}

    AudioStream::~AudioStream() {
        if (m_backend && m_backend->isValid())
            m_backend->destroy();

        m_backend.reset();
    }

    bool AudioStream::isValid() const {
        return static_cast<bool>(m_backend) && m_backend->isValid();
    }

    Ref<AudioDevice> AudioStream::getAudioDevice() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid AudioStream");

        return m_device;
    }

    uint32_t AudioStream::write(const void* frames, const uint32_t frameCount) {
        RYO_ENSURE(isValid(), 0, "Invalid AudioStream");
        RYO_ENSURE(frames != nullptr, 0, "Invalid frames array");

        return m_backend->write(frames, frameCount);
    }

    uint32_t AudioStream::getAvailable() const {
        RYO_ENSURE(isValid(), 0, "Invalid AudioStream");

        return m_backend->getAvailable();
    }

    bool AudioStream::play() {
        RYO_ENSURE(isValid(), false, "Invalid AudioStream");

        return m_backend->play();
    }

    bool AudioStream::resume() {
        RYO_ENSURE(isValid(), false, "Invalid AudioStream");

        return m_backend->resume();
    }

    bool AudioStream::pause() {
        RYO_ENSURE(isValid(), false, "Invalid AudioStream");

        return m_backend->pause();
    }

    bool AudioStream::stop() {
        RYO_ENSURE(isValid(), false, "Invalid AudioStream");

        return m_backend->stop();
    }

    void AudioStream::setVolume(const float volume) {
        RYO_ENSURE_VOID(isValid(), "Invalid AudioStream");
        RYO_ENSURE_VOID(volume >= 0.0f, "Invalid target volume value");

        m_backend->setVolume(volume);
    }

    void AudioStream::clear() {
        RYO_ENSURE_VOID(isValid(), "Invalid AudioStream");

        m_backend->clear();
    }
}
