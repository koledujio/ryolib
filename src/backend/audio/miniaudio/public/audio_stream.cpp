#include "../private.h"

const uint32_t MAX_BUFFER_FRAMES = 1024u * 1024u;
const uint32_t MAX_SAMPLE_RATE = 384000u;

bool _toMiniaudio(ryo::AudioFormat format, ma_format& result) {
    if (format == ryo::AUDIO_FORMAT_S16) {
        result = ma_format_s16;
        return true;
    }

    if (format == ryo::AUDIO_FORMAT_F32) {
        result = ma_format_f32;
        return true;
    }

    return false;
}

bool _validDesc(const ryo::AudioEngine& engine, const ryo::AudioStreamDesc& desc, ma_format& format) {
    if (!engine.valid()) {
        ryo::errorSet("Invalid audio engine");
        return false;
    }

    if (desc.sampleRate == 0 || desc.sampleRate > MAX_SAMPLE_RATE) {
        ryo::errorSet("AudioStreamDesc.sampleRate is out of range");
        return false;
    }

    if (desc.channels == 0 || desc.channels > 8) {
        ryo::errorSet("AudioStreamDesc.channels must be between 1 and 8");
        return false;
    }

    if (!_toMiniaudio(desc.format, format)) {
        ryo::errorSet("Unsupported audio stream format");
        return false;
    }

    if (desc.bufferFrames == 0 || desc.bufferFrames > MAX_BUFFER_FRAMES) {
        ryo::errorSet("AudioStreamDesc.bufferFrames is out of range");
        return false;
    }

    if (desc.volume < 0.0f) {
        ryo::errorSet("AudioStreamDesc.volume is less than 0.0f");
        return false;
    }

    return true;
}

void _destroy(ryo::InternalAudioStream* m_internal) {
    if (!m_internal)
        return;

    if (m_internal->sound) {
        ma_sound_stop(m_internal->sound);
        ma_sound_uninit(m_internal->sound);
        delete m_internal->sound;
    }

    if (m_internal->ring) {
        ma_pcm_rb_uninit(m_internal->ring);
        delete m_internal->ring;
    }

    delete m_internal;
}

namespace ryo {
    AudioStream::AudioStream(const AudioEngine& engine, AudioStreamDesc streamDesc) {
        ma_format format;
        if (!_validDesc(engine, streamDesc, format))
            return;

        ma_pcm_rb* ring = new ma_pcm_rb;
        ma_result result = ma_pcm_rb_init(format, streamDesc.channels, streamDesc.bufferFrames, NULL, NULL, ring);

        if (result != MA_SUCCESS) {
            errorSet("Failed to create audio stream buffer: %s", ma_result_description(result));
            delete ring;
            return;
        }

        ma_pcm_rb_set_sample_rate(ring, streamDesc.sampleRate);

        ma_sound* sound = new ma_sound;
        result = ma_sound_init_from_data_source(
            engine.m_internal->engine,
            &ring->ds,
            MA_SOUND_FLAG_NO_PITCH | MA_SOUND_FLAG_NO_SPATIALIZATION,
            NULL,
            sound
        );

        if (result != MA_SUCCESS) {
            errorSet("Failed to create audio stream: %s", ma_result_description(result));
            ma_pcm_rb_uninit(ring);
            delete ring;
            delete sound;
            return;
        }

        ma_sound_set_volume(sound, streamDesc.volume);

        InternalAudioStream* intern = new InternalAudioStream;
        intern->ring = ring;
        intern->sound = sound;
        intern->format = format;
        intern->channels = streamDesc.channels;

        m_internal = intern;
    }

    AudioStream::~AudioStream() {
        _destroy(m_internal);
    }

