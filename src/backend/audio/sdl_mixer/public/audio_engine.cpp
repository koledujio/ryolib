#include "../private.h"

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_error.h>

namespace ryo {
    unsigned int _nuaudio_engines = 0;

    AudioEngine::AudioEngine() {
        if (_nuaudio_engines == 0) {
            if (!MIX_Init()) {
                errorSet("Failed to initialize SDL3_mixer: %s", SDL_GetError());
                return;
            }
        }

        MIX_Mixer* mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);

        if (!mixer) {
            errorSet("Failed to create MIX_Mixer: %s", SDL_GetError());

            if (_nuaudio_engines == 0)
                MIX_Quit();

            return;
        }

        InternalAudioEngine* intern = new InternalAudioEngine;
        intern->mixer = mixer;

        m_internal = intern;

        _nuaudio_engines++;
    }

    AudioEngine::~AudioEngine() {
        if (!m_internal)
            return;

        if (m_internal->mixer)
            MIX_DestroyMixer(m_internal->mixer);

        delete m_internal;

        if (_nuaudio_engines == 1)
            MIX_Quit();

        _nuaudio_engines--;
    }

    AudioEngine::AudioEngine(AudioEngine&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    AudioEngine& AudioEngine::operator=(AudioEngine&& other) {
        if (this == &other)
            return *this;

        if (m_internal) {
            if (m_internal->mixer)
                MIX_DestroyMixer(m_internal->mixer);

            delete m_internal;

            if (_nuaudio_engines == 1)
                MIX_Quit();

            _nuaudio_engines--;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool AudioEngine::valid() const {
        return m_internal != nullptr && m_internal->mixer != nullptr;
    }

    bool AudioEngine::masterVolumeSet(float volume) {
        RYO_ENSURE(valid(), false, "Audio Engine is not valid");
        RYO_ENSURE(volume >= 0.0f, false, "Volume is less than 0.0f");

        if (!MIX_SetMixerGain(m_internal->mixer, volume)) {
            errorSet("Failed to set audio engine master volume: %s", SDL_GetError());
            return false;
        }

        return true;
    }
}