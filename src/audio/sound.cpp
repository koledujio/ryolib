#include "ryolib/audio/sound.h"

#include "ryolib/debug/assert.h"
#include "ryolib/debug/error.h"

namespace ryo {
    Sound::Sound(Ref<ISoundBackend> backend, Ref<AudioDevice> device)
        : m_backend(std::move(backend)), m_device(std::move(device)) {}

    Sound::~Sound() {
        if (m_backend && m_backend->isValid())
            m_backend->destroy();

        m_backend.reset();
    }

    bool Sound::isValid() const {
        return static_cast<bool>(m_backend) && m_backend->isValid();
    }

    Ref<AudioDevice> Sound::getAudioDevice() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid Sound");

        return m_device;
    }

    Ref<Sound> Sound::clone() {
        RYO_ENSURE(isValid(), nullptr, "Invalid Sound");

        Ref<ISoundBackend> clonedBackend = m_backend->clone();
        if (!clonedBackend)
            return nullptr;

        Ref<Sound> sound = Make<Sound>(clonedBackend, m_device);
        if (!sound || !sound->isValid()) {
            errorSet("Failed to clone sound");
            return nullptr;
        }

        return sound;
    }

    bool Sound::play() {
        RYO_ENSURE(isValid(), false, "Invalid Sound");

        return m_backend->play();
    }

    bool Sound::resume() {
        RYO_ENSURE(isValid(), false, "Invalid Sound");

        return m_backend->resume();
    }

    bool Sound::pause() {
        RYO_ENSURE(isValid(), false, "Invalid Sound");

        return m_backend->pause();
    }

    bool Sound::stop() {
        RYO_ENSURE(isValid(), false, "Invalid Sound");

        return m_backend->stop();
    }

    void Sound::setVolume(const float volume) {
        RYO_ENSURE_VOID(isValid(), "Invalid Sound");
        RYO_ENSURE_VOID(volume >= 0.0f, "Invalid target volume value");

        m_backend->setVolume(volume);
    }

    void Sound::setLooping(const bool looping) {
        RYO_ENSURE_VOID(isValid(), "Invalid Sound");

        m_backend->setLooping(looping);
    }

    uint32_t Sound::getDurationMilliseconds() const {
        RYO_ENSURE(isValid(), 0, "Invalid Sound");

        return m_backend->getDurationMilliseconds();
    }

    float Sound::getDurationSeconds() const {
        RYO_ENSURE(isValid(), 0.0f, "Invalid Sound");

        return m_backend->getDurationSeconds();
    }

    uint32_t Sound::getCurrentMilliseconds() const {
        RYO_ENSURE(isValid(), 0, "Invalid Sound");

        return m_backend->getCurrentMilliseconds();
    }

    float Sound::getCurrentSeconds() const {
        RYO_ENSURE(isValid(), 0.0f, "Invalid Sound");

        return m_backend->getCurrentSeconds();
    }
}
