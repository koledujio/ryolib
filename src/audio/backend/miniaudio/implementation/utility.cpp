#include "../private.h"

namespace ryo {
    bool _miniaudioToFormat(const AudioFormat format, ma_format& result) {
        switch (format) {
            case AUDIO_FORMAT_S16:
                result = ma_format_s16;
                return true;
            case AUDIO_FORMAT_F32:
                result = ma_format_f32;
                return true;
            default:
                return false;
        }
    }

    ma_uint32 _miniaudioGetSoundFlags(const SoundType loadType) {
        switch (loadType) {
            case SOUND_TYPE_DECODED:
                return MA_SOUND_FLAG_DECODE;
            case SOUND_TYPE_STREAMED:
                return MA_SOUND_FLAG_STREAM;
            default:
                return 0;
        }
    }

    void _miniaudioConfigureSound(ma_sound* sound, const SoundConfig& config) {
        ma_sound_set_volume(sound, config.volume);
        ma_sound_set_looping(sound, config.looping ? MA_TRUE : MA_FALSE);
    }
}
