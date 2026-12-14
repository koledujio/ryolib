#pragma once

#include <cstdint>

namespace ryo {
    // Forward declarations
    struct AudioEngine;

    /**
     * @brief Backend-specific internal implementation struct.
     */
    struct InternalSound;

    /**
     * @brief Sound load type.
     */
    enum SoundLoadType {
        SOUND_LOAD_TYPE_DECODE, ///< Decodes and stores the sound in memory.
        SOUND_LOAD_TYPE_STREAM  ///< Dynamically streams the sound from the specified path.
    };

    /**
     * @brief Sound configuration options.
     */
    struct SoundConfig {
        /**
         * @brief Initial sound volume.
         *
         * @note Must not be less than 0.0f.
         * @note Setting this to more than 1.0f applies gain.
         */
        float volume = 1.0f;

        /**
         * @brief Specifies weather the sound should loop back to the beginning instead of stopping at the end.
         */
        bool looping = false;
    };

    /**
     * @brief Sound load configuration options.
     */
    struct SoundDesc {
        const char* path = nullptr;                      ///< Path to load sound from, must not be nullptr.
        SoundLoadType loadType = SOUND_LOAD_TYPE_DECODE; ///< Sound load type.
        SoundConfig config;                              ///< Initial sound configuration options.
    };

    /**
     * @brief Decoded or streamed sound from specified path.
     *
     * @see AudioEngine
     * @see AudioStream
     */
    struct Sound {
        InternalSound* internal = nullptr;

        /**
         * @brief Loads a sound from the specified path.
         *
         * @pre The audio engine must be valid.
         * @pre The specified path in the sound load configuration options must not be nullptr.
         * @pre The initial volume specified in the sound load configuration options must not be less
         * than 0.0f.
         *
         * @note Use @ref valid() to check if the audio engine has been created and initialized
         * successfully.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @param engine    Audio engine to use for sound output.
         * @param soundDesc Sound load configuration options.
         *
         * @see valid()
         */
        Sound(const AudioEngine& engine, SoundDesc soundDesc);

        /**
         * @brief Clones a specified already existing sound.
         *
         * Clones a specified, already existing sound by sharing the same memory, but allowing multiple
         * different playback states and layering of the same audio.
         *
         * @pre The audio engine must be valid.
         * @pre The audio engine must be the same as the source sound's.
         * @pre The source sound must be valid.
         *
         * @note Use @ref valid() to check if the audio engine has been created and initialized
         * successfully.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @param[in] engine Audio engine to use for sound output.
         * @param[in] source Source sound to clone.
         *
         * @see valid()
         * @see error_get()
         */
        Sound(const AudioEngine& engine, const Sound& source);
        ~Sound();

        Sound(const Sound&) = delete;
        Sound& operator=(const Sound&) = delete;

        Sound(Sound&&);
        Sound& operator=(Sound&&);

        /**
         * @brief Checks if the sound is valid and loaded.
         *
         * @return True if the sound is valid and loaded, false otherwise.
         *
         * @see error_get()
         */
        bool valid() const;

        /**
         * @brief Begins playback of the sound.
         *
         * Begins playback of the sound from the beginning.
         * If the sound is currently playing or paused, it is stopped, seeked to the beginning
         * and starts playing.
         *
         * @pre The sound must be valid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @return True if the sound has started playing, false on failure.
         *
         * @see resume()
         * @see pause()
         * @see stop()
         */
        bool play();

        /**
         * @brief Resumes playback of the sound.
         *
         * Resumes playback of the sound from the current playback position.
         * If the sound is playing, this does nothing.
         * If the sound is stopped, this plays it from the beginning.
         *
         * @pre The sound must be valid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @return True if the sound has been resumed, false on failure.
         *
         * @see play()
         * @see pause()
         * @see stop()
         */
        bool resume();

        /**
         * @brief Pauses playback of the sound.
         *
         * Pauses playback of the sound at the current playback position.
         * If the sound is not playing, this does nothing.
         *
         * @pre The sound must be valid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @return True if the sound has been paused, false on failure.
         *
         * @see play()
         * @see resume()
         * @see stop()
         */
        bool pause();

        /**
         * @brief Stops playback of the sound.
         *
         * Stops playback of the sound.
         * If the sound is not playing, this seeks the playback position to the beginning.
         * If the sound is playing, this stops playback and then seeks to the beginning.
         *
         * @pre The sound must be valid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @return True if the sound has been stopped, false on failure.
         *
         * @see play()
         * @see resume()
         * @see pause()
         */
        bool stop();

        /**
         * @brief Sets the sound's volume.
         *
         * @pre The sound must be valid.
         * @pre The target volume must not be less than 0.0f.
         *
         * @note If the target volume is more than 1.0f, gain is applied.
         *
         * @param[in] volume Target volume.
         */
        void volume_set(float volume);

        /**
         * @brief Sets if the sound will loop to the beginning after finishing.
         *
         * @pre The sound must be valid.
         *
         * @param[in] looping Target looping boolean.
         */
        void looping_set(bool looping);

        /**
         * @brief Gets the duration of the sound in milliseconds.
         *
         * @pre The sound must be valid.
         *
         * @return Duration of the sound in milliseconds, or 0 if invalid.
         */
        uint32_t duration_milliseconds_get() const;

        /**
         * @brief Gets the duration of the sound in seconds.
         *
         * @pre The sound must be valid.
         *
         * @return Duration of the sound in seconds, or 0.0f if invalid.
         */
        float duration_seconds_get() const;

        /**
         * @brief Gets the playback time of the sound in milliseconds.
         *
         * @pre The sound must be valid.
         *
         * @return Current playback time of the sound in milliseconds, or 0 if invalid.
         */
        uint32_t current_milliseconds_get() const;

        /**
         * @brief Gets the playback time of the sound in seconds.
         *
         * @pre The sound must be valid.
         *
         * @return Current playback time of the sound in seconds, or 0.0f if invalid.
         */
        float current_seconds_get() const;
    };
}