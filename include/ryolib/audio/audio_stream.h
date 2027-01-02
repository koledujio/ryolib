#pragma once

#include <cstdint>

#include "../runtime/object.h"
#include "../runtime/ref.h"
#include "../runtime/validatable.h"

#include "backend/audio_stream.h"

namespace ryo {
    class AudioDevice;

    /**
     * @brief PCM audio stream.
     *
     * Queues interleaved PCM frames for playback in the format from @ref AudioStreamDesc.
     *
     * @see AudioDevice
     * @see Sound
     * @see errorGet()
     */
    class AudioStream : public Object, public IValidatable {
    public:
        /**
         * @brief Creates a wrapper around an audio stream backend.
         *
         * @note Create streams through @ref AudioDevice::createAudioStream() instead.
         *
         * @param[in] backend Initialized stream backend.
         * @param[in] device  Audio device this stream belongs to.
         */
        AudioStream(Ref<IAudioStreamBackend> backend, Ref<AudioDevice> device);
        ~AudioStream();

        AudioStream(const AudioStream&) = delete;
        AudioStream& operator=(const AudioStream&) = delete;
        AudioStream(AudioStream&&) = delete;
        AudioStream& operator=(AudioStream&&) = delete;

        /**
         * @brief Checks if the audio stream is initialized.
         *
         * @return True if the audio stream is valid, false otherwise.
         *
         * @see errorGet()
         */
        bool isValid() const override;

        /**
         * @brief Gets the audio device this stream was created from.
         *
         * @pre The audio stream must be valid (@ref isValid() == true).
         *
         * @return Reference to the owning @ref AudioDevice, or nullptr if invalid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see errorGet()
         */
        Ref<AudioDevice> getAudioDevice() const;

        /**
         * @brief Writes new PCM frames to the audio stream.
         *
         * @pre The audio stream must be valid (@ref isValid() == true).
         * @pre @p frames must not be nullptr.
         * @pre @p frameCount must be greater than 0.
         *
         * @note Frames are interleaved and must match the format in @ref AudioStreamDesc.
         *
         * @param[in] frames     Pointer to the PCM frame data.
         * @param[in] frameCount Number of frames provided.
         *
         * @return Number of frames queued, which may be less than @p frameCount if the
         *         buffer is full, or 0 on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see getAvailable()
         * @see errorGet()
         */
        uint32_t write(const void* frames, uint32_t frameCount);

        /**
         * @brief Gets the number of queued PCM frames waiting to be played.
         *
         * @pre The audio stream must be valid (@ref isValid() == true).
         *
         * @return Number of queued frames, or 0 on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see write()
         * @see errorGet()
         */
        uint32_t getAvailable() const;

        /**
         * @brief Starts playback from the beginning.
         *
         * If the stream is playing or paused, it is stopped, seeked to the beginning
         * and starts playing.
         *
         * @pre The audio stream must be valid (@ref isValid() == true).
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
         * Does nothing if the stream is playing. If it is stopped, plays from the beginning.
         *
         * @pre The audio stream must be valid (@ref isValid() == true).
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
         * Does nothing if the stream is not playing.
         *
         * @pre The audio stream must be valid (@ref isValid() == true).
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
         * @brief Stops playback, seeks to the beginning and clears queued PCM frames.
         *
         * @pre The audio stream must be valid (@ref isValid() == true).
         *
         * @return True on success, false on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see play()
         * @see clear()
         * @see errorGet()
         */
        bool stop();

        /**
         * @brief Sets the audio stream's volume.
         *
         * @pre The audio stream must be valid (@ref isValid() == true).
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
         * @brief Clears queued PCM frames.
         *
         * @pre The audio stream must be valid (@ref isValid() == true).
         *
         * @note Does nothing if there are no queued frames.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see stop()
         * @see errorGet()
         */
        void clear();

    protected:
        Ref<IAudioStreamBackend> m_backend;
        Ref<AudioDevice> m_device;
    };
}
