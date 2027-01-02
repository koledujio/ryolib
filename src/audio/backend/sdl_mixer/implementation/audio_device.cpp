#include "../audio_device.h"

#include "../audio_stream.h"
#include "../audio_system.h"
#include "../private.h"
#include "../sound.h"

#include "ryolib/audio/backend/audio_system.h"

namespace ryo {
    SDLMixerDeviceBackend::SDLMixerDeviceBackend(const Ref<IAudioSystemBackend>& system)
        : IAudioDeviceBackend(system) {}

    SDLMixerDeviceBackend::~SDLMixerDeviceBackend() {
        if (m_valid)
            destroy();
    }

    bool SDLMixerDeviceBackend::initialize(const AudioDeviceEntry& entry) {
        RYO_ENSURE(m_system && m_system->isValid(), false, "Invalid audio system backend");
        RYO_ENSURE(!m_initialized, false, "Audio device backend has already been initialized");

        SDLMixerSystemBackend* system = static_cast<SDLMixerSystemBackend*>(m_system.get());
        const SDLMixerDeviceInfo* info = system->findDevice(entry.uniqueId);
        RYO_ENSURE(info != nullptr, false, "Invalid audio device entry");

        MIX_Mixer* mixer = MIX_CreateMixerDevice(info->id, nullptr);
        if (!mixer) {
            errorSet("Failed to create SDL3_mixer device: %s", SDL_GetError());
            return false;
        }

        m_mixer = mixer;
        m_initialized = true;
        m_valid = true;

        return true;
    }

    bool SDLMixerDeviceBackend::initializeDefault() {
        RYO_ENSURE(m_system && m_system->isValid(), false, "Invalid audio system backend");
        RYO_ENSURE(!m_initialized, false, "Audio device backend has already been initialized");

        MIX_Mixer* mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
        if (!mixer) {
            errorSet("Failed to create default SDL3_mixer device: %s", SDL_GetError());
            return false;
        }

        m_mixer = mixer;
        m_initialized = true;
        m_valid = true;

        return true;
    }

    bool SDLMixerDeviceBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid audio device backend");

        if (m_mixer) {
            MIX_DestroyMixer(m_mixer);
            m_mixer = nullptr;
        }

        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool SDLMixerDeviceBackend::isValid() const {
        return m_valid;
    }

    Ref<IAudioSystemBackend> SDLMixerDeviceBackend::getAudioSystem() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio device backend");

        return m_system;
    }

    bool SDLMixerDeviceBackend::setMasterVolume(const float volume) {
        RYO_ENSURE(isValid(), false, "Invalid audio device backend");
        RYO_ENSURE(volume >= 0.0f, false, "Invalid target volume value");

        if (!MIX_SetMixerGain(m_mixer, volume)) {
            errorSet("Failed to set SDL3_mixer master volume: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    Ref<IAudioStreamBackend> SDLMixerDeviceBackend::createAudioStream(const AudioStreamDesc& desc) {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio device backend");
        RYO_ENSURE(desc.volume >= 0.0f, nullptr, "Invalid audio stream configuration volume value");

        return Make<SDLMixerStreamBackend>(Ref<IAudioDeviceBackend>(this));
    }

    Ref<ISoundBackend> SDLMixerDeviceBackend::createSound(const SoundDesc& desc) {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio device backend");
        RYO_ENSURE(desc.path != nullptr, nullptr, "Invalid sound path");
        RYO_ENSURE(desc.config.volume >= 0.0f, nullptr, "Invalid sound configuration volume value");

        return Make<SDLMixerSoundBackend>(Ref<IAudioDeviceBackend>(this));
    }

    MIX_Mixer* SDLMixerDeviceBackend::getMixer() const {
        return m_mixer;
    }
}
