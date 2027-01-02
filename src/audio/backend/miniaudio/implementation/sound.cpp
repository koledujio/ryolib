#include "../sound.h"

#include "../audio_device.h"
#include "../private.h"

namespace ryo {
    MiniaudioSoundBackend::MiniaudioSoundBackend(const Ref<IAudioDeviceBackend>& device)
        : ISoundBackend(device) {}

    MiniaudioSoundBackend::~MiniaudioSoundBackend() {
        if (m_valid)
            destroy();
        else
            delete m_sound;
    }

    bool MiniaudioSoundBackend::initialize(const SoundDesc& desc) {
        RYO_ENSURE(m_device && m_device->isValid(), false, "Invalid audio device backend");
        RYO_ENSURE(!m_initialized, false, "Sound backend has already been initialized");
        RYO_ENSURE(desc.path != nullptr, false, "Sound path is nullptr");
        RYO_ENSURE(desc.config.volume >= 0.0f, false, "Invalid sound configuration volume value");

        MiniaudioDeviceBackend* device = static_cast<MiniaudioDeviceBackend*>(m_device.get());
        ma_sound* sound = new ma_sound;
        const ma_uint32 flags = _miniaudioGetSoundFlags(desc.loadType);
        const ma_result result = ma_sound_init_from_file(
            device->getEngine(),
            desc.path,
            flags,
            nullptr,
            nullptr,
            sound
        );

        if (result != MA_SUCCESS) {
            errorSet("Failed to load sound from path '%s': %s", desc.path, ma_result_description(result));
            delete sound;
            return false;
        }

        _miniaudioConfigureSound(sound, desc.config);

        m_sound = sound;
        m_initialized = true;
        m_valid = true;

        return true;
    }

    bool MiniaudioSoundBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        if (m_sound) {
            ma_sound_stop(m_sound);
            ma_sound_uninit(m_sound);
            delete m_sound;
            m_sound = nullptr;
        }

        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool MiniaudioSoundBackend::isValid() const {
        return m_valid;
    }

    Ref<IAudioDeviceBackend> MiniaudioSoundBackend::getAudioDevice() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid sound backend");

        return m_device;
    }

    Ref<ISoundBackend> MiniaudioSoundBackend::clone() {
        RYO_ENSURE(isValid(), nullptr, "Invalid sound backend");

        MiniaudioDeviceBackend* device = static_cast<MiniaudioDeviceBackend*>(m_device.get());
        ma_sound* sound = new ma_sound;
        const ma_result result = ma_sound_init_copy(
            device->getEngine(),
            m_sound,
            0,
            nullptr,
            sound
        );

        if (result != MA_SUCCESS) {
            errorSet("Failed to clone sound: %s", ma_result_description(result));
            delete sound;
            return nullptr;
        }

        ma_sound_set_volume(sound, ma_sound_get_volume(m_sound));
        ma_sound_set_looping(sound, ma_sound_is_looping(m_sound));

        Ref<MiniaudioSoundBackend> cloned = Make<MiniaudioSoundBackend>(m_device);
        if (!cloned)
            return nullptr;

        cloned->m_sound = sound;
        cloned->m_initialized = true;
        cloned->m_valid = true;

        return cloned;
    }

    bool MiniaudioSoundBackend::play() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        ma_result result = ma_sound_stop(m_sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to stop sound: %s", ma_result_description(result));
            return false;
        }

        result = ma_sound_seek_to_pcm_frame(m_sound, 0);
        if (result != MA_SUCCESS) {
            errorSet("Failed to seek sound to beginning: %s", ma_result_description(result));
            return false;
        }

        result = ma_sound_start(m_sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to start sound: %s", ma_result_description(result));
            return false;
        }

        m_paused = false;

        return true;
    }

    bool MiniaudioSoundBackend::resume() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        if (ma_sound_is_playing(m_sound))
            return true;

        if (!m_paused)
            return play();

        const ma_result result = ma_sound_start(m_sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to resume sound: %s", ma_result_description(result));
            return false;
        }

        m_paused = false;

        return true;
    }

    bool MiniaudioSoundBackend::pause() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        if (!ma_sound_is_playing(m_sound))
            return true;

        const ma_result result = ma_sound_stop(m_sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to pause sound: %s", ma_result_description(result));
            return false;
        }

        m_paused = true;

        return true;
    }

    bool MiniaudioSoundBackend::stop() {
        RYO_ENSURE(isValid(), false, "Invalid sound backend");

        ma_result result = ma_sound_stop(m_sound);
        if (result != MA_SUCCESS) {
            errorSet("Failed to stop sound: %s", ma_result_description(result));
            return false;
        }

        result = ma_sound_seek_to_pcm_frame(m_sound, 0);
        if (result != MA_SUCCESS) {
            errorSet("Failed to seek sound to beginning: %s", ma_result_description(result));
            return false;
        }

        m_paused = false;

        return true;
    }

    void MiniaudioSoundBackend::setVolume(const float volume) {
        RYO_ENSURE_VOID(isValid(), "Invalid sound backend");
        RYO_ENSURE_VOID(volume >= 0.0f, "Invalid target volume value");

        ma_sound_set_volume(m_sound, volume);
    }

    void MiniaudioSoundBackend::setLooping(const bool looping) {
        RYO_ENSURE_VOID(isValid(), "Invalid sound backend");

        ma_sound_set_looping(m_sound, looping ? MA_TRUE : MA_FALSE);
    }

    uint32_t MiniaudioSoundBackend::getDurationMilliseconds() const {
        return static_cast<uint32_t>(getDurationSeconds() * 1000.0f);
    }

    float MiniaudioSoundBackend::getDurationSeconds() const {
        RYO_ENSURE(isValid(), 0.0f, "Invalid sound backend");

        float length = 0.0f;
        const ma_result result = ma_sound_get_length_in_seconds(m_sound, &length);
        RYO_ASSERT(result == MA_SUCCESS, 0.0f, "Failed to get sound length in seconds");

        return length;
    }

    uint32_t MiniaudioSoundBackend::getCurrentMilliseconds() const {
        return static_cast<uint32_t>(getCurrentSeconds() * 1000.0f);
    }

    float MiniaudioSoundBackend::getCurrentSeconds() const {
        RYO_ENSURE(isValid(), 0.0f, "Invalid sound backend");

        float cursor = 0.0f;
        const ma_result result = ma_sound_get_cursor_in_seconds(m_sound, &cursor);
        RYO_ASSERT(result == MA_SUCCESS, 0.0f, "Failed to get sound cursor in seconds");

        return cursor;
    }
}
