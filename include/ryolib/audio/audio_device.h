#pragma once

#include "../runtime/object.h"
#include "../runtime/ref.h"

#include "types/audio_stream_desc.h"
#include "types/sound_desc.h"

#include "audio_stream.h"
#include "sound.h"

#include "backend/audio_device.h"

namespace ryo {
    class AudioSystem;

    /**
     * @brief Audio output device.
     *
     * Created by @ref AudioSystem::createDefaultDevice() or
     * @ref AudioSystem::createDevice(), and used to create @ref AudioStream and
     * @ref Sound objects.
     *
     * @see AudioSystem
     * @see AudioStream
     * @see Sound
     * @see errorGet()
     */
    class AudioDevice : public Object, public IValidatable {
    public:
        /**
         * @brief Creates a wrapper around a device backend.
         *
         * @note Create devices through @ref AudioSystem::createDefaultDevice() or
         * @ref AudioSystem::createDevice() instead.
         *
         * @param[in] backend Initialized device backend.
         * @param[in] system  Audio system this device came from.
         */
        AudioDevice(Ref<IAudioDeviceBackend> backend, const Ref<AudioSystem>& system);

        /// Destroys the device. Streams and sounds created from it must be destroyed first.
        ~AudioDevice();

        AudioDevice(const AudioDevice&) = delete;
        AudioDevice& operator=(const AudioDevice&) = delete;

        /**
         * @brief Checks if the audio device is initialized.
         *
         * @return True if the audio device is valid, false otherwise.
         *
         * @see errorGet()
         */
        bool isValid() const override;

        /**
         * @brief Gets the audio system this device was created from.
         *
         * @pre The audio device must be valid (@ref isValid() == true).
         *
         * @return Reference to the owning @ref AudioSystem, or nullptr if invalid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see errorGet()
         */
        Ref<AudioSystem> getAudioSystem() const;

        /**
         * @brief Sets the device's master volume.
         *
         * @pre The audio device must be valid (@ref isValid() == true).
         * @pre @p volume must not be less than 0.0f.
         *
         * @note Values above 1.0f apply gain.
         *
         * @param[in] volume Target master volume.
         *
         * @return True on success, false on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see errorGet()
         */
        bool setMasterVolume(float volume);

        /**
         * @brief Creates a PCM audio stream on this device.
         *
         * @pre The audio device must be valid (@ref isValid() == true).
         * @pre @p desc.volume must not be less than 0.0f.
         *
         * @param[in] desc Audio stream configuration.
         *
         * @return A valid @ref AudioStream, or nullptr on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see AudioStreamDesc
         * @see AudioStream
         * @see errorGet()
         */
        Ref<AudioStream> createAudioStream(const AudioStreamDesc& desc);

        /**
         * @brief Loads a sound on this device.
         *
         * @pre The audio device must be valid (@ref isValid() == true).
         * @pre @p desc.path must not be nullptr.
         * @pre @p desc.config.volume must not be less than 0.0f.
         *
         * @param[in] desc Sound load configuration.
         *
         * @return A valid @ref Sound, or nullptr on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see SoundDesc
         * @see Sound
         * @see errorGet()
         */
        Ref<Sound> createSound(const SoundDesc& desc);

    protected:
        Ref<IAudioDeviceBackend> m_backend;
        Ref<AudioSystem> m_system;
    };
}
