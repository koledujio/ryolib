#pragma once

#include "sound_type.h"
#include "sound_config.h"

namespace ryo {
    /**
     * @brief Sound load configuration options.
     *
     * @see AudioDevice::createSound()
     * @see Sound
     */
    struct SoundDesc {
        const char* path = nullptr;             ///< Path to load the sound from; must not be nullptr.
        SoundType loadType = SOUND_TYPE_DECODED; ///< Whether to decode or stream the sound.
        SoundConfig config;                     ///< Initial sound configuration options.
    };
}
