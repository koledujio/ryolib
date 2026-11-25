#include "private.h"

#include <ryolib/audio.h>
#include <ryolibc/audio.h>

namespace {
    ryo::SoundDesc to_cpp(RyoSoundDesc desc) {
        ryo::SoundDesc result{};
        result.path = desc.path;
        result.loadType = static_cast<ryo::SoundLoadType>(desc.loadType);
        result.config.volume = desc.config.volume;
        result.config.looping = desc.config.looping != RYFALSE;
        return result;
    }
}

extern "C" {
    RyoAudioEngine* ryo_audio_engine_create(void) {
        RYO_C_TRY
        return reinterpret_cast<RyoAudioEngine*>(new ryo::AudioEngine());
        RYO_C_CATCH(nullptr)
    }

    void ryo_audio_engine_destroy(RyoAudioEngine* engine) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::AudioEngine*>(engine);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_audio_engine_valid(const RyoAudioEngine* engine) {
        if (!engine)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<const ryo::AudioEngine*>(engine)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_audio_engine_set_master_volume(RyoAudioEngine* engine, float volume) {
        if (!engine)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<ryo::AudioEngine*>(engine)->master_volume_set(volume) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RyoSound* ryo_sound_create_load(RyoAudioEngine* engine, RyoSoundDesc soundDesc) {
        if (!engine)
            return nullptr;

        RYO_C_TRY
        const ryo::AudioEngine& audioEngine = *reinterpret_cast<const ryo::AudioEngine*>(engine);
        return reinterpret_cast<RyoSound*>(new ryo::Sound(audioEngine, to_cpp(soundDesc)));
        RYO_C_CATCH(nullptr)
    }

    RyoSound* ryo_sound_create_clone(RyoAudioEngine* engine, RyoSound* source) {
        if (!engine || !source)
            return nullptr;

        RYO_C_TRY
        const ryo::AudioEngine& audioEngine = *reinterpret_cast<const ryo::AudioEngine*>(engine);
        const ryo::Sound& soundSource = *reinterpret_cast<const ryo::Sound*>(source);
        return reinterpret_cast<RyoSound*>(new ryo::Sound(audioEngine, soundSource));
        RYO_C_CATCH(nullptr)
    }

    void ryo_sound_destroy(RyoSound* sound) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::Sound*>(sound);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_sound_valid(RyoSound* sound) {
        if (!sound)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Sound*>(sound)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_sound_play(RyoSound* sound) {
        if (!sound)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<ryo::Sound*>(sound)->play() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_sound_pause(RyoSound* sound) {
        if (!sound)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<ryo::Sound*>(sound)->pause() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_sound_stop(RyoSound* sound) {
        if (!sound)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<ryo::Sound*>(sound)->stop() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    void ryo_sound_volume_set(RyoSound* sound, float volume) {
        if (!sound)
            return;

        RYO_C_TRY
        reinterpret_cast<ryo::Sound*>(sound)->volume_set(volume);
        RYO_C_CATCH_VOID
    }

    void ryo_sound_looping_set(RyoSound* sound, RYBOOL looping) {
        if (!sound)
            return;

        RYO_C_TRY
        reinterpret_cast<ryo::Sound*>(sound)->looping_set(looping != RYFALSE);
        RYO_C_CATCH_VOID
    }

    uint32_t ryo_sound_duration_miliseconds_get(RyoSound* sound) {
        if (!sound)
            return 0;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Sound*>(sound)->duration_miliseconds_get();
        RYO_C_CATCH(0)
    }

    float ryo_sound_duration_seconds_get(RyoSound* sound) {
        if (!sound)
            return 0.0f;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Sound*>(sound)->duration_seconds_get();
        RYO_C_CATCH(0.0f)
    }

    uint32_t ryo_sound_current_miliseconds_get(RyoSound* sound) {
        if (!sound)
            return 0;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Sound*>(sound)->current_miliseconds_get();
        RYO_C_CATCH(0)
    }

    float ryo_sound_current_seconds_get(RyoSound* sound) {
        if (!sound)
            return 0.0f;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Sound*>(sound)->current_seconds_get();
        RYO_C_CATCH(0.0f)
    }
}
