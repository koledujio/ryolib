#include "../private.h"

namespace ryo {
    AudioEngine::AudioEngine() {
        ma_engine* engine = new ma_engine;
        ma_result result = ma_engine_init(NULL, engine);

        if (result != MA_SUCCESS) {
            delete engine;
            errorSet("Failed to create miniaudio audio engine: %s", ma_result_description(result));
            return;
        }

        InternalAudioEngine* intern = new InternalAudioEngine;
        intern->engine = engine;

        m_internal = intern;
    }

    AudioEngine::~AudioEngine() {
        if (!m_internal)
            return;

        if (m_internal->engine) {
            ma_engine_uninit(m_internal->engine);
            delete m_internal->engine;
        }

        delete m_internal;
    }

    AudioEngine::AudioEngine(AudioEngine&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    AudioEngine& AudioEngine::operator=(AudioEngine&& other) {
        if (this == &other)
            return *this;

        if (m_internal) {
            if (m_internal->engine) {
                ma_engine_uninit(m_internal->engine);
                delete m_internal->engine;
            }

            delete m_internal;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool AudioEngine::valid() const {
        return m_internal != nullptr && m_internal->engine != nullptr;
    }

    bool AudioEngine::masterVolumeSet(float volume) {
        RYO_ENSURE(valid(), false, "Invalid audio engine");
        RYO_ENSURE(volume > 0.0f, false, "Volume value is less than 0.0f");

        ma_result result = ma_engine_set_volume(m_internal->engine, volume);

        if (result != MA_SUCCESS) {
            errorSet("Failed to set audio engine master volume: %s", ma_result_description(result));
            return false;
        }

        return true;
    }
}