#include "../private.h"

namespace ryo {
    Sound::Sound(const AudioEngine& engine, SoundDesc soundDesc) {
        RYO_ENSURE_VOID(engine.valid(), "Invalid audio engine");
        RYO_ENSURE_VOID(soundDesc.path != nullptr, "SoundDesc.path is nullptr");

        ma_sound* sound = new ma_sound;

        ma_uint32 flags = _soundGetFlags(soundDesc.loadType);
        ma_result result = ma_sound_init_from_file(
            engine.m_internal->engine,
            soundDesc.path,
            flags,
            NULL,
            NULL,
            sound
        );

        if (result != MA_SUCCESS) {
            errorSet("Failed to load sound from path '%s': %s", soundDesc.path, ma_result_description(result));
            delete sound;
            return;
        }

        _configureSound(sound, soundDesc.config);

        InternalSound* intern = new InternalSound;
        intern->sound = sound;

        m_internal = intern;
    }

    Sound::Sound(const AudioEngine& engine, const Sound& source) {
        RYO_ENSURE_VOID(engine.valid(), "Invalid audio engine");
        RYO_ENSURE_VOID(source.valid(), "Invalid source sound");

        ma_sound* sourceSound = source.m_internal->sound;
        ma_sound* cloneSound = new ma_sound;

        ma_result result = ma_sound_init_copy(
            engine.m_internal->engine,
            sourceSound,
            0,
            NULL,
            cloneSound
        );

        if (result != MA_SUCCESS) {
            errorSet("Failed to clone sound from path: %s", ma_result_description(result));
            delete cloneSound;
            return;
        }

        InternalSound* intern = new InternalSound;
        intern->sound = cloneSound;

        m_internal = intern;
    }

    Sound::Sound(Sound&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Sound& Sound::operator=(Sound&& other) {
        if (this == &other)
            return *this;

        if (m_internal) {
            if (m_internal->sound) {
                ma_sound_uninit(m_internal->sound);
                delete m_internal->sound;
            }

            delete m_internal;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    Sound::~Sound() {
        if (!m_internal)
            return;

        if (m_internal->sound) {
            ma_sound_uninit(m_internal->sound);
            delete m_internal->sound;
        }

        delete m_internal;
    }

    bool Sound::valid() const {
        return m_internal != nullptr && m_internal->sound != nullptr;
    }

    bool Sound::play() {
        RYO_ENSURE(valid(), false, "Invalid sound");

        ma_result result = ma_sound_stop(m_internal->sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to stop sound: %s", ma_result_description(result));
            return false;
        }

        result = ma_sound_seek_to_pcm_frame(m_internal->sound, 0);
        if (result != MA_SUCCESS) {
            errorSet("Failed to seek sound to beginning: %s", ma_result_description(result));
            return false;
        }

        result = ma_sound_start(m_internal->sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to start sound: %s", ma_result_description(result));
            return false;
        }

        m_internal->started = true;
        m_internal->paused = false;

        return true;
    }

    bool Sound::resume() {
        RYO_ENSURE(valid(), false, "Invalid sound");

        if (ma_sound_is_playing(m_internal->sound))
            return true;

        if (!m_internal->paused)
            return play();

        ma_result result = ma_sound_start(m_internal->sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to resume sound: %s", ma_result_description(result));
            return false;
        }

        m_internal->started = true;
        m_internal->paused = false;

        return true;
    }

    bool Sound::pause() {
        RYO_ENSURE(valid(), false, "Invalid sound");

        if (!ma_sound_is_playing(m_internal->sound))
            return true;

        ma_result result = ma_sound_stop(m_internal->sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to pause sound: %s", ma_result_description(result));
            return false;
        }

        m_internal->paused = true;

        return true;
    }

    bool Sound::stop() {
        RYO_ENSURE(valid(), false, "Invalid sound");

        ma_result result = ma_sound_stop(m_internal->sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to stop sound: %s", ma_result_description(result));
            return false;
        }

        result = ma_sound_seek_to_pcm_frame(m_internal->sound, 0);
        if (result != MA_SUCCESS) {
            errorSet("Failed to seek sound to beginning: %s", ma_result_description(result));
            return false;
        }

        m_internal->started = false;
        m_internal->paused = false;

        return true;
    }

    void Sound::volumeSet(float volume) {
        RYO_ENSURE_VOID(valid(), "Invalid sound");
        RYO_ENSURE_VOID(volume > 0.0f, "Volume value is less than 0.0f");

        ma_sound_set_volume(m_internal->sound, volume);
    }

    void Sound::loopingSet(bool looping) {
        RYO_ENSURE_VOID(valid(), "Invalid sound");

        ma_sound_set_looping(m_internal->sound, looping ? MA_TRUE : MA_FALSE);
    }

    uint32_t Sound::durationMillisecondsGet() const {
        return static_cast<uint32_t>(durationSecondsGet() * 1000.0f);
    }

    float Sound::durationSecondsGet() const {
        RYO_ENSURE(valid(), 0.0f, "Invalid sound");

        float length = 0.0f;
        ma_result result = ma_sound_get_length_in_seconds(m_internal->sound, &length);
        RYO_ASSERT(result == MA_SUCCESS, 0.0f, "Failed to get sound length in seconds");
        return length;
    }

    uint32_t Sound::currentMillisecondsGet() const {
        return static_cast<uint32_t>(currentSecondsGet() * 1000.0f);
    }

    float Sound::currentSecondsGet() const {
        RYO_ENSURE(valid(), 0.0f, "Invalid sound");

        float cursor = 0.0f;
        ma_result result = ma_sound_get_cursor_in_seconds(m_internal->sound, &cursor);
        RYO_ASSERT(result == MA_SUCCESS, 0.0f, "Failed to get sound cursor in seconds");
        return cursor;
    }
}