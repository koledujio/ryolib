#pragma once

#include <cstdint>

#include "../../runtime/object.h"
#include "../../runtime/ref.h"
#include "../../runtime/validatable.h"

#include "../types/audio_stream_desc.h"

namespace ryo {
    class IAudioDeviceBackend;

    /**
     * @brief Backend interface for @ref AudioStream.
     *
     * Created ready to use by @ref IAudioDeviceBackend::createAudioStream().
     * See @ref AudioStream for what the API does. Call @ref errorSet() whenever a
     * function fails.
     *
     * @see AudioStream
     * @see errorSet()
     */
    class IAudioStreamBackend : public Object, public IValidatable {
    public:
        /// Stores the device backend this stream belongs to.
        explicit IAudioStreamBackend(Ref<IAudioDeviceBackend> device);

        /// Shuts down the stream. Called once by @ref AudioStream.
        virtual bool destroy() = 0;

        /// @see AudioStream::getAudioDevice()
        virtual Ref<IAudioDeviceBackend> getAudioDevice() const = 0;

        /// @see AudioStream::write()
        virtual uint32_t write(const void* frames, uint32_t frameCount) = 0;

        /// @see AudioStream::getAvailable()
        virtual uint32_t getAvailable() const = 0;

        /// @see AudioStream::play()
        virtual bool play() = 0;

        /// @see AudioStream::resume()
        virtual bool resume() = 0;

        /// @see AudioStream::pause()
        virtual bool pause() = 0;

        /// @see AudioStream::stop()
        virtual bool stop() = 0;

        /// @see AudioStream::setVolume()
        virtual void setVolume(float volume) = 0;

        /// @see AudioStream::clear()
        virtual void clear() = 0;

    protected:
        Ref<IAudioDeviceBackend> m_device;
    };
}
