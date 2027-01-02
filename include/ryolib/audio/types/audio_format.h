#pragma once

namespace ryo {
    /**
     * @brief PCM sample format used by an @ref AudioStream.
     *
     * @see AudioStreamDesc
     */
    enum AudioFormat {
        AUDIO_FORMAT_S16, ///< Signed 16-bit integer samples.
        AUDIO_FORMAT_F32  ///< 32-bit floating-point samples.
    };
}