    AudioStream::AudioStream(AudioStream&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    AudioStream& AudioStream::operator=(AudioStream&& other) {
        if (this == &other)
            return *this;

        _destroy(m_internal);
        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool AudioStream::valid() const {
        return m_internal != nullptr && m_internal->ring != nullptr && m_internal->sound != nullptr;
    }

    uint32_t AudioStream::write(const void* frames, uint32_t frameCount) {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return 0;
        }

        if (!frames) {
            errorSet("AudioStream.write frames is nullptr");
            return 0;
        }

        if (frameCount == 0)
            return 0;

        const uint8_t* source = static_cast<const uint8_t*>(frames);
        const uint32_t bytesPerFrame = ma_get_bytes_per_frame(m_internal->format, m_internal->channels);
        uint32_t totalFrames = 0;

        while (totalFrames < frameCount) {
            uint32_t writable = ma_pcm_rb_available_write(m_internal->ring);
            if (writable == 0)
                break;

            uint32_t framesToWrite = writable;
            if (framesToWrite > frameCount - totalFrames)
                framesToWrite = frameCount - totalFrames;

            void* destination = nullptr;
            ma_result result = ma_pcm_rb_acquire_write(m_internal->ring, &framesToWrite, &destination);

            if (result != MA_SUCCESS) {
                errorSet("Failed to lock audio stream buffer: %s", ma_result_description(result));
                break;
            }

            ma_copy_pcm_frames(
                destination,
                source + totalFrames * bytesPerFrame,
                framesToWrite,
                m_internal->format,
                m_internal->channels
            );

            result = ma_pcm_rb_commit_write(m_internal->ring, framesToWrite);
            if (result != MA_SUCCESS) {
                errorSet("Failed to queue audio stream frames: %s", ma_result_description(result));
                break;
            }

            totalFrames += framesToWrite;
        }

        return totalFrames;
    }

    uint32_t AudioStream::availableGet() const {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return 0;
        }

        return ma_pcm_rb_available_read(m_internal->ring);
    }

    bool AudioStream::play() {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return false;
        }

        ma_result result = ma_sound_stop(m_internal->sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to stop audio stream: %s", ma_result_description(result));
            return false;
        }

        clear();

        result = ma_sound_start(m_internal->sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to play audio stream: %s", ma_result_description(result));
            return false;
        }

        m_internal->started = true;
        m_internal->paused = false;

        return true;
    }

    bool AudioStream::resume() {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return false;
        }

        if (ma_sound_is_playing(m_internal->sound))
            return true;

        if (!m_internal->paused)
            return play();

        ma_result result = ma_sound_start(m_internal->sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to resume audio stream: %s", ma_result_description(result));
            return false;
        }

        m_internal->started = true;
        m_internal->paused = false;

        return true;
    }

    bool AudioStream::pause() {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return false;
        }

        if (!ma_sound_is_playing(m_internal->sound))
            return true;

        ma_result result = ma_sound_stop(m_internal->sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to pause audio stream: %s", ma_result_description(result));
            return false;
        }

        m_internal->paused = true;

        return true;
    }

    bool AudioStream::stop() {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return false;
        }

        ma_result result = ma_sound_stop(m_internal->sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to stop audio stream: %s", ma_result_description(result));
            return false;
        }

        clear();

        m_internal->started = false;
        m_internal->paused = false;

        return true;
    }

    void AudioStream::volumeSet(float volume) {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return;
        }

        if (volume < 0.0f) {
            errorSet("Volume value is less than 0.0f");
            return;
        }

        ma_sound_set_volume(m_internal->sound, volume);
    }

    void AudioStream::clear() {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return;
        }

        for (;;) {
            uint32_t readable = ma_pcm_rb_available_read(m_internal->ring);
            if (readable == 0)
                break;

            void* discard = nullptr;
            ma_result result = ma_pcm_rb_acquire_read(m_internal->ring, &readable, &discard);

            if (result != MA_SUCCESS) {
                errorSet("Failed to lock audio stream buffer: %s", ma_result_description(result));
                return;
            }

            result = ma_pcm_rb_commit_read(m_internal->ring, readable);
            if (result != MA_SUCCESS) {
                errorSet("Failed to clear audio stream frames: %s", ma_result_description(result));
                return;
            }
        }
    }
}
