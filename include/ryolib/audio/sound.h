#pragma once

#include <cstdint>

#include "../runtime/object.h"
#include "../runtime/ref.h"
#include "../runtime/validatable.h"

#include "backend/sound.h"

namespace ryo {
    class AudioDevice;

    /**
     * @brief Decoded or streamed sound loaded from a path.
     *
     * @see AudioDevice
     * @see SoundDesc
     * @see AudioStream
     * @see errorGet()
     */
    class Sound : public Object, public IValidatable {
    public:
        /**
         * @brief Creates a wrapper around a sound backend.
         *
         * @note Create sounds through @ref AudioDevice::createSound() instead.
         *
         * @param[in] backend Initialized sound backend.
         * @param[in] device  Audio device this sound belongs to.
         */
        Sound(Ref<ISoundBackend> backend, Ref<AudioDevice> device);
        ~Sound();

        Sound(const Sound&) = delete;
        Sound& operator=(const Sound&) = delete;
        Sound(Sound&&) = delete;
        Sound& operator=(Sound&&) = delete;

        /**
         * @brief Checks if the sound is valid and loaded.
         *
         * @return True if the sound is valid and loaded, false otherwise.
         *
         * @see errorGet()
         */
        bool isValid() const override;

        /**
         * @brief Gets the audio device this sound was created from.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         *
         * @return Reference to the owning @ref AudioDevice, or nullptr if invalid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see errorGet()
         */
        Ref<AudioDevice> getAudioDevice() const;

        /**
         * @brief Clones this sound.
         *
         * Shares the loaded audio data, but keeps a separate playback state so the
         * same sound can be played layered or at different positions.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         *
         * @return A valid @ref Sound, or nullptr on failure or if the backend does
         *         not support cloning.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see errorGet()
         */
        Ref<Sound> clone();

        /**
         * @brief Starts playback from the beginning.
         *
         * If the sound is playing or paused, it is stopped, seeked to the beginning
         * and starts playing.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         *
         * @return True on success, false on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see resume()
         * @see pause()
         * @see stop()
         * @see errorGet()
         */
        bool play();

        /**
         * @brief Resumes playback from the current position.
         *
         * Does nothing if the sound is playing. If it is stopped, plays from the beginning.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         *
         * @return True on success, false on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see play()
         * @see pause()
         * @see stop()
         * @see errorGet()
         */
        bool resume();

        /**
         * @brief Pauses playback at the current position.
         *
         * Does nothing if the sound is not playing.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         *
         * @return True on success, false on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see play()
         * @see resume()
         * @see stop()
         * @see errorGet()
         */
        bool pause();

        /**
         * @brief Stops playback and seeks to the beginning.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         *
         * @return True on success, false on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see play()
         * @see resume()
         * @see pause()
         * @see errorGet()
         */
        bool stop();

        /**
         * @brief Sets the sound's volume.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         * @pre @p volume must not be less than 0.0f.
         *
         * @note Values above 1.0f apply gain.
         *
         * @param[in] volume Target volume.
         *
         * @see isValid()
         */
        void setVolume(float volume);

        /**
         * @brief Sets whether the sound loops back to the beginning when it finishes.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         *
         * @param[in] looping Target looping flag.
         *
         * @see isValid()
         */
        void setLooping(bool looping);

        /**
         * @brief Gets the duration of the sound in milliseconds.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         *
         * @return Duration in milliseconds, or 0 if invalid or unsupported by the backend.
         *
         * @see getDurationSeconds()
         */
        uint32_t getDurationMilliseconds() const;

        /**
         * @brief Gets the duration of the sound in seconds.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         *
         * @return Duration in seconds, or 0.0f if invalid or unsupported by the backend.
         *
         * @see getDurationMilliseconds()
         */
        float getDurationSeconds() const;

        /**
         * @brief Gets the current playback time of the sound in milliseconds.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         *
         * @return Current playback time in milliseconds, or 0 if invalid or unsupported
         *         by the backend.
         *
         * @see getCurrentSeconds()
         */
        uint32_t getCurrentMilliseconds() const;

        /**
         * @brief Gets the current playback time of the sound in seconds.
         *
         * @pre The sound must be valid (@ref isValid() == true).
         *
         * @return Current playback time in seconds, or 0.0f if invalid or unsupported
         *         by the backend.
         *
         * @see getCurrentMilliseconds()
         */
        float getCurrentSeconds() const;

    protected:
        Ref<ISoundBackend> m_backend;
        Ref<AudioDevice> m_device;
    };
}
