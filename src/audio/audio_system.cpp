#include "ryolib/audio/audio_system.h"

#include "backend/backends.h"

#include "ryolib/debug/assert.h"
#include "ryolib/debug/error.h"

namespace ryo {
    AudioSystem::AudioSystem() {
        m_backendType = getAutomaticPlatformBackend();

        m_backend = createBackend();
        if (!m_backend)
            return;

        if (!m_backend->initialize()) {
            m_backend = nullptr;
            return;
        }

        m_valid = true;
    }

    AudioSystem::AudioSystem(const AudioBackend backend, const Ref<IAudioSystemBackend>& customBackend) {
        m_backendType = backend;

        if (backend == AudioBackend::CUSTOM) {
            if (!customBackend) {
                errorSet("Custom audio system backend is null");
                return;
            }
            m_backend = customBackend;
        } else {
            m_backend = createBackend();
        }

        if (!m_backend)
            return;

        if (!m_backend->initialize()) {
            m_backend = nullptr;
            return;
        }

        m_valid = true;
    }

    AudioSystem::~AudioSystem() {
        if (m_backend && m_backend->isValid())
            m_backend->destroy();

        m_backend.reset();
        m_valid = false;
    }

    bool AudioSystem::isValid() const {
        return m_valid;
    }

    bool AudioSystem::getAudioBackend(AudioBackend& backend) const {
        RYO_ENSURE(isValid(), false, "Invalid AudioSystem");

        backend = m_backendType;

        return true;
    }

    bool AudioSystem::getAudioDevices(std::vector<AudioDeviceEntry>& deviceEntries) const {
        RYO_ENSURE(isValid(), false, "Invalid AudioSystem");

        deviceEntries.clear();

        return m_backend->getAudioDevices(deviceEntries);
    }

    Ref<AudioDevice> AudioSystem::createDefaultDevice() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid AudioSystem");

        Ref<IAudioDeviceBackend> deviceBackend = m_backend->createDefaultDevice();
        if (!deviceBackend)
            return nullptr;

        Ref<AudioDevice> device = Make<AudioDevice>(deviceBackend, Ref<AudioSystem>(this));
        if (!device || !device->isValid()) {
            errorSet("Failed to create default audio device");
            return nullptr;
        }

        return device;
    }

    Ref<AudioDevice> AudioSystem::createDevice(const AudioDeviceEntry& deviceEntry) const {
        RYO_ENSURE(isValid(), nullptr, "Invalid AudioSystem");

        Ref<IAudioDeviceBackend> deviceBackend = m_backend->createDevice(deviceEntry);
        if (!deviceBackend)
            return nullptr;

        Ref<AudioDevice> device = Make<AudioDevice>(deviceBackend, Ref<AudioSystem>(this));
        if (!device || !device->isValid()) {
            errorSet("Failed to create audio device");
            return nullptr;
        }

        return device;
    }

    AudioBackend AudioSystem::getAutomaticPlatformBackend() {
#if defined(RYO_AUDIO_MINIAUDIO)
        return AudioBackend::MINIAUDIO;
#elif defined(RYO_AUDIO_SDL_MIXER)
        return AudioBackend::SDL_MIXER;
#else
        return AudioBackend::STUB;
#endif
    }

    Ref<IAudioSystemBackend> AudioSystem::createBackend() const {
        if (m_backendType == AudioBackend::CUSTOM)
            return nullptr;

        switch (m_backendType) {
            case AudioBackend::STUB:
#if defined(RYO_AUDIO_STUB)
                return Make<StubAudioSystemBackend>();
#else
                errorSet("Stub audio backend is not available in this build");
                return nullptr;
#endif

            case AudioBackend::MINIAUDIO:
#if defined(RYO_AUDIO_MINIAUDIO)
                return Make<MiniaudioSystemBackend>();
#else
                errorSet("miniaudio audio backend is not available in this build");
                return nullptr;
#endif

            case AudioBackend::SDL_MIXER:
#if defined(RYO_AUDIO_SDL_MIXER)
                return Make<SDLMixerSystemBackend>();
#else
                errorSet("SDL3_mixer audio backend is not available in this build");
                return nullptr;
#endif

            default:
                errorSet("Unknown audio backend");
                return nullptr;
        }
    }
}
