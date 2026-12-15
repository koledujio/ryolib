#include "../private.h"

#include "ryolib/audio/audio.h"

#include <SDL3/SDL_error.h>

namespace ryo {
    Sound::Sound(const AudioEngine& engine, SoundDesc soundDesc) {
        RYO_ENSURE_VOID(engine.valid(), "Invalid audio engine");

        bool predecode = (soundDesc.loadType != SOUND_LOAD_TYPE_STREAM);

        MIX_Audio* audio = MIX_LoadAudio(engine.m_internal->mixer, soundDesc.path, predecode);
        if (!audio) {
            errorSet("Failed to load audio: %s", SDL_GetError());
            return;
        }

        MIX_Track* track = MIX_CreateTrack(engine.m_internal->mixer);
        if (!track) {
            errorSet("Failed to create track for audio: %s", SDL_GetError());
            MIX_DestroyAudio(audio);
            return;
        }

        if (!MIX_SetTrackAudio(track, audio)) {
            errorSet("Failed to set track audio: %s", SDL_GetError());
            MIX_DestroyTrack(track);
            MIX_DestroyAudio(audio);
            return;
        }

        MIX_SetTrackGain(track, soundDesc.config.volume);
        MIX_SetTrackLoops(track, soundDesc.config.looping ? -1 : 0);

        InternalAudio* internAudio = new InternalAudio;
        internAudio->audio = audio;
        internAudio->refCount = 1;

        InternalSound* intern = new InternalSound;
        intern->audio = internAudio;
        intern->track = track;

        m_internal = intern;
    }

    Sound::Sound(const AudioEngine& engine, const Sound& source) {
        RYO_ENSURE_VOID(engine.valid(), "Invalid audio engine");
        RYO_ENSURE_VOID(source.valid(), "Invalid source sound");

        MIX_Track* track = MIX_CreateTrack(engine.m_internal->mixer);
        if (!track) {
            errorSet("Failed to create track for audio: %s", SDL_GetError());
            return;
        }

        if (!MIX_SetTrackAudio(track, source.m_internal->audio->audio)) {
            errorSet("Failed to set track audio: %s", SDL_GetError());
            MIX_DestroyTrack(track);
            return;
        }

        source.m_internal->audio->refCount++;

        InternalSound* intern = new InternalSound;
        intern->audio = source.m_internal->audio;
        intern->track = track;

        m_internal = intern;
    }

    Sound::~Sound() {
        if (!m_internal)
            return;

        if (m_internal->track) {
            MIX_StopTrack(m_internal->track, 0);
            MIX_SetTrackAudio(m_internal->track, nullptr);
            MIX_DestroyTrack(m_internal->track);
            m_internal->track = nullptr;
        }

        if (m_internal->audio) {
            m_internal->audio->refCount--;

            if (m_internal->audio->refCount == 0) {
                if (m_internal->audio->audio) {
                    MIX_DestroyAudio(m_internal->audio->audio);
                    m_internal->audio->audio = nullptr;
                }
                
                delete m_internal->audio;
                m_internal->audio = nullptr;
            }
        }

        delete m_internal;
        m_internal = nullptr;
    }

    Sound::Sound(Sound&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Sound& Sound::operator=(Sound&& other) {
        if (this == &other)
            return *this;

        if (m_internal) {
            if (m_internal->track) {
                MIX_StopTrack(m_internal->track, 0);
                MIX_SetTrackAudio(m_internal->track, nullptr);
                MIX_DestroyTrack(m_internal->track);
                m_internal->track = nullptr;
            }

            if (m_internal->audio) {
                m_internal->audio->refCount--;

                if (m_internal->audio->refCount == 0) {
                    if (m_internal->audio->audio) {
                        MIX_DestroyAudio(m_internal->audio->audio);
                        m_internal->audio->audio = nullptr;
                    }

                    delete m_internal->audio;
                    m_internal->audio = nullptr;
                }
            }

            delete m_internal;
            m_internal = nullptr;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool Sound::valid() const {
        return (m_internal != nullptr &&
                m_internal->track != nullptr &&
                m_internal->audio != nullptr &&
                m_internal->audio->refCount > 0 &&
                m_internal->audio->audio != nullptr);
    }

    bool Sound::play() {
        RYO_ENSURE(valid(), false, "Invalid sound");

        if (!MIX_StopTrack(m_internal->track, 0)) {
            errorSet("Failed to stop sound: %s", SDL_GetError());
            return false;
        }

        if (!MIX_PlayTrack(m_internal->track, 0)) {
            errorSet("Failed to play sound: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    bool Sound::resume() {
        RYO_ENSURE(valid(), false, "Invalid sound");

        if (MIX_TrackPlaying(m_internal->track))
            return true;

        bool started = MIX_TrackPaused(m_internal->track)
            ? MIX_ResumeTrack(m_internal->track)
            : MIX_PlayTrack(m_internal->track, 0);

        if (!started) {
            errorSet("Failed to resume sound: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    bool Sound::pause() {
        RYO_ENSURE(valid(), false, "Invalid sound");

        if (!MIX_TrackPlaying(m_internal->track))
            return true;

        if (!MIX_PauseTrack(m_internal->track)) {
            errorSet("Failed to pause sound: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    bool Sound::stop() {
        RYO_ENSURE(valid(), false, "Invalid sound");

        if (!MIX_StopTrack(m_internal->track, 0)) {
            errorSet("Failed to stop sound: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    void Sound::volumeSet(float volume) {
        RYO_ENSURE_VOID(valid(), "Invalid sound");
        RYO_ENSURE_VOID(volume >= 0.0f, "Volume value is less than 0.0f");

        MIX_SetTrackGain(m_internal->track, volume);
    }

    void Sound::loopingSet(bool looping) {
        RYO_ENSURE_VOID(valid(), "Invalid sound");
        
        MIX_SetTrackLoops(m_internal->track, looping ? -1 : 0);
    }

    uint32_t Sound::durationMillisecondsGet() const {
        RYO_ENSURE(valid(), 0, "Invalid sound");

        return (uint32_t)MIX_AudioFramesToMS(m_internal->audio->audio, MIX_GetAudioDuration(m_internal->audio->audio));
    }

    float Sound::durationSecondsGet() const {
        RYO_ENSURE(valid(), 0.0f, "Invalid sound");

        return (float)durationMillisecondsGet() / 1000.0f;
    }

    uint32_t Sound::currentMillisecondsGet() const {
        RYO_ENSURE(valid(), 0, "Invalid sound");

        return (uint32_t)MIX_AudioFramesToMS(m_internal->audio->audio, MIX_GetTrackPlaybackPosition(m_internal->track));
    }

    float Sound::currentSecondsGet() const {
        RYO_ENSURE(valid(), 0.0f, "Invalid sound");

        return (float)currentMillisecondsGet() / 1000.0f;
    }
}