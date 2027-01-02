#pragma once

#include "audio.h"

#include "ryolib/debug/assert.h"

#include <cstdio>

namespace ryo {
    constexpr ma_uint32 kMiniaudioMaxBufferFrames = 1024u * 1024u;
    constexpr ma_uint32 kMiniaudioMaxSampleRate = 384000u;

    bool _miniaudioToFormat(AudioFormat format, ma_format& result);
    ma_uint32 _miniaudioGetSoundFlags(SoundType loadType);
    void _miniaudioConfigureSound(ma_sound* sound, const SoundConfig& config);
}
