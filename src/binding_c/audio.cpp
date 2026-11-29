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

    ryo::AudioStreamDesc to_cpp(RyoAudioStreamDesc desc) {
        ryo::AudioStreamDesc result{};
        result.sampleRate = desc.sampleRate;
        result.channels = desc.channels;
        result.format = static_cast<ryo::AudioFormat>(desc.format);
        result.bufferFrames = desc.bufferFrames;
        result.volume = desc.volume;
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
        RYO_C_REQUIRE(engine, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<const ryo::AudioEngine*>(engine)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_audio_engine_set_master_volume(RyoAudioEngine* engine, float volume) {
        RYO_C_REQUIRE(engine, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::AudioEngine*>(engine)->master_volume_set(volume) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RyoAudioStream* ryo_audio_stream_create(RyoAudioEngine* engine, RyoAudioStreamDesc streamDesc) {
        RYO_C_REQUIRE(engine, nullptr)

        RYO_C_TRY
        const ryo::AudioEngine& audioEngine = *reinterpret_cast<const ryo::AudioEngine*>(engine);
        return reinterpret_cast<RyoAudioStream*>(new ryo::AudioStream(audioEngine, to_cpp(streamDesc)));
        RYO_C_CATCH(nullptr)
    }

    void ryo_audio_stream_destroy(RyoAudioStream* stream) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::AudioStream*>(stream);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_audio_stream_valid(RyoAudioStream* stream) {
        RYO_C_REQUIRE(stream, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::AudioStream*>(stream)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    uint32_t ryo_audio_stream_write(RyoAudioStream* stream, const void* frames, uint32_t frameCount) {
        RYO_C_REQUIRE(stream && frames, 0)

        RYO_C_TRY
        return reinterpret_cast<ryo::AudioStream*>(stream)->write(frames, frameCount);
        RYO_C_CATCH(0)
    }

    uint32_t ryo_audio_stream_available_get(RyoAudioStream* stream) {
        RYO_C_REQUIRE(stream, 0)

        RYO_C_TRY
        return reinterpret_cast<ryo::AudioStream*>(stream)->available_get();
        RYO_C_CATCH(0)
    }

    RYBOOL ryo_audio_stream_play(RyoAudioStream* stream) {
        RYO_C_REQUIRE(stream, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::AudioStream*>(stream)->play() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_audio_stream_resume(RyoAudioStream* stream) {
        RYO_C_REQUIRE(stream, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::AudioStream*>(stream)->resume() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_audio_stream_pause(RyoAudioStream* stream) {
        RYO_C_REQUIRE(stream, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::AudioStream*>(stream)->pause() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_audio_stream_stop(RyoAudioStream* stream) {
        RYO_C_REQUIRE(stream, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::AudioStream*>(stream)->stop() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    void ryo_audio_stream_volume_set(RyoAudioStream* stream, float volume) {
        RYO_C_REQUIRE_VOID(stream)

        RYO_C_TRY
        reinterpret_cast<ryo::AudioStream*>(stream)->volume_set(volume);
        RYO_C_CATCH_VOID
    }

    void ryo_audio_stream_clear(RyoAudioStream* stream) {
        RYO_C_REQUIRE_VOID(stream)

        RYO_C_TRY
        reinterpret_cast<ryo::AudioStream*>(stream)->clear();
        RYO_C_CATCH_VOID
    }

    RyoSound* ryo_sound_create_load(RyoAudioEngine* engine, RyoSoundDesc soundDesc) {
        RYO_C_REQUIRE(engine, nullptr)

        RYO_C_TRY
        const ryo::AudioEngine& audioEngine = *reinterpret_cast<const ryo::AudioEngine*>(engine);
        return reinterpret_cast<RyoSound*>(new ryo::Sound(audioEngine, to_cpp(soundDesc)));
        RYO_C_CATCH(nullptr)
    }

    RyoSound* ryo_sound_create_clone(RyoAudioEngine* engine, RyoSound* source) {
        RYO_C_REQUIRE(engine && source, nullptr)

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
        RYO_C_REQUIRE(sound, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<const ryo::Sound*>(sound)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_sound_play(RyoSound* sound) {
        RYO_C_REQUIRE(sound, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::Sound*>(sound)->play() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_sound_resume(RyoSound* sound) {
        RYO_C_REQUIRE(sound, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::Sound*>(sound)->resume() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_sound_pause(RyoSound* sound) {
        RYO_C_REQUIRE(sound, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::Sound*>(sound)->pause() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_sound_stop(RyoSound* sound) {
        RYO_C_REQUIRE(sound, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::Sound*>(sound)->stop() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    void ryo_sound_volume_set(RyoSound* sound, float volume) {
        RYO_C_REQUIRE_VOID(sound)

        RYO_C_TRY
        reinterpret_cast<ryo::Sound*>(sound)->volume_set(volume);
        RYO_C_CATCH_VOID
    }

    void ryo_sound_looping_set(RyoSound* sound, RYBOOL looping) {
        RYO_C_REQUIRE_VOID(sound)

        RYO_C_TRY
        reinterpret_cast<ryo::Sound*>(sound)->looping_set(looping != RYFALSE);
        RYO_C_CATCH_VOID
    }

    uint32_t ryo_sound_duration_miliseconds_get(RyoSound* sound) {
        RYO_C_REQUIRE(sound, 0)

        RYO_C_TRY
        return reinterpret_cast<const ryo::Sound*>(sound)->duration_miliseconds_get();
        RYO_C_CATCH(0)
    }

    float ryo_sound_duration_seconds_get(RyoSound* sound) {
        RYO_C_REQUIRE(sound, 0.0f)

        RYO_C_TRY
        return reinterpret_cast<const ryo::Sound*>(sound)->duration_seconds_get();
        RYO_C_CATCH(0.0f)
    }

    uint32_t ryo_sound_current_miliseconds_get(RyoSound* sound) {
        RYO_C_REQUIRE(sound, 0)

        RYO_C_TRY
        return reinterpret_cast<const ryo::Sound*>(sound)->current_miliseconds_get();
        RYO_C_CATCH(0)
    }

    float ryo_sound_current_seconds_get(RyoSound* sound) {
        RYO_C_REQUIRE(sound, 0.0f)

        RYO_C_TRY
        return reinterpret_cast<const ryo::Sound*>(sound)->current_seconds_get();
        RYO_C_CATCH(0.0f)
    }
}
