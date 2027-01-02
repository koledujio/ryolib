#include "../sound.h"

#include "../audio_device.h"
#include "../private.h"

namespace ryo {
    SDLMixerSoundBackend::SDLMixerSoundBackend(const Ref<IAudioDeviceBackend>& device)
        : ISoundBackend(device) {}

    SDLMixerSoundBackend::~SDLMixerSoundBackend() {
        if (m_valid)
            destroy();
    }

    bool SDLMixerSoundBackend::initialize(const SoundDesc& desc) {
        RYO_ENSURE(m_device && m_device->isValid(), false, "Invalid audio device backend");
        RYO_ENSURE(!m_initialized, false, "Sound backend has already been initialized");
        RYO_ENSURE(desc.path != nullptr, false, "Sound path is nullptr");
        RYO_ENSURE(desc.config.volume >= 0.0f, false, "Invalid sound configuration volume value");

        SDLMixerDeviceBackend* device = static_cast<SDLMixerDeviceBackend*>(m_device.get());
        const bool predecode = (desc.loadType != SOUND_TYPE_STREAMED);

        MIX_Audio* audio = MIX_LoadAudio(device->getMixer(), desc.path, predecode);
        if (!audio) {
            errorSet("Failed to load sound from path '%s': %s", desc.path, SDL_GetError());
            return false;
        }

        MIX_Track* track = MIX_CreateTrack(device->getMixer());
        if (!track) {
            errorSet("Failed to create track for audio: %s", SDL_GetError());
            MIX_DestroyAudio(audio);
            return false;
        }

        if (!MIX_SetTrackAudio(track, audio)) {
            errorSet("Failed to set track audio: %s", SDL_GetError());
            MIX_DestroyTrack(track);
            MIX_DestroyAudio(audio);
            return false;
        }

        MIX_SetTrackGain(track, desc.config.volume);
        MIX_SetTrackLoops(track, desc.config.looping ? -1 : 0);

        SDLMixerSharedAudio* sharedAudio = new SDLMixerSharedAudio;
        sharedAudio->audio = audio;
        sharedAudio->refCount = 1;

        m_audio = sharedAudio;
        m_track = track;
        m_volume = desc.config.volume;
        m_looping = desc.config.looping;
        m_initialized = true;
        m_valid = true;

        return true;
    }

    bool SDLMixerSoundBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        if (m_track) {
            MIX_StopTrack(m_track, 0);
            MIX_SetTrackAudio(m_track, nullptr);
            MIX_DestroyTrack(m_track);
            m_track = nullptr;
        }

        if (m_audio) {
            m_audio->refCount--;
            if (m_audio->refCount == 0) {
                if (m_audio->audio) {
                    MIX_DestroyAudio(m_audio->audio);
                    m_audio->audio = nullptr;
                }
                delete m_audio;
            }
            m_audio = nullptr;
        }

        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool SDLMixerSoundBackend::isValid() const {
        return m_valid;
    }

    Ref<IAudioDeviceBackend> SDLMixerSoundBackend::getAudioDevice() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid sound backend");

        return m_device;
    }

    Ref<ISoundBackend> SDLMixerSoundBackend::clone() {
        RYO_ENSURE(isValid(), nullptr, "Invalid sound backend");

        SDLMixerDeviceBackend* device = static_cast<SDLMixerDeviceBackend*>(m_device.get());
        MIX_Track* track = MIX_CreateTrack(device->getMixer());
        if (!track) {
            errorSet("Failed to create track for cloned audio: %s", SDL_GetError());
            return nullptr;
        }

        if (!MIX_SetTrackAudio(track, m_audio->audio)) {
            errorSet("Failed to set track audio on clone: %s", SDL_GetError());
            MIX_DestroyTrack(track);
            return nullptr;
        }

        MIX_SetTrackGain(track, m_volume);
        MIX_SetTrackLoops(track, m_looping ? -1 : 0);
        m_audio->refCount++;

        Ref<SDLMixerSoundBackend> cloned = Make<SDLMixerSoundBackend>(m_device);
        if (!cloned) {
            m_audio->refCount--;
            MIX_DestroyTrack(track);
            return nullptr;
        }

        cloned->m_audio = m_audio;
        cloned->m_track = track;
        cloned->m_volume = m_volume;
        cloned->m_looping = m_looping;
        cloned->m_initialized = true;
        cloned->m_valid = true;

        return cloned;
    }

    bool SDLMixerSoundBackend::play() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        if (!MIX_StopTrack(m_track, 0)) {
            errorSet("Failed to stop sound: %s", SDL_GetError());
            return false;
        }

        if (!MIX_PlayTrack(m_track, 0)) {
            errorSet("Failed to play sound: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    bool SDLMixerSoundBackend::resume() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        if (MIX_TrackPlaying(m_track))
            return true;

        bool started = false;
        if (m_paused)
            started = MIX_ResumeTrack(m_track);
        else
            started = MIX_PlayTrack(m_track, 0);

        if (!started) {
            errorSet("Failed to resume sound: %s", SDL_GetError());
            return false;
        }

        m_paused = false;

        return true;
    }

    bool SDLMixerSoundBackend::pause() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        if (!MIX_TrackPlaying(m_track))
            return true;

        if (!MIX_PauseTrack(m_track)) {
            errorSet("Failed to pause sound: %s", SDL_GetError());
            return false;
        }

        m_paused = true;

        return true;
    }

    bool SDLMixerSoundBackend::stop() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        if (!MIX_StopTrack(m_track, 0)) {
            errorSet("Failed to stop sound: %s", SDL_GetError());
            return false;
        }

        m_paused = false;

        return true;
    }

    void SDLMixerSoundBackend::setVolume(const float volume) {
        RYO_ENSURE_VOID(isValid(), "Invalid sound backend");
        RYO_ENSURE_VOID(volume >= 0.0f, "Invalid target volume value");

        MIX_SetTrackGain(m_track, volume);
        m_volume = volume;
    }

    void SDLMixerSoundBackend::setLooping(const bool looping) {
        RYO_ENSURE_VOID(isValid(), "Invalid sound backend");

        MIX_SetTrackLoops(m_track, looping ? -1 : 0);
        m_looping = looping;
    }

    uint32_t SDLMixerSoundBackend::getDurationMilliseconds() const {
        RYO_ENSURE(isValid(), 0, "Invalid sound backend");

        return static_cast<uint32_t>(
            MIX_AudioFramesToMS(m_audio->audio, MIX_GetAudioDuration(m_audio->audio))
        );
    }

    float SDLMixerSoundBackend::getDurationSeconds() const {
        return static_cast<float>(getDurationMilliseconds()) / 1000.0f;
    }

    uint32_t SDLMixerSoundBackend::getCurrentMilliseconds() const {
        RYO_ENSURE(isValid(), 0, "Invalid sound backend");

        return static_cast<uint32_t>(
            MIX_AudioFramesToMS(m_audio->audio, MIX_GetTrackPlaybackPosition(m_track))
        );
    }

    float SDLMixerSoundBackend::getCurrentSeconds() const {
        return static_cast<float>(getCurrentMilliseconds()) / 1000.0f;
    }
}
