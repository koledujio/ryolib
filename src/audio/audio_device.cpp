#include "ryolib/audio/audio_device.h"

#include "ryolib/debug/assert.h"
#include "ryolib/debug/error.h"

namespace ryo {
    AudioDevice::AudioDevice(Ref<IAudioDeviceBackend> backend, const Ref<AudioSystem>& system)
        : m_backend(std::move(backend)), m_system(system) {}

    AudioDevice::~AudioDevice() {
        if (m_backend && m_backend->isValid())
            m_backend->destroy();

        m_backend.reset();
    }

    bool AudioDevice::isValid() const {
        return static_cast<bool>(m_backend) && m_backend->isValid();
    }

    Ref<AudioSystem> AudioDevice::getAudioSystem() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid AudioDevice");

        return m_system;
    }

    bool AudioDevice::setMasterVolume(const float volume) {
        RYO_ENSURE(isValid(), false, "Invalid AudioDevice");
        RYO_ENSURE(volume >= 0.0f, false, "Invalid target volume value");

        return m_backend->setMasterVolume(volume);
    }

    Ref<AudioStream> AudioDevice::createAudioStream(const AudioStreamDesc& desc) {
        RYO_ENSURE(isValid(), nullptr, "Invalid AudioDevice");
        RYO_ENSURE(desc.volume >= 0.0f, nullptr, "Invalid audio stream configuration volume value");

        Ref<IAudioStreamBackend> streamBackend = m_backend->createAudioStream(desc);
        if (!streamBackend)
            return nullptr;

        Ref<AudioStream> stream = Make<AudioStream>(streamBackend, Ref<AudioDevice>(this));
        if (!stream || !stream->isValid()) {
            errorSet("Failed to create audio stream");
            return nullptr;
        }

        return stream;
    }

    Ref<Sound> AudioDevice::createSound(const SoundDesc& desc) {
        RYO_ENSURE(isValid(), nullptr, "Invalid AudioDevice");
        RYO_ENSURE(desc.path != nullptr, nullptr, "Invalid sound path");
        RYO_ENSURE(desc.config.volume >= 0.0f, nullptr, "Invalid sound configuration volume value");

        Ref<ISoundBackend> soundBackend = m_backend->createSound(desc);
        if (!soundBackend)
            return nullptr;

        Ref<Sound> sound = Make<Sound>(soundBackend, Ref<AudioDevice>(this));
        if (!sound || !sound->isValid()) {
            errorSet("Failed to create sound");
            return nullptr;
        }

        return sound;
    }
}
