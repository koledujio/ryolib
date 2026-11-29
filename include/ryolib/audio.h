#pragma once

#include "templates.h"

namespace ryo {
    struct InternalAudioEngine;
    struct InternalSound;
    struct InternalAudioStream;

    struct SoundDesc;
    struct AudioStreamDesc;

    struct AudioEngine {
        InternalAudioEngine* internal = nullptr;

        AudioEngine();
        ~AudioEngine();

        AudioEngine(const AudioEngine&) = delete;
        AudioEngine& operator=(const AudioEngine&) = delete;

        AudioEngine(AudioEngine&&);
        AudioEngine& operator=(AudioEngine&&);

        bool valid() const;

        bool master_volume_set(float volume);
    };

    struct AudioStream {
        InternalAudioStream* internal = nullptr;

        AudioStream(const AudioEngine& engine, AudioStreamDesc streamDesc);
        ~AudioStream();

        AudioStream(const AudioStream&) = delete;
        AudioStream& operator=(const AudioStream&) = delete;

        AudioStream(AudioStream&&);
        AudioStream& operator=(AudioStream&&);

        bool valid() const;

        // Frames are interleaved. Returns the number of frames queued.
        uint32_t write(const void* frames, uint32_t frameCount);
        // Returns the number of frames waiting to be played.
        uint32_t available_get() const;

        bool play();
        bool resume();
        bool pause();
        // Pauses, seeks to beginning and clears queued PCM
        bool stop();

        void volume_set(float volume);
        void clear();
    };

    struct Sound {
        InternalSound* internal = nullptr;

        Sound(const AudioEngine& engine, SoundDesc soundDesc); // load
        Sound(const AudioEngine& engine, const Sound& source); // clone(reuse existing memory)
        ~Sound();

        Sound(const Sound&) = delete;
        Sound& operator=(const Sound&) = delete;

        Sound(Sound&&);
        Sound& operator=(Sound&&);

        bool valid() const;

        bool play();
        bool resume();
        bool pause();
        bool stop();

        void volume_set(float volume);
        void looping_set(bool looping);

        uint32_t duration_miliseconds_get() const;
        float duration_seconds_get() const;
        uint32_t current_miliseconds_get() const;
        float current_seconds_get() const;
    };

    enum SoundLoadType {
        SOUND_LOAD_TYPE_DECODE,
        SOUND_LOAD_TYPE_STREAM
    };

    struct SoundConfig {
        float volume = 1.0f;
        bool looping = false;
    };

    struct SoundDesc {
        const char* path = nullptr;
        SoundLoadType loadType = SOUND_LOAD_TYPE_DECODE;
        SoundConfig config;
    };

    enum AudioFormat {
        AUDIO_FORMAT_S16,
        AUDIO_FORMAT_F32
    };

    struct AudioStreamDesc {
        uint32_t sampleRate = 48000;
        uint16_t channels = 2;
        AudioFormat format = AUDIO_FORMAT_S16;
        uint32_t bufferFrames = 4096;
        float volume = 1.0f;
    };
}