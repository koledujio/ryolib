#include "../private.h"

const uint32_t MAX_BUFFER_FRAMES = 1024u * 1024u;
const uint32_t MAX_SAMPLE_RATE = 384000u;

bool _to_miniaudio(ryo::AudioFormat format, ma_format& result) {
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

bool _valid_desc(const ryo::AudioEngine& engine, const ryo::AudioStreamDesc& desc, ma_format& format) {
    if (!engine.valid()) {
        ryo::error_set("Invalid audio engine");
        return false;
    }

    if (desc.sampleRate == 0 || desc.sampleRate > MAX_SAMPLE_RATE) {
        ryo::error_set("AudioStreamDesc.sampleRate is out of range");
        return false;
    }

    if (desc.channels == 0 || desc.channels > 8) {
        ryo::error_set("AudioStreamDesc.channels must be between 1 and 8");
        return false;
    }

    if (!_to_miniaudio(desc.format, format)) {
        ryo::error_set("Unsupported audio stream format");
        return false;
    }

    if (desc.bufferFrames == 0 || desc.bufferFrames > MAX_BUFFER_FRAMES) {
        ryo::error_set("AudioStreamDesc.bufferFrames is out of range");
        return false;
    }

    if (desc.volume < 0.0f) {
        ryo::error_set("AudioStreamDesc.volume is less than 0.0f");
        return false;
    }

    return true;
}

void _destroy(ryo::InternalAudioStream* internal) {
    if (!internal)
        return;

    if (internal->sound) {
        ma_sound_stop(internal->sound);
        ma_sound_uninit(internal->sound);
        delete internal->sound;
    }

    if (internal->ring) {
        ma_pcm_rb_uninit(internal->ring);
        delete internal->ring;
    }

    delete internal;
}

namespace ryo {
    AudioStream::AudioStream(const AudioEngine& engine, AudioStreamDesc streamDesc) {
        ma_format format;
        if (!_valid_desc(engine, streamDesc, format))
            return;

        ma_pcm_rb* ring = new ma_pcm_rb;
        ma_result result = ma_pcm_rb_init(format, streamDesc.channels, streamDesc.bufferFrames, NULL, NULL, ring);

        if (result != MA_SUCCESS) {
            error_set("Failed to create audio stream buffer: %s", ma_result_description(result));
            delete ring;
            return;
        }

        ma_pcm_rb_set_sample_rate(ring, streamDesc.sampleRate);

        ma_sound* sound = new ma_sound;
        result = ma_sound_init_from_data_source(
            engine.internal->engine,
            &ring->ds,
            MA_SOUND_FLAG_NO_PITCH | MA_SOUND_FLAG_NO_SPATIALIZATION,
            NULL,
            sound
        );

        if (result != MA_SUCCESS) {
            error_set("Failed to create audio stream: %s", ma_result_description(result));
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

        internal = intern;
    }

    AudioStream::~AudioStream() {
        _destroy(internal);
    }

    AudioStream::AudioStream(AudioStream&& other) : internal(other.internal) {
        other.internal = nullptr;
    }

    AudioStream& AudioStream::operator=(AudioStream&& other) {
        if (this == &other)
            return *this;

        _destroy(internal);
        internal = other.internal;
        other.internal = nullptr;

        return *this;
    }

    bool AudioStream::valid() const {
        return internal != nullptr && internal->ring != nullptr && internal->sound != nullptr;
    }

    uint32_t AudioStream::write(const void* frames, uint32_t frameCount) {
        if (!valid()) {
            error_set("Invalid audio stream");
            return 0;
        }

        if (!frames) {
            error_set("AudioStream.write frames is nullptr");
            return 0;
        }

        if (frameCount == 0)
            return 0;

        const uint8_t* source = static_cast<const uint8_t*>(frames);
        const uint32_t bytesPerFrame = ma_get_bytes_per_frame(internal->format, internal->channels);
        uint32_t totalFrames = 0;

        while (totalFrames < frameCount) {
            uint32_t writable = ma_pcm_rb_available_write(internal->ring);
            if (writable == 0)
                break;

            uint32_t framesToWrite = writable;
            if (framesToWrite > frameCount - totalFrames)
                framesToWrite = frameCount - totalFrames;

            void* destination = nullptr;
            ma_result result = ma_pcm_rb_acquire_write(internal->ring, &framesToWrite, &destination);

            if (result != MA_SUCCESS) {
                error_set("Failed to lock audio stream buffer: %s", ma_result_description(result));
                break;
            }

            ma_copy_pcm_frames(
                destination,
                source + totalFrames * bytesPerFrame,
                framesToWrite,
                internal->format,
                internal->channels
            );

            result = ma_pcm_rb_commit_write(internal->ring, framesToWrite);
            if (result != MA_SUCCESS) {
                error_set("Failed to queue audio stream frames: %s", ma_result_description(result));
                break;
            }

            totalFrames += framesToWrite;
        }

        return totalFrames;
    }

    uint32_t AudioStream::available_get() const {
        if (!valid()) {
            error_set("Invalid audio stream");
            return 0;
        }

        return ma_pcm_rb_available_read(internal->ring);
    }

    bool AudioStream::play() {
        if (!valid()) {
            error_set("Invalid audio stream");
            return false;
        }

        ma_result result = ma_sound_stop(internal->sound);
        if (result != MA_SUCCESS) {
            error_set("Failed to stop audio stream: %s", ma_result_description(result));
            return false;
        }

        clear();

        result = ma_sound_start(internal->sound);
        if (result != MA_SUCCESS) {
            error_set("Failed to play audio stream: %s", ma_result_description(result));
            return false;
        }

        internal->started = true;
        internal->paused = false;

        return true;
    }

    bool AudioStream::resume() {
        if (!valid()) {
            error_set("Invalid audio stream");
            return false;
        }

        if (ma_sound_is_playing(internal->sound))
            return true;

        if (!internal->paused)
            return play();

        ma_result result = ma_sound_start(internal->sound);
        if (result != MA_SUCCESS) {
            error_set("Failed to resume audio stream: %s", ma_result_description(result));
            return false;
        }

        internal->started = true;
        internal->paused = false;

        return true;
    }

    bool AudioStream::pause() {
        if (!valid()) {
            error_set("Invalid audio stream");
            return false;
        }

        if (!ma_sound_is_playing(internal->sound))
            return true;

        ma_result result = ma_sound_stop(internal->sound);
        if (result != MA_SUCCESS) {
            error_set("Failed to pause audio stream: %s", ma_result_description(result));
            return false;
        }

        internal->paused = true;

        return true;
    }

    bool AudioStream::stop() {
        if (!valid()) {
            error_set("Invalid audio stream");
            return false;
        }

        ma_result result = ma_sound_stop(internal->sound);
        if (result != MA_SUCCESS) {
            error_set("Failed to stop audio stream: %s", ma_result_description(result));
            return false;
        }

        clear();

        internal->started = false;
        internal->paused = false;

        return true;
    }

    void AudioStream::volume_set(float volume) {
        if (!valid()) {
            error_set("Invalid audio stream");
            return;
        }

        if (volume < 0.0f) {
            error_set("Volume value is less than 0.0f");
            return;
        }

        ma_sound_set_volume(internal->sound, volume);
    }

    void AudioStream::clear() {
        if (!valid()) {
            error_set("Invalid audio stream");
            return;
        }

        for (;;) {
            uint32_t readable = ma_pcm_rb_available_read(internal->ring);
            if (readable == 0)
                break;

            void* discard = nullptr;
            ma_result result = ma_pcm_rb_acquire_read(internal->ring, &readable, &discard);

            if (result != MA_SUCCESS) {
                error_set("Failed to lock audio stream buffer: %s", ma_result_description(result));
                return;
            }

            result = ma_pcm_rb_commit_read(internal->ring, readable);
            if (result != MA_SUCCESS) {
                error_set("Failed to clear audio stream frames: %s", ma_result_description(result));
                return;
            }
        }
    }
}
