#pragma once

#include <cstdint>

namespace ryo {
    /**
     * @brief Describes an audio playback device.
     *
     * Returned in the vector from @ref AudioSystem::getAudioDevices().
     *
     * @note @p uniqueId is backend-specific and only meaningful to the backend that
     * produced it. Pass the entry to @ref AudioSystem::createDevice() to open it.
     *
     * @see AudioSystem::getAudioDevices()
     * @see AudioSystem::createDevice()
     */
    struct AudioDeviceEntry {
        uint32_t num = 0;           ///< Index in the device list.
        uint32_t uniqueId = 0;      ///< Backend-specific device id.
        const char* name = nullptr; ///< Null-terminated device name, owned by the backend.
        bool isDefault = false;     ///< True if this is the system default playback device.
    };
}
