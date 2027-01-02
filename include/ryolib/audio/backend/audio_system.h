#pragma once

#include <vector>

#include "../../runtime/object.h"
#include "../../runtime/ref.h"
#include "../../runtime/validatable.h"

#include "../types/audio_device_entry.h"

#include "audio_device.h"

namespace ryo {
    /**
     * @brief Backend interface for @ref AudioSystem.
     *
     * See @ref AudioSystem for what the API does. Call @ref errorSet() whenever a
     * function fails, so @ref errorGet() always has a fresh message after a failure.
     *
     * @see AudioSystem
     * @see errorSet()
     */
    class IAudioSystemBackend : public Object, public IValidatable {
    public:
        /// Initializes the backend. Called once by @ref AudioSystem.
        virtual bool initialize() = 0;

        /// Shuts down the backend. Called once by @ref AudioSystem.
        virtual bool destroy() = 0;

        /**
         * @brief Fills @p deviceEntries with the available playback devices.
         *
         * Name pointers must stay valid until the next call or @ref destroy().
         *
         * @return True on success, false on failure. Call @ref errorSet() on failure.
         *
         * @see AudioSystem::getAudioDevices()
         */
        virtual bool getAudioDevices(std::vector<AudioDeviceEntry>& deviceEntries) = 0;

        /**
         * @brief Creates and initializes a device backend for the system default.
         *
         * @return A valid device backend, or nullptr on failure. Call @ref errorSet() on failure.
         *
         * @see AudioSystem::createDefaultDevice()
         */
        virtual Ref<IAudioDeviceBackend> createDefaultDevice() = 0;

        /**
         * @brief Creates and initializes a device backend for @p entry.
         *
         * @return A valid device backend, or nullptr on failure. Call @ref errorSet() on failure.
         *
         * @see AudioSystem::createDevice()
         */
        virtual Ref<IAudioDeviceBackend> createDevice(const AudioDeviceEntry& entry) = 0;
    };
}
