#ifndef RYOLIBC_AUDIO_H
#define RYOLIBC_AUDIO_H

#include <stdint.h>

#include "exports.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RyoAudioEngine RyoAudioEngine;
typedef struct RyoSound RyoSound;
typedef struct RyoAudioStream RyoAudioStream;

typedef enum RyoAudioFormat {
    RYO_AUDIO_FORMAT_S16,
    RYO_AUDIO_FORMAT_F32
} RyoAudioFormat;

typedef enum RyoSoundLoadType {
    RYO_SOUND_LOAD_TYPE_DECODE,
    RYO_SOUND_LOAD_TYPE_STREAM
} RyoSoundLoadType;

typedef struct RyoSoundConfig {
    float volume;
    RYBOOL looping;
} RyoSoundConfig;

typedef struct RyoSoundDesc {
    const char* path;
    RyoSoundLoadType loadType;
    RyoSoundConfig config;
} RyoSoundDesc;

typedef struct RyoAudioStreamDesc {
    uint32_t sampleRate;
    uint16_t channels;
    RyoAudioFormat format;
    uint32_t bufferFrames;
    float volume;
} RyoAudioStreamDesc;

RYOLIBC_API RyoAudioEngine* ryo_audio_engine_create(void);
RYOLIBC_API void ryo_audio_engine_destroy(RyoAudioEngine* engine);
RYOLIBC_API RYBOOL ryo_audio_engine_valid(const RyoAudioEngine* engine);
RYOLIBC_API RYBOOL ryo_audio_engine_set_master_volume(RyoAudioEngine* engine, float volume);

RYOLIBC_API RyoAudioStream* ryo_audio_stream_create(RyoAudioEngine* engine, RyoAudioStreamDesc streamDesc);
RYOLIBC_API void ryo_audio_stream_destroy(RyoAudioStream* stream);
RYOLIBC_API RYBOOL ryo_audio_stream_valid(RyoAudioStream* stream);
RYOLIBC_API uint32_t ryo_audio_stream_write(RyoAudioStream* stream, const void* frames, uint32_t frameCount);
RYOLIBC_API uint32_t ryo_audio_stream_available_get(RyoAudioStream* stream);
RYOLIBC_API RYBOOL ryo_audio_stream_play(RyoAudioStream* stream);
RYOLIBC_API RYBOOL ryo_audio_stream_resume(RyoAudioStream* stream);
RYOLIBC_API RYBOOL ryo_audio_stream_pause(RyoAudioStream* stream);
RYOLIBC_API RYBOOL ryo_audio_stream_stop(RyoAudioStream* stream);
RYOLIBC_API void ryo_audio_stream_volume_set(RyoAudioStream* stream, float volume);
RYOLIBC_API void ryo_audio_stream_clear(RyoAudioStream* stream);

RYOLIBC_API RyoSound* ryo_sound_create_load(RyoAudioEngine* engine, RyoSoundDesc soundDesc);
RYOLIBC_API RyoSound* ryo_sound_create_clone(RyoAudioEngine* engine, RyoSound* source);
RYOLIBC_API void ryo_sound_destroy(RyoSound* sound);
RYOLIBC_API RYBOOL ryo_sound_valid(RyoSound* sound);
RYOLIBC_API RYBOOL ryo_sound_play(RyoSound* sound);
RYOLIBC_API RYBOOL ryo_sound_resume(RyoSound* sound);
RYOLIBC_API RYBOOL ryo_sound_pause(RyoSound* sound);
RYOLIBC_API RYBOOL ryo_sound_stop(RyoSound* sound);
RYOLIBC_API void ryo_sound_volume_set(RyoSound* sound, float volume);
RYOLIBC_API void ryo_sound_looping_set(RyoSound* sound, RYBOOL looping);
RYOLIBC_API uint32_t ryo_sound_duration_miliseconds_get(RyoSound* sound);
RYOLIBC_API float ryo_sound_duration_seconds_get(RyoSound* sound);
RYOLIBC_API uint32_t ryo_sound_current_miliseconds_get(RyoSound* sound);
RYOLIBC_API float ryo_sound_current_seconds_get(RyoSound* sound);

#ifdef __cplusplus
}
#endif

#endif // RYOLIBC_AUDIO_H