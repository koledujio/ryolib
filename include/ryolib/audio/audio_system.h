#pragma once

#include <vector>

#include "../runtime/object.h"
#include "../runtime/ref.h"
#include "../runtime/validatable.h"

#include "types/audio_device_entry.h"

#include "audio_device.h"

#include "backend/audio_system.h"

namespace ryo {
    /**
     * @brief Audio backend implementation to be used.
     *
     * @see AudioSystem
     */
    enum class AudioBackend {
        CUSTOM,    ///< Custom @ref IAudioSystemBackend implementation.
        STUB,      ///< No-op backend with no audio output.
        MINIAUDIO, ///< miniaudio backend.
        SDL_MIXER  ///< SDL3_mixer backend.
    };

    /**
     * @brief Entry point of the audio subsystem.
     *
     * Owns the audio backend and creates @ref AudioDevice objects from it.
     *
     * @see AudioBackend
     * @see AudioDevice
     * @see errorGet()
     */
    class AudioSystem : public Object, public IValidatable {
    public:
        /**
         * @brief Creates an audio system with the automatic platform backend.
         *
         * Picks the first available compiled-in backend: @ref AudioBackend::MINIAUDIO,
         * then @ref AudioBackend::SDL_MIXER, then @ref AudioBackend::STUB.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see isValid()
         * @see errorGet()
         */
        AudioSystem();

        /**
         * @brief Creates an audio system with a specific backend.
         *
         * @pre If @p backend is @ref AudioBackend::CUSTOM, @p customBackend must not be null.
         *
         * @param[in] backend       Backend to use.
         * @param[in] customBackend Backend instance used for @ref AudioBackend::CUSTOM,
         *                          ignored otherwise.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see AudioBackend
         * @see isValid()
         * @see errorGet()
         */
        explicit AudioSystem(
            AudioBackend backend,
            const Ref<IAudioSystemBackend> &customBackend = Ref<IAudioSystemBackend>{nullptr}
        );

        /// Destroys the system. Devices created from it must be destroyed first.
        ~AudioSystem();

        AudioSystem(const AudioSystem&) = delete;
        AudioSystem& operator=(const AudioSystem&) = delete;

        /**
         * @brief Checks if the audio system is initialized.
         *
         * @return True if the backend was created and initialized, false otherwise.
         *
         * @see errorGet()
         */
        bool isValid() const override;

        /**
         * @brief Gets the audio backend used by this system.
         *
         * @pre The audio system must be valid (@ref isValid() == true).
         *
         * @param[out] backend Receives the selected backend.
         *
         * @return True on success, false on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see errorGet()
         */
        bool getAudioBackend(AudioBackend& backend) const;

        /**
         * @brief Gets the available playback devices.
         *
         * @pre The audio system must be valid (@ref isValid() == true).
         *
         * @param[out] deviceEntries Receives the device list, empty if none were found.
         *
         * @return True on success, false on failure.
         *
         * @note Device names are owned by the backend and stay valid until the next call
         * to @ref getAudioDevices() or until the system is destroyed.
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see AudioDeviceEntry
         * @see createDevice()
         * @see errorGet()
         */
        bool getAudioDevices(std::vector<AudioDeviceEntry>& deviceEntries) const;

        /**
         * @brief Creates an audio device using the system's default playback device.
         *
         * @pre The audio system must be valid (@ref isValid() == true).
         *
         * @return A valid @ref AudioDevice, or nullptr on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see createDevice()
         * @see errorGet()
         */
        Ref<AudioDevice> createDefaultDevice() const;

        /**
         * @brief Creates an audio device for one of the entries from @ref getAudioDevices().
         *
         * @pre The audio system must be valid (@ref isValid() == true).
         * @pre @p deviceEntry must come from @ref getAudioDevices() of this system.
         *
         * @param[in] deviceEntry Device to open.
         *
         * @return A valid @ref AudioDevice, or nullptr on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref errorGet().
         *
         * @see getAudioDevices()
         * @see createDefaultDevice()
         * @see errorGet()
         */
        Ref<AudioDevice> createDevice(const AudioDeviceEntry& deviceEntry) const;

    protected:
        Ref<IAudioSystemBackend> m_backend;
        AudioBackend m_backendType;
        bool m_valid = false;

        static AudioBackend getAutomaticPlatformBackend();
        Ref<IAudioSystemBackend> createBackend() const;
    };
}
