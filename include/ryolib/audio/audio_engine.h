#pragma once

namespace ryo {
    /**
     * @brief Backend-specific internal implementation struct.
     */
    struct InternalAudioEngine;

    /**
     * @brief A system-provided audio device.
     *
     * @see AudioStream
     * @see Sound
     */
    struct AudioEngine {
        InternalAudioEngine* internal = nullptr;

        /**
         * @brief Creates a new audio device.
         *
         * Creates a new system-provided default audio device used to play sound.
         *
         * @note Use @ref valid() to check if the audio engine has been created and initialized
         * successfully.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see error_get()
         */
        AudioEngine();
        ~AudioEngine();

        AudioEngine(const AudioEngine&) = delete;
        AudioEngine& operator=(const AudioEngine&) = delete;

        AudioEngine(AudioEngine&&);
        AudioEngine& operator=(AudioEngine&&);

        /**
         * @brief Checks if the audio engine is valid and initialized.
         *
         * @return True if the audio engine is valid, initialized and ready to be used, false otherwise.
         *
         * @see error_get()
         */
        bool valid() const;

        /**
         * @brief Sets the audio engine's master volume.
         *
         * @pre The audio engine must be valid.
         * @pre The target volume cannot be less than 0.0f.
         *
         * @note If the target volume is more than 1.0f, gain is increased.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @param[in] volume Target volume.
         *
         * @return True if the volume has been changed successfully, false otherwise.
         */
        bool master_volume_set(float volume);
    };
}