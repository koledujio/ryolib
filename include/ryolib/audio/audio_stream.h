#pragma once

#include <cstdint>

namespace ryo {
    // Forward declarations
    struct AudioEngine;

    /**
     * @brief Backend-specific internal implementation struct.
     */
    struct InternalAudioStream;

    /**
     * @brief Audio stream format.
     */
    enum AudioFormat {
        AUDIO_FORMAT_S16,
        AUDIO_FORMAT_F32
    };

    /**
     * @brief Audio stream configuration.
     */
    struct AudioStreamDesc {
        uint32_t sampleRate = 48000;           ///< The audio's sample rate
        uint16_t channels = 2;                 ///< Number of audio channels.
        AudioFormat format = AUDIO_FORMAT_S16; ///< Audio format
        uint32_t bufferFrames = 4096;          ///< Number of buffer frames

        /**
         * @brief Initial audio volume.
         *
         * @pre Cannot be less than 0.0f.
         *
         * @note If the value is more than 1.0f, gain is also increased.
         */
        float volume = 1.0f;
    };

    /**
     * @brief PCM audio stream.
     *
     * @see AudioEngine
     * @see Sound
     */
    struct AudioStream {
        InternalAudioStream* internal = nullptr;

        /**
         * @brief Creates a new audio stream.
         *
         * @pre The audio engine must be valid.
         * @pre The audio stream volume must not be less than 0.0f.
         *
         * @note Use @ref valid() to check if the audio engine has been created and initialized
         * successfully.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @param[in] engine     Audio engine to use for audio output.
         * @param[in] streamDesc Audio stream configuration options.
         */
        AudioStream(const AudioEngine& engine, AudioStreamDesc streamDesc);
        ~AudioStream();

        AudioStream(const AudioStream&) = delete;
        AudioStream& operator=(const AudioStream&) = delete;

        AudioStream(AudioStream&&);
        AudioStream& operator=(AudioStream&&);

        /**
         * @brief Checks if the audio stream is valid and initialized.
         *
         * @return True if the audio stream is valid, false otherwise.
         *
         * @see error_get()
         */
        bool valid() const;

        /**
         * @brief Writes new pcm frames to the audio stream.
         *
         * @pre The audio stream must be valid.
         *
         * @note Frames are interleaved.
         *
         * @param[in] frames     Pointer to the frames' data.
         * @param[in] frameCount Number of frames provided.
         *
         * @return Number of frames queued.
         *
         * @see valid()
         * @see available_get()
         */
        uint32_t write(const void* frames, uint32_t frameCount);

        /**
         * @brief Gets the amount of frames that are ready to be played.
         *
         * @pre The audio stream must be valid.
         *
         * @return Number of frames available to play, or 0 if the audio stream is invalid.
         *
         * @see valid()
         * @see available_get()
         */
        uint32_t available_get() const;

        /**
         * @brief Begins playback of the audio stream.
         *
         * Begins playback of the audio stream from the beginning.
         * If the audio stream is currently playing or paused, it is stopped, seeked to the beginning
         * and the audio stream begins playing.
         *
         * @pre The audio stream must be valid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @return True if the audio stream has begun to play, false on failure.
         *
         * @see resume()
         * @see pause()
         * @see stop()
         */
        bool play();

        /**
         * @brief Resumes playback of the audio stream.
         *
         * Resumes playback of the audio stream from the current playback position.
         * If the audio stream is playing, this does nothing.
         * If the audio stream is stopped, this plays it from the beginning.
         *
         * @pre The audio stream must be valid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @return True if the audio stream has been resumed, false on failure.
         *
         * @see play()
         * @see pause()
         * @see stop()
         */
        bool resume();

        /**
         * @brief Pauses playback of the audio stream.
         *
         * Pauses playback of the audio stream at the current playback position.
         * If the audio stream is not playing, this does nothing.
         *
         * @pre The audio stream must be valid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @return True if the audio stream has been paused, false on failure.
         *
         * @see play()
         * @see resume()
         * @see stop()
         */
        bool pause();

        /**
         * @brief Stops playback of the audio stream and clears queued pcm.
         *
         * Stops playback of the audio stream and clears currently queued pcm frames.
         * If the audio stream is not playing, this seeks the playback position to the beginning
         * and clears queued pcm frames.
         * If the audio stream is playing, this stops playback, seeks to the beginning and clears queued
         * pcm frames.
         *
         * @pre The audio stream must be valid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @return True if the audio stream has been stopped and the pcm frames have been cleared, false on failure.
         *
         * @see play()
         * @see resume()
         * @see pause()
         */
        bool stop();

        /**
         * @brief Sets the audio stream's volume.
         *
         * @pre The audio stream must be valid.
         * @pre The target volume must not be less than 0.0f.
         *
         * @note If the target volume is more than 1.0f, gain is applied.
         *
         * @param[in] volume Target volume.
         */
        void volume_set(float volume);

        /**
         * @brief Clears queued pcm frames.
         *
         * @pre The audio stream must be valid.
         *
         * @note If there are no queued pcm frames, this function does nothing.
         */
        void clear();
    };
}