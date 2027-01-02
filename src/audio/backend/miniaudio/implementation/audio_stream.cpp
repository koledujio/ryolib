#include "../audio_stream.h"

#include "../audio_device.h"
#include "../private.h"

namespace ryo {
    MiniaudioStreamBackend::MiniaudioStreamBackend(const Ref<IAudioDeviceBackend>& device)
        : IAudioStreamBackend(device) {}

    MiniaudioStreamBackend::~MiniaudioStreamBackend() {
        if (m_valid)
            destroy();
        else {
            delete m_sound;
            delete m_ring;
        }
    }

    bool MiniaudioStreamBackend::initialize(const AudioStreamDesc& desc) {
        RYO_ENSURE(m_device && m_device->isValid(), false, "Invalid audio device backend");
        RYO_ENSURE(!m_initialized, false, "Audio stream backend has already been initialized");
        RYO_ENSURE(desc.sampleRate > 0 && desc.sampleRate <= kMiniaudioMaxSampleRate, false, "Audio stream sample rate is out of range");
        RYO_ENSURE(desc.channels > 0 && desc.channels <= 8, false, "Audio stream channel count must be between 1 and 8");
        RYO_ENSURE(desc.bufferFrames > 0 && desc.bufferFrames <= kMiniaudioMaxBufferFrames, false, "Audio stream buffer size is out of range");
        RYO_ENSURE(desc.volume >= 0.0f, false, "Invalid audio stream configuration volume value");

        ma_format format = ma_format_s16;
        if (!_miniaudioToFormat(desc.format, format)) {
            errorSet("Unsupported audio stream format");
            return false;
        }

        ma_pcm_rb* ring = new ma_pcm_rb;
        ma_result result = ma_pcm_rb_init(format, desc.channels, desc.bufferFrames, nullptr, nullptr, ring);
        if (result != MA_SUCCESS) {
            errorSet("Failed to create audio stream ring buffer: %s", ma_result_description(result));
            delete ring;
            return false;
        }

        ma_pcm_rb_set_sample_rate(ring, desc.sampleRate);

        MiniaudioDeviceBackend* device = static_cast<MiniaudioDeviceBackend*>(m_device.get());
        ma_sound* sound = new ma_sound;
        result = ma_sound_init_from_data_source(
            device->getEngine(),
            &ring->ds,
            MA_SOUND_FLAG_NO_PITCH | MA_SOUND_FLAG_NO_SPATIALIZATION,
            nullptr,
            sound
        );

        if (result != MA_SUCCESS) {
            errorSet("Failed to create audio stream sound: %s", ma_result_description(result));
            ma_pcm_rb_uninit(ring);
            delete ring;
            delete sound;
            return false;
        }

        ma_sound_set_volume(sound, desc.volume);

        m_ring = ring;
        m_sound = sound;
        m_format = format;
        m_channels = desc.channels;
        m_initialized = true;
        m_valid = true;

        return true;
    }

    bool MiniaudioStreamBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        if (m_sound) {
            ma_sound_stop(m_sound);
            ma_sound_uninit(m_sound);
            delete m_sound;
            m_sound = nullptr;
        }

        if (m_ring) {
            ma_pcm_rb_uninit(m_ring);
            delete m_ring;
            m_ring = nullptr;
        }

        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool MiniaudioStreamBackend::isValid() const {
        return m_valid;
    }

    Ref<IAudioDeviceBackend> MiniaudioStreamBackend::getAudioDevice() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio stream backend");

        return m_device;
    }

    uint32_t MiniaudioStreamBackend::write(const void* frames, const uint32_t frameCount) {
        RYO_ENSURE(isValid(), 0, "Invalid audio stream backend");
        RYO_ENSURE(frames != nullptr, 0, "Invalid frames array");

        if (frameCount == 0)
            return 0;

        const uint8_t* source = static_cast<const uint8_t*>(frames);
        const uint32_t bytesPerFrame = ma_get_bytes_per_frame(m_format, m_channels);
        uint32_t totalFrames = 0;

        while (totalFrames < frameCount) {
            uint32_t writable = ma_pcm_rb_available_write(m_ring);
            if (writable == 0)
                break;

            uint32_t framesToWrite = writable;
            if (framesToWrite > frameCount - totalFrames)
                framesToWrite = frameCount - totalFrames;

            void* destination = nullptr;
            ma_result result = ma_pcm_rb_acquire_write(m_ring, &framesToWrite, &destination);
            if (result != MA_SUCCESS) {
                errorSet("Failed to lock audio stream buffer: %s", ma_result_description(result));
                break;
            }

            ma_copy_pcm_frames(
                destination,
                source + static_cast<size_t>(totalFrames) * bytesPerFrame,
                framesToWrite,
                m_format,
                m_channels
            );

            result = ma_pcm_rb_commit_write(m_ring, framesToWrite);
            if (result != MA_SUCCESS) {
                errorSet("Failed to queue audio stream frames: %s", ma_result_description(result));
                break;
            }

            totalFrames += framesToWrite;
        }

        return totalFrames;
    }

    uint32_t MiniaudioStreamBackend::getAvailable() const {
        RYO_ENSURE(isValid(), 0, "Invalid audio stream backend");

        return ma_pcm_rb_available_read(m_ring);
    }

    bool MiniaudioStreamBackend::play() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        ma_result result = ma_sound_stop(m_sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to stop audio stream: %s", ma_result_description(result));
            return false;
        }

        clear();

        result = ma_sound_start(m_sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to play audio stream: %s", ma_result_description(result));
            return false;
        }

        m_paused = false;

        return true;
    }

    bool MiniaudioStreamBackend::resume() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        if (ma_sound_is_playing(m_sound))
            return true;

        if (!m_paused)
            return play();

        const ma_result result = ma_sound_start(m_sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to resume audio stream: %s", ma_result_description(result));
            return false;
        }

        m_paused = false;

        return true;
    }

    bool MiniaudioStreamBackend::pause() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        if (!ma_sound_is_playing(m_sound))
            return true;

        const ma_result result = ma_sound_stop(m_sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to pause audio stream: %s", ma_result_description(result));
            return false;
        }

        m_paused = true;

        return true;
    }

    bool MiniaudioStreamBackend::stop() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        const ma_result result = ma_sound_stop(m_sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to stop audio stream: %s", ma_result_description(result));
            return false;
        }

        clear();
        m_paused = false;

        return true;
    }

    void MiniaudioStreamBackend::setVolume(const float volume) {
        RYO_ENSURE_VOID(isValid(), "Invalid audio stream backend");
        RYO_ENSURE_VOID(volume >= 0.0f, "Invalid target volume value");

        ma_sound_set_volume(m_sound, volume);
    }

    void MiniaudioStreamBackend::clear() {
        RYO_ENSURE_VOID(isValid(), "Invalid audio stream backend");

        for (;;) {
            uint32_t readable = ma_pcm_rb_available_read(m_ring);
            if (readable == 0)
                break;

            void* discard = nullptr;
            ma_result result = ma_pcm_rb_acquire_read(m_ring, &readable, &discard);
            if (result != MA_SUCCESS) {
                errorSet("Failed to lock audio stream buffer: %s", ma_result_description(result));
                return;
            }

            result = ma_pcm_rb_commit_read(m_ring, readable);
            if (result != MA_SUCCESS) {
                errorSet("Failed to clear audio stream frames: %s", ma_result_description(result));
                return;
            }
        }
    }
}
