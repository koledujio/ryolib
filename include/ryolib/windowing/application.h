#pragma once

#include "event.h"

namespace ryo {
    /**
     * @brief Forward declaration of backend-specific internal application struct.
     */
    struct InternalApplication;

    /**
     * @brief Platform type.
     *
     * @see Window
     * @see PlatformCapability
     * @see Window::capabilitiesGet()
     */
    enum PlatformType {
        PLATFORM_UNKNOWN, ///< Unknown platform.

        PLATFORM_MACOS,   ///< macOS.
        PLATFORM_WINDOWS, ///< Windows.
        PLATFORM_VITA,    ///< Playstation Vita.
        PLATFORM_IOS,     ///< iOS/iPadOS.
        PLATFORM_LINUX,
    };

    /**
     * @brief Device type.
     *
     * @see Window
     * @see PlatformCapability
     * @see Window::capabilitiesGet()
     */
    enum DeviceType {
        DEVICE_UNKNOWN, ///< Unknown device type.

        DEVICE_DESKTOP, ///< Desktop computer.
        ///< Currently includes: macOS, Windows.

        DEVICE_MOBILE,  ///< Mobile phone/tablet.
        ///< Currently includes: iOS/iPadOS.

        DEVICE_CONSOLE  ///< Console.
        ///< Currently includes: Playstation Vita.
    };

    /**
     * @brief Window size managment type.
     *
     * @see Window
     * @see PlatformCapability
     * @see Window::capabilitites_get()
     */
    enum SizeManagementType {
        SIZE_FREE_FIXED,       ///< Size set manually, not resizable.
        ///< Includes: none.

        SIZE_FREE_RESIZABLE,   ///< Size set manually, resizable.
        ///< Includes: macOS, Windows.

        SIZE_MANAGED_FIXED,    ///< Size dictated by OS, not resizable.
        ///< Includes: Playstation Vita.

        SIZE_MANAGED_RESIZABLE ///< Size dictated by OS, resizable.
        ///< Includes: iOS/iPadOS.
    };

    /**
     * @brief Platform capabilities.
     *
     * The platform's capabilities and device information.
     * This data isn't changed since the window has been created and is the same across every window,
     * it's recommended to cache it after creating the first window and reuse it per instance of app/program.
     */
    struct PlatformCapabilities {
        PlatformType platformType;             ///< Platform / operating system.
        DeviceType deviceType;                 ///< Device form factor.
        SizeManagementType sizeManagementType; ///< Sizing and resizing behavior.

        /**
         * @brief Tablet form factor.
         *
         * True for tablet devices, False for everything else.
         * Currently True for: iPadOS.
         * False for: macOS, Windows, Playstation Vita, iOS/iPhone.
         *
         * @note Tablets support multitasking (Split View, Slide Over, Stage Manager),
         * which is why they are allowed to support every display orientation, refer to
         * @ref DisplayOrientations.
         */
        bool isTablet;

        /**
         * @brief Fixed default orientation.
         *
         * True, if the platform supports only one default orientation.
         * False, if the platform supports more than one default orientation.
         *
         * True for: macOS, Windows, Playstation Vita.
         * False for: iOS/iPadOS.
         */
        bool fixedDefaultOrientation;

        /**
         * @brief Support for multiple windows.
         *
         * Specifies weather the platform supports multiple windows.
         *
         * True for: macOS, Windows.
         * False for: Playstation Vita, iOS/iPadOS.
         */
        bool supportsMultipleWindows;

        /**
         * @brief Specifies if the platform supports gamepad controllers.
         *
         * True for: macOS, Windows, Playstation Vita, iOS/iPadOS.
         * False for: none.
         */
        bool controllerSupport;

        /**
         * @brief Specifies if the platform supports keyboards.
         *
         * True for: macOS, Windows, Playstation Vita, iOS/iPadOS.
         * False for: none.
         */
        bool keyboardSupport;

        /**
         * @brief Specifies if the platform supports mouse input.
         *
         * True for: macOS, Windows, Playstation Vita, iOS/iPadOS.
         * False for: none.
         */
        bool mouseSupport;

        /**
         * @brief Specifies if the platform supports touch input.
         *
         * True for: Windows, Playstation Vita, iOS/iPadOS.
         * False for: macOS.
         */
        bool touchSupport;

        /**
         * @brief Specifies if the platform supports custom window titles.
         *
         * True for: macOS, Windows.
         * False for: Playstation Vita, iOS/iPadOS.
         */
        bool windowTitlesSupported;

        /**
         * @brief Specifies if the platform supports native window handles.
         *
         * True for macOS, Windows, iOS/iPadOS.
         * False for: Playstation Vita.
         */
        bool nativeWindowHandleSupported;

        /**
         * @brief Specifies if the platform supports application invoked application quitting.
         *
         * True for: macOS, Windows, Playstation Vita.
         * False for: iOS/iPadOS
         */
        bool quitSupported;
    };

    struct Application {
        InternalApplication* m_internal = nullptr;

        /**
         * @brief Initializes the application and underlying platform subsystems.
         *
         * Initializes the platform subsystems (such as windowing, events, and gamepad input).
         * Must be created before creating any windows or polling events.
         *
         * @warning Always verify construction success using @ref valid(). In case of failure,
         * call @ref errorGet() for error diagnostics and discard the object.
         *
         * @see valid()
         * @see ~Application()
         * @see eventPoll()
         * @see capabilitiesGet()
         */
        Application();

        /**
         * @brief Terminates the application and underlying platform subsystems.
         *
         * Closes platform subsystems and releases all associated resources.
         *
         * @see Application()
         */
        ~Application();

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;

        Application(Application&&);
        Application& operator=(Application&&);

        /**
         * @brief Checks if the application subsystem is valid and initialized.
         *
         * @return True if initialized successfully, false otherwise.
         *
         * @see Application()
         */
        bool valid() const;

        /**
         * @brief Polls the next event from the application event queue.
         *
         * Retrieves pending events from the platform's event queue and populates @p event.
         * For window-specific events (e.g., @ref EventType::EVENT_WINDOW_RESIZED, @ref EventType::EVENT_KEY_DOWN,
         * @ref EventType::EVENT_TOUCH_BEGIN), @ref Event::windowId contains the corresponding window's ID.
         * For system-wide/global events (e.g., @ref EventType::EVENT_QUIT, @ref EventType::EVENT_PAD_ADDED),
         * @ref Event::windowId is set to 0.
         *
         * @param[out] event Reference to an @ref Event the new event will be copied into.
         *
         * @pre The application must be valid (@ref valid() == true).
         *
         * @return True if an event has been found and assigned, false if the end of the queue has been reached or invalid application.
         *
         * @see Event
         * @see WindowID
         * @see valid()
         */
        bool eventPoll(Event& event) const;

        /**
         * @brief Gets the platform's capabilities.
         *
         * Gets the platform capabilities for the current platform and device.
         *
         * @pre The application must be valid (@ref valid() == true).
         *
         * @return Const reference to the platform's @ref PlatformCapabilities struct.
         *
         * @see PlatformCapabilities
         * @see valid()
         */
        const PlatformCapabilities& capabilitiesGet() const;
    };
}