#pragma once

#include <cstdint>

#include "audio_format.h"

namespace ryo {
    /**
     * @brief Audio stream configuration.
     *
     * @see AudioDevice::createAudioStream()
     * @see AudioStream
     */
    struct AudioStreamDesc {
        uint32_t sampleRate = 48000;           ///< The audio's sample rate in Hz.
        uint16_t channels = 2;                 ///< Number of audio channels (interleaved frames).
        AudioFormat format = AUDIO_FORMAT_S16; ///< PCM sample format of the frames.
        uint32_t bufferFrames = 4096;          ///< Number of frames the stream buffer can hold.

        /**
         * @brief Initial audio volume.
         *
         * @pre Cannot be less than 0.0f.
         *
         * @note If the value is more than 1.0f, gain is also increased.
         */
        float volume = 1.0f;
    };
}
