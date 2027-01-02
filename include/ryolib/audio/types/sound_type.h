#pragma once

namespace ryo {
    /**
     * @brief Sound load type.
     *
     * @see SoundDesc
     */
    enum SoundType {
        SOUND_TYPE_DECODED,  ///< Decodes and stores the sound in memory.
        SOUND_TYPE_STREAMED, ///< Dynamically streams the sound from the specified path.
    };
}
