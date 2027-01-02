#pragma once

namespace ryo {
    /**
     * @brief Sound configuration options.
     *
     * @see SoundDesc
     * @see Sound
     */
    struct SoundConfig {
        /**
         * @brief Initial sound volume.
         *
         * @pre Must not be less than 0.0f.
         *
         * @note Setting this to more than 1.0f applies gain.
         */
        float volume = 1.0f;

        /**
         * @brief Specifies whether the sound should loop back to the beginning instead
         * of stopping at the end.
         */
        bool looping = false;
    };
}
