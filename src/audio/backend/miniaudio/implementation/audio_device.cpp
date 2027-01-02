#include "../audio_device.h"

#include "../audio_stream.h"
#include "../audio_system.h"
#include "../private.h"
#include "../sound.h"

#include "ryolib/audio/backend/audio_system.h"

namespace ryo {
    MiniaudioDeviceBackend::MiniaudioDeviceBackend(const Ref<IAudioSystemBackend>& system)
        : IAudioDeviceBackend(system) {}

    MiniaudioDeviceBackend::~MiniaudioDeviceBackend() {
        if (m_valid)
            destroy();
        else
            delete m_engine;
    }

    bool MiniaudioDeviceBackend::initialize(const AudioDeviceEntry& entry) {
        RYO_ENSURE(m_system && m_system->isValid(), false, "Invalid audio system backend");
        RYO_ENSURE(!m_initialized, false, "Audio device backend has already been initialized");

        MiniaudioSystemBackend* system = static_cast<MiniaudioSystemBackend*>(m_system.get());
        const MiniaudioDeviceInfo* info = system->findDevice(entry.uniqueId);
        RYO_ENSURE(info != nullptr, false, "Invalid audio device entry");

        ma_engine_config config = ma_engine_config_init();
        if (info->hasId) {
            m_selectedId = info->id;
            config.pPlaybackDeviceID = &m_selectedId;
        }

        ma_engine* engine = new ma_engine;
        const ma_result result = ma_engine_init(&config, engine);
        if (result != MA_SUCCESS) {
            errorSet("Failed to create miniaudio engine: %s", ma_result_description(result));
            delete engine;
            return false;
        }

        m_engine = engine;
        m_initialized = true;
        m_valid = true;

        return true;
    }

    bool MiniaudioDeviceBackend::initializeDefault() {
        RYO_ENSURE(m_system && m_system->isValid(), false, "Invalid audio system backend");
        RYO_ENSURE(!m_initialized, false, "Audio device backend has already been initialized");

        MiniaudioSystemBackend* system = static_cast<MiniaudioSystemBackend*>(m_system.get());

        ma_engine_config config = ma_engine_config_init();

        ma_engine* engine = new ma_engine;
        const ma_result result = ma_engine_init(&config, engine);
        if (result != MA_SUCCESS) {
            errorSet("Failed to create default miniaudio engine: %s (code %d)", ma_result_description(result), result);
            delete engine;
            return false;
        }

        m_engine = engine;
        m_initialized = true;
        m_valid = true;

        return true;
    }

    bool MiniaudioDeviceBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid audio device backend");

        if (m_engine) {
            ma_engine_uninit(m_engine);
            delete m_engine;
            m_engine = nullptr;
        }

        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool MiniaudioDeviceBackend::isValid() const {
        return m_valid;
    }

    Ref<IAudioSystemBackend> MiniaudioDeviceBackend::getAudioSystem() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio device backend");

        return m_system;
    }

    bool MiniaudioDeviceBackend::setMasterVolume(const float volume) {
        RYO_ENSURE(isValid(), false, "Invalid audio device backend");
        RYO_ENSURE(volume >= 0.0f, false, "Invalid target volume value");

        const ma_result result = ma_engine_set_volume(m_engine, volume);
        if (result != MA_SUCCESS) {
            errorSet("Failed to set miniaudio master volume: %s", ma_result_description(result));
            return false;
        }

        return true;
    }

    Ref<IAudioStreamBackend> MiniaudioDeviceBackend::createAudioStream(const AudioStreamDesc& desc) {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio device backend");
        RYO_ENSURE(desc.volume >= 0.0f, nullptr, "Invalid audio stream configuration volume value");

        return Make<MiniaudioStreamBackend>(Ref<IAudioDeviceBackend>(this));
    }

    Ref<ISoundBackend> MiniaudioDeviceBackend::createSound(const SoundDesc& desc) {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio device backend");
        RYO_ENSURE(desc.path != nullptr, nullptr, "Invalid sound path");
        RYO_ENSURE(desc.config.volume >= 0.0f, nullptr, "Invalid sound configuration volume value");

        return Make<MiniaudioSoundBackend>(Ref<IAudioDeviceBackend>(this));
    }

    ma_engine* MiniaudioDeviceBackend::getEngine() const {
        return m_engine;
    }
}
