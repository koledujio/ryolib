#pragma once

#include "../../runtime/object.h"
#include "../../runtime/ref.h"
#include "../../runtime/validatable.h"

#include "../types/audio_device_entry.h"
#include "../types/audio_stream_desc.h"
#include "../types/sound_desc.h"

#include "audio_stream.h"
#include "sound.h"

namespace ryo {
    class IAudioSystemBackend;

    /**
     * @brief Backend interface for @ref AudioDevice.
     *
     * See @ref AudioDevice for what the API does. Call @ref errorSet() whenever a
     * function fails.
     *
     * @see AudioDevice
     * @see errorSet()
     */
    class IAudioDeviceBackend : public Object, public IValidatable {
    public:
        /// Stores the system backend this device belongs to.
        explicit IAudioDeviceBackend(Ref<IAudioSystemBackend> system);

        /// Shuts down the device. Called once by @ref AudioDevice.
        virtual bool destroy() = 0;

        /// @see AudioDevice::getAudioSystem()
        virtual Ref<IAudioSystemBackend> getAudioSystem() const = 0;

        /// @see AudioDevice::setMasterVolume()
        virtual bool setMasterVolume(float volume) = 0;

        /**
         * @brief Creates and initializes a stream backend.
         *
         * The default implementation calls @ref errorSet() and returns nullptr.
         *
         * @return A valid stream backend, or nullptr on failure. Call @ref errorSet() on failure.
         *
         * @see AudioDevice::createAudioStream()
         */
        virtual Ref<IAudioStreamBackend> createAudioStream(const AudioStreamDesc& desc);

        /**
         * @brief Creates and initializes a sound backend.
         *
         * The default implementation calls @ref errorSet() and returns nullptr.
         *
         * @return A valid sound backend, or nullptr on failure. Call @ref errorSet() on failure.
         *
         * @see AudioDevice::createSound()
         */
        virtual Ref<ISoundBackend> createSound(const SoundDesc& desc);

    protected:
        Ref<IAudioSystemBackend> m_system;
    };
}
